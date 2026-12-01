/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/spi.h>
#include <zephyr/sys/printk.h>
#include <zephyr/logging/log.h>
#include "soc.h"
#include "seclib.h"
#include "image_parser.h"
#include "gpt_parser.h"

LOG_MODULE_REGISTER(system_manager, CONFIG_LOG_DEFAULT_LEVEL);

void sm_ipc_task(void);
void sys_mng_task(void);

typedef struct {
    uint32_t image_type;                // 0x000: IMAGE_ID_OPTEE_CONTAINER_HEADER
    uint32_t image_format_version;      // 0x004: Must be 1
    uint32_t length;                    // 0x008: Total length including all sub-images
    // Sub-images follow immediately after the header
    // These are defined by their respective structures
    // - ATF image (e.g., atf_image_t)
    // - OP-TEE image (e.g., optee_image_t)
    // - TEE Boot Parameters image (e.g., tee_boot_param_image_t)
} image_info_header_t;

typedef struct {
    uint32_t image_id;                   // 0x000: IMAGE_ID_UBOOT (S)
    uint32_t image_format_version;       // 0x004: 0 (S)
    uint32_t length;                     // 0x008: 628 + image body size (S)
    uint8_t iv[16];                      // 0x00C: IV for AES-CBC (S)
                                         //         If IV = 0, image is not encrypted
    uint8_t checksum[64];                // 0x01C: SHA512 hash of cleartext of image body (S)
    uint32_t seg_id;                     // 0x05C: OEM_SegID (S)
    uint32_t version;                    // 0x060: OEM_Version (S)
    uint32_t production_image_flag;      // 0x064: 0 = Development, 1 = Production (S)
    uint32_t rfu;                        // 0x068: Reserved for future use (S)
    uint32_t destination_address;        // 0x06C: Destination address for decrypted image (S)
    uint32_t uboot_entry_point;          // 0x070: SM entry point (S)
    uint8_t signature[512];              // 0x074: Signature (RSA4096 - 512 bytes)
    // 0x274: uBoot executable binary (E or Clear)
} uboot_image_t;

static int32_t xspi_boot_from_partition(boot_src_t boot_src, uint32_t partition_idx,
                                     const char *cmboot_name, const char *bl_name, const char *tzk_name)
{
    uint8_t *pImage;
    psa_status_t psa_status;

    if (boot_src == BOOT_SRC_SPI_NOR) {
        flash_read_image_from_partition(partition_idx, IMAGE_ID_UBOOT, &pImage);
    } else {
       // nand_read_image_from_cmboot(cmboot_name, IMAGE_ID_UBOOT, &pImage);
    }
    if (pImage == NULL) {
        LOG_INF("Failed to load %s", bl_name);
        return -1;
    }

    LOG_INF("Loading %s...", bl_name);
    psa_status = sec_lib_verify_sw_image(IMAGE_ID_UBOOT, SSCHEME_SHA512_ECDSA_P521,
                                         (uint8_t*)pImage, (uint8_t*)&pImage[sizeof(uboot_image_t)]);
    if (psa_status) {
        LOG_ERR("%s image verify failed psa_status: %d", bl_name, psa_status);
        return (int32_t)psa_status;
    }

    /* ---- Load OP-TEE ---- */
    if (boot_src == BOOT_SRC_SPI_NOR) {
        flash_read_image_from_partition(partition_idx, IMAGE_ID_OPTEE_CONTAINER_HEADER, &pImage);
    } else {
        //nand_read_image_from_cmboot(cmboot_name, IMAGE_ID_OPTEE_CONTAINER_HEADER, &pImage);
    }
    if (pImage == NULL) {
        LOG_INF("Failed to load %s", tzk_name);
        return -1;
    }

    LOG_INF("Loading %s...", tzk_name);
    psa_status = sec_lib_verify_sw_image(IMAGE_ID_OPTEE_CONTAINER_HEADER, SSCHEME_SHA512_ECDSA_P521,
                                         (uint8_t*)pImage, (uint8_t*)&pImage[sizeof(image_info_header_t)]);
    if (psa_status) {
        LOG_ERR("%s image verify failed psa_status: %d", tzk_name, psa_status);
        return (int32_t)psa_status;
    }

    return 0;
}

int32_t xspi_boot_flow(boot_src_t boot_src)
{
    int32_t last_err = -1;

    LOG_INF("XSPI %s: Boot A55", boot_src == BOOT_SRC_SPI_NOR ? "NOR" : "NAND");

    if(boot_src == BOOT_SRC_SPI_NOR) {
        if (get_flash_partition_info() != 0) {
            LOG_INF("Flash partition magic failed");
            return -1;
        }
    }

    /* Try partition A (index 0) first */
    last_err = xspi_boot_from_partition(boot_src, 0, "cmboot_a", BL_A_NAME, TZK_A_NAME);
    if (last_err == 0) {
        return 0; /* Success, partition A booted successfully */
    }

    /* Try partition B (index 1) only if partition A failed */
    LOG_WRN("Boot from partition A failed. Trying partition B");
    last_err = xspi_boot_from_partition(boot_src, 1, "cmboot_b", BL_B_NAME, TZK_B_NAME);

    return last_err;
}

int get_flash_partition_info(void);

uint8_t __preload_buf_start[0x7000];
static int __img_buff_start = 0xba100000;

/**
 * @brief Fetch image from eMMC partition
 *
 * @details Reads an image from the specified eMMC partition. First reads the
 *          image header to validate the image ID and get the image length,
 *          then reads the complete image into the buffer.
 *
 * @param pt_name Name of the partition to read from
 * @param pImage Pointer to store the image buffer address
 *
 * @note Sets *pImage to NULL if image reading fails or image is invalid
 * @note Uses XIP base address for direct memory access to flash
 */
static void emmc_fetch_image(const char *pt_name, uint8_t **pImage)
{
    uint32_t rc;
    imager_header_t *img_hdr = (void *)__img_buff_start;
    uint8_t *Image;

    rc = read_image_by_ptname(pt_name, sizeof(imager_header_t), (void*)img_hdr);
    if (rc) {
        LOG_ERR("EMMC read hdr failed to read %d bytes ret:%d", img_hdr->Length, rc);
        *pImage = NULL;
        return;
    }

    Image = (uint8_t *)__img_buff_start;
    rc = read_image_by_ptname(pt_name, img_hdr->Length, (void*)Image);
    if (rc) {
        LOG_ERR("EMMC read failed to read %d bytes ret:%d", img_hdr->Length, rc);
        *pImage = NULL;
        return;
    }
    *pImage = Image;
}

/**
 * @brief Boot from specific eMMC partition
 *
 * @details Attempts to load and verify SM (System Manager) image from the specified
 *          eMMC partition. Includes security verification if security library is enabled.
 *
 * @param sm_fw_name Name of the eMMC partition to boot from (e.g., SM_FW_A_NAME, SM_FW_B_NAME)
 * @return int32_t - 0 on success, -1 on failure
 *
 * @note This function handles booting from a single specified partition
 */
static int32_t p_boot_from_emmc_partition(const char *sm_fw_name, uint32_t ImageId, uint32_t image_offset)
{
    uint8_t *pImage = NULL;
    imager_header_t *img_hdr = NULL;
    int32_t status;

    pImage = NULL;

    LOG_DBG("Trying SM image from eMMC partition: %s", sm_fw_name);
    emmc_fetch_image(sm_fw_name, &pImage);
    if (pImage == NULL) {
        return -1;
    }

    img_hdr = (imager_header_t*) &pImage[0];
    if (img_hdr->Length < image_offset) {
        LOG_INF("%s image length is too short: 0x%X", sm_fw_name, img_hdr->Length);
        return -1;
    }
    status = sec_lib_verify_sw_image(ImageId, SSCHEME_SHA512_ECDSA_P521, (uint8_t*)pImage, (uint8_t*)&pImage[image_offset]);
    if (status) {
        LOG_ERR("%s image verification failed status: %d", sm_fw_name, status);
        return -1;
    }

    LOG_DBG("SM image verified 0x%x, entry 0x%x", img_hdr->Destination_address,
            img_hdr->image_entry_point);

    return 0;
}

/**
 * @brief Handle boot process from eMMC storage
 *
 * @details Initializes eMMC device, reads GPT partition table, and attempts to
 *          load and verify SM (System Manager) images. Tries SM_A partition first,
 *          then falls back to SM_B partition if SM_A fails. Includes security
 *          verification if security library is enabled.
 *
 * @note This function handles the complete eMMC boot flow including device
 *       initialization, partition switching, image verification, and execution.
 */
void p_boot_from_emmc_handler(void)
{
    int32_t ret;
    int last_rc;
    image_parser_boot_slot_t slot_sel = IMAGE_PARSER_BOOT_SLOT_INVALID;
    int ab_rc;

    /* Buffer size must larger than 0x6800 */
    /* The gpt buff address should be 64byte align for DMA transfer */
    ret = get_partition_info(__preload_buf_start);
    if(ret) {
        LOG_INF("get gpt error!, unable to jump to SM!");
        return;
    } else {
        /* dump_gpt_table(); */
    }

    ab_rc = image_parser_get_boot_slot_from_misc(&slot_sel);
    if (ab_rc != 0) {
        LOG_WRN("A/B: invalid misc metadata; init default slot A");

        ab_rc = image_parser_init_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
        if (ab_rc == 0) {
            slot_sel = IMAGE_PARSER_BOOT_SLOT_A;
        } else {
            ab_rc = image_parser_get_boot_slot_from_misc(&slot_sel);
            if (ab_rc != 0) {
                LOG_WRN("A/B: invalid misc metadata, init slot B");
                ab_rc = image_parser_init_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
                if (ab_rc == 0) {
                    slot_sel = IMAGE_PARSER_BOOT_SLOT_B;
                } else {
                    slot_sel = IMAGE_PARSER_BOOT_SLOT_INVALID;
                }
            }
        }
    }

    if (slot_sel == IMAGE_PARSER_BOOT_SLOT_INVALID) {
        LOG_WRN("A/B: no bootable slots found");
        return;
    }

    if (slot_sel == IMAGE_PARSER_BOOT_SLOT_B) {
        LOG_DBG("A/B: selected slot B from misc; trying B then A");
        last_rc = p_boot_from_emmc_partition(BL_B_NAME, IMAGE_ID_UBOOT, sizeof(uboot_image_t));
        if (last_rc == 0)
            last_rc = p_boot_from_emmc_partition(TZK_B_NAME, IMAGE_ID_OPTEE_CONTAINER_HEADER, sizeof(image_info_header_t));
        if (last_rc == 0)
            goto out;

        (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
        LOG_WRN("Boot from partition B failed. Trying partition A");

        last_rc = p_boot_from_emmc_partition(BL_A_NAME, IMAGE_ID_UBOOT, sizeof(uboot_image_t));
        if (last_rc == 0)
            last_rc = p_boot_from_emmc_partition(TZK_A_NAME, IMAGE_ID_OPTEE_CONTAINER_HEADER, sizeof(image_info_header_t));
        if (last_rc == 0)
            goto out;

        (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
    } else {
        LOG_DBG("A/B: selected slot A (or default); trying A then B");
        last_rc = p_boot_from_emmc_partition(BL_A_NAME, IMAGE_ID_UBOOT, sizeof(uboot_image_t));
        if (last_rc == 0)
            last_rc = p_boot_from_emmc_partition(TZK_A_NAME, IMAGE_ID_OPTEE_CONTAINER_HEADER, sizeof(image_info_header_t));
        if (last_rc == 0)
            goto out;

        (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
        LOG_WRN("Boot from partition A failed. Trying partition B");

        last_rc = p_boot_from_emmc_partition(BL_B_NAME, IMAGE_ID_UBOOT, sizeof(uboot_image_t));
        if (last_rc == 0)
            last_rc = p_boot_from_emmc_partition(TZK_B_NAME, IMAGE_ID_OPTEE_CONTAINER_HEADER, sizeof(image_info_header_t));
        if (last_rc == 0)
            goto out;

        (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
    }

out:
    irq_disable(DT_IRQN(DT_NODELABEL(emmc0)));
    irq_disable(DT_IRQN(DT_NODELABEL(sdhci2)));
    irq_disable(DT_IRQN(DT_NODELABEL(ns16550_uart0)));
    irq_disable(DT_IRQN(DT_NODELABEL(i2c0)));
    irq_disable(DT_IRQN(DT_NODELABEL(i2c1)));
}

/* Image buffer capacity guard. */
#ifndef SD_BOOT_IMAGE_BUF_CAP_BYTES
#define SD_BOOT_IMAGE_BUF_CAP_BYTES (16U * 1024U * 1024U)
#endif

/**
 * @brief Load an image from SD card by partition name
 *
 * @details Reads the image header first to get the image size,
 *          then reads the full image from the specified partition
 *          into the image buffer.
 *
 * @param[in]  pt_name   Partition name to load from
 * @param[out] pImage    Pointer to store the loaded image address
 *
 * @return int32_t 0 on success, -1 on failure
 */
static int32_t sd_load_image_by_ptname(const char *pt_name, uint8_t *img_buf, uint8_t **pImage)
{
    imager_header_t *img_hdr = (imager_header_t *)img_buf;
    uint8_t *Image;
    int32_t rc;
    int pt_index;
    struct gpt_ent gpte;
    uint64_t part_blocks;
    uint64_t part_bytes;

    if (!pt_name || !img_buf || !pImage) {
        return -1;
    }

    rc = read_image_by_ptname(pt_name, sizeof(imager_header_t), (unsigned char *)img_hdr);
    if (rc) {
        LOG_ERR("SD read hdr failed pt=%s size=%u rc=%d",
                  pt_name, (unsigned)sizeof(imager_header_t), (int)rc);
        *pImage = NULL;
        return -1;
    }

    pt_index = find_partition(pt_name);
    if ((pt_index < 0) || (fetch_partition_info(pt_index, &gpte) < 0)) {
        LOG_ERR("SD load: partition not found pt=%s", pt_name);
        *pImage = NULL;
        return -1;
    }

    if (gpte.ent_lba_end < gpte.ent_lba_start) {
        *pImage = NULL;
        return -1;
    }
    part_blocks = (uint64_t)(gpte.ent_lba_end - gpte.ent_lba_start + 1U);
    if (part_blocks > (UINT64_MAX / (uint64_t)SDIO_BLK_SIZE)) {
        LOG_ERR("SD load: partition size overflow pt=%s", pt_name);
        *pImage = NULL;
        return -1;
    }
    part_bytes = part_blocks * (uint64_t)SDIO_BLK_SIZE;

    if ((img_hdr->Length < sizeof(imager_header_t)) || ((uint64_t)img_hdr->Length > part_bytes)) {
        LOG_ERR("SD load: invalid Length=%" PRIu32 " part_bytes=%" PRIu64 " pt=%s",
                  (uint32_t)img_hdr->Length, part_bytes, pt_name);
        *pImage = NULL;
        return -1;
    }
    if ((uint64_t)img_hdr->Length > (uint64_t)SD_BOOT_IMAGE_BUF_CAP_BYTES) {
        LOG_ERR("SD load: image length exceeds buffer cap len=%" PRIu32 " cap=%" PRIu32 " pt=%s",
                  (uint32_t)img_hdr->Length, (uint32_t)SD_BOOT_IMAGE_BUF_CAP_BYTES, pt_name);
        *pImage = NULL;
        return -1;
    }

    Image = img_buf;
    if (img_hdr->Length > sizeof(imager_header_t)) {
        uint32_t remaining = img_hdr->Length - (uint32_t)sizeof(imager_header_t);
        rc = read_image_from_offset(&gpte, (uint32_t)sizeof(imager_header_t), remaining,
                                    (unsigned char *)&Image[sizeof(imager_header_t)]);
        if (rc) {
            LOG_ERR("SD read failed pt=%s remaining=%" PRIu32 " rc=%d",
                      pt_name, remaining, rc);
            *pImage = NULL;
            return -1;
        }
    }

    *pImage = Image;
    return 0;
}

/**
 * @brief Verify a partition image from SD card
 *
 * @details Loads an image from the specified partition, verifies the
 *          Image_ID matches the expected value, and performs secure
 *          image verification using the security library.
 *
 * @param[in] pt_name       Partition name to verify
 * @param[in] image_id      Expected Image_ID value
 * @param[in] image_offset  Offset to the start of the image data for verification
 *
 * @return int32_t 0 on success, -1 on failure
 */
static int32_t sd_verify_partition_image(const char *pt_name, uint32_t image_id, uint32_t image_offset)
{
    uint8_t *pImage = NULL;
    int32_t rc;
    psa_status_t psa_status;
    const imager_header_t *hdr;

    rc = sd_load_image_by_ptname(pt_name, (uint8_t *)__img_buff_start, &pImage);
    if (rc) {
        LOG_ERR("SD load image failed pt=%s rc=%d", pt_name, rc);
        return rc;
    }

    hdr = (const imager_header_t *)pImage;
    if ((hdr->Length < sizeof(imager_header_t)) || (image_offset >= hdr->Length)) {
        LOG_ERR("SD %s: invalid length=%" PRIu32 " image_offset=%" PRIu32 "",
                  pt_name, (uint32_t)hdr->Length, (uint32_t)image_offset);
        return -1;
    }

    if (hdr->Image_ID != image_id) {
        LOG_ERR("SD %s: unexpected Image_ID=0x%08" PRIX32 " expected=0x%08" PRIX32
                  " len=%" PRIu32 " dest=0x%08" PRIX32 " entry=0x%08" PRIX32 "",
                  pt_name,
                  (uint32_t)hdr->Image_ID, (uint32_t)image_id,
                  (uint32_t)hdr->Length,
                  (uint32_t)hdr->Destination_address,
                  (uint32_t)hdr->image_entry_point);
        return -1;
    }

    LOG_INF("Loading %s", pt_name);

    psa_status = sec_lib_verify_sw_image(image_id, SSCHEME_SHA512_ECDSA_P521,
                                         (uint8_t *)pImage, (uint8_t *)&pImage[image_offset]);
    if (psa_status) {
        LOG_ERR("%s image verify failed psa_status: %d", pt_name, psa_status);
        return -1;
    }
    return 0;
}

/**
 * @brief Execute SD card boot flow to load and verify boot images
 *
 * @details Initializes the SDIO host and SD card, parses the GPT partition
 *          table, and loads/verifies the required boot images (U-Boot and
 *          OP-TEE) from the SD card. This function performs the complete
 *          SD boot sequence similar to eMMC boot but using SDIO storage.
 *
 *          The boot flow includes:
 *          - SDIO and SD card initialization
 *          - GPT partition table parsing
 *          - Verification of BL_A (U-Boot) partition
 *          - Verification of TZK_A (OP-TEE container) partition
 *
 * @return int32_t 0 on success, negative value on failure
 */
int32_t sd_boot_flow(void)
{
    int32_t rc;
    image_parser_boot_slot_t slot_sel = IMAGE_PARSER_BOOT_SLOT_INVALID;
    int32_t ab_rc;

    LOG_INF("SD: Boot A55");

    rc = gpt_select_blockdev(GPT_BLOCKDEV_SDIO);
    if (rc) {
        LOG_ERR("SD boot: failed to select SDIO blockdev for GPT");
        goto out_fail;
    }

    /* Buffer size must be >= 0x6800, and the buffer should be 512-byte aligned for DMA. */
    rc = get_partition_info((void *)__preload_buf_start);
    if (rc) {
        LOG_ERR("SD boot: GPT parse failed");
        goto out_fail;
    }

    /* LOG_INF("SD boot: GPT table dump");
    dump_gpt_table(); */

    ab_rc = image_parser_get_boot_slot_from_misc(&slot_sel);
    if (ab_rc != 0) {
        LOG_DBG("A/B: invalid misc metadata; init default slot A");

        ab_rc = image_parser_init_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
        if (ab_rc == 0) {
            slot_sel = IMAGE_PARSER_BOOT_SLOT_A;
        } else {
            ab_rc = image_parser_get_boot_slot_from_misc(&slot_sel);
            if (ab_rc != 0) {
                LOG_DBG("A/B: invalid misc metadata, init slot B");
                ab_rc = image_parser_init_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
                if (ab_rc == 0) {
                    slot_sel = IMAGE_PARSER_BOOT_SLOT_B;
                } else {
                    slot_sel = IMAGE_PARSER_BOOT_SLOT_INVALID;
                }
            }
        }
    }

    if (slot_sel == IMAGE_PARSER_BOOT_SLOT_INVALID) {
        LOG_DBG("A/B: no bootable slots found");
        goto out_fail;
    }

    if (slot_sel == IMAGE_PARSER_BOOT_SLOT_B) {
        LOG_DBG("A/B: selected slot B from misc; trying B then A");

        rc = sd_verify_partition_image(BL_B_NAME, IMAGE_ID_UBOOT, sizeof(uboot_image_t));
        if (rc) {
            LOG_ERR("SD boot: failed to load %s image rc %d", BL_B_NAME, rc);
            (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
            rc = sd_verify_partition_image(BL_A_NAME, IMAGE_ID_UBOOT, sizeof(uboot_image_t));
            if (rc) {
                LOG_ERR("SD boot: failed to load %s image rc %d", BL_A_NAME, rc);
                (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
                goto out_fail;
            }
        }

        rc = sd_verify_partition_image(TZK_B_NAME, IMAGE_ID_OPTEE_CONTAINER_HEADER, sizeof(image_info_header_t));
        if (rc) {
            LOG_ERR("SD boot: failed to load %s image rc %d", TZK_B_NAME, rc);
            (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
            rc = sd_verify_partition_image(TZK_A_NAME, IMAGE_ID_OPTEE_CONTAINER_HEADER, sizeof(image_info_header_t));
            if (rc) {
                LOG_ERR("SD boot: failed to load %s image rc %d", TZK_A_NAME, rc);
                (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
                goto out_fail;
            }
        }
    } else {
        LOG_DBG("A/B: selected slot A (or default); trying A then B");

        rc = sd_verify_partition_image(BL_A_NAME, IMAGE_ID_UBOOT, sizeof(uboot_image_t));
        if (rc) {
            LOG_ERR("SD boot: failed to load %s image rc %d", BL_A_NAME, rc);
            (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
            rc = sd_verify_partition_image(BL_B_NAME, IMAGE_ID_UBOOT, sizeof(uboot_image_t));
            if (rc) {
                LOG_ERR("SD boot: failed to load %s image rc %d", BL_B_NAME, rc);
                (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
                goto out_fail;
            }
        }

        rc = sd_verify_partition_image(TZK_A_NAME, IMAGE_ID_OPTEE_CONTAINER_HEADER, sizeof(image_info_header_t));
        if (rc) {
            LOG_ERR("SD boot: failed to load %s image rc %d", TZK_A_NAME, rc);
            (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
            rc = sd_verify_partition_image(TZK_B_NAME, IMAGE_ID_OPTEE_CONTAINER_HEADER, sizeof(image_info_header_t));
            if (rc) {
                LOG_ERR("SD boot: failed to load %s image rc %d", TZK_B_NAME, rc);
                (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
                goto out_fail;
            }
        }
    }

    irq_disable(DT_IRQN(DT_NODELABEL(emmc0)));
    irq_disable(DT_IRQN(DT_NODELABEL(sdhci2)));
    irq_disable(DT_IRQN(DT_NODELABEL(ns16550_uart0)));
    irq_disable(DT_IRQN(DT_NODELABEL(i2c0)));

    return 0;

out_fail:
    return -1;
}

int main(int argc, char *argv[])
{
	sm_ipc_task();
	sys_mng_task();

#if !defined(CONFIG_SHELL)
	/* Check boot source */
	boot_src_t boot_src = read_boot_src();

	if (boot_src == BOOT_SRC_SPI_NOR || boot_src == BOOT_SRC_SPI_NAND) {
		if (!(boot_src == BOOT_SRC_SPI_NAND)) {
			if (sd_boot_flow() == 0) {
				return 0;
			}
			LOG_INF("SD boot flow failed, falling back to XSPI boot flow");
		}
		(void)xspi_boot_flow(boot_src);
	} else if (boot_src == BOOT_SRC_EMMC) {
		p_boot_from_emmc_handler();
	}
#endif

	while(1) {
		k_msleep(1000);
	}
}
