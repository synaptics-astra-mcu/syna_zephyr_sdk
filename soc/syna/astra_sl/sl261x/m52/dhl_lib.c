/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2025 Synaptics Incorporated
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
*     http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*/


/**
 * @file	dhl_lib.c
 *
 * @brief	This file implements the DHL DDR Memory initialization
 *
 * @details
 */

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include <stddef.h>
#include "dhl_lib.h"
#include "dhl.h"
#include "ddr_params.h"
#include <zephyr/cache.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(ddr, CONFIG_LOG_DEFAULT_LEVEL);

/**
 * @brief DDR setting size
 */
#define DDR_SETTINGS_SIZE    1024
unsigned char saved_ddr_settings[DDR_SETTINGS_SIZE] __aligned(32);

/**
 * @brief DDR parameter structure
 */
struct ddr_param {
    int8_t type;
    const uint8_t *param_table;
    uint32_t param_table_size;
};

#define SOCREG_REGION(addr)			((addr-0xF0000000 + 0xD0000000))
#define MEMMAP_DDR_REG_BASE_ADDRESS		0xf7e40000
#define MEMMAP_MCTRLSS_REG_BASE_ADDRESS		0xf7e50000
#define MEMMAP_MC_DFI0_REG_BASE_ADDRESS		0xf7e52000
#define MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS	0xf7e10000
#define MEMMAP_MTEST_REG_BASE_ADDRESS		0xf7e01000

/**
 * @brief Array of DDR parameters for different DDR types
 */
static struct ddr_param ddr_params[] = {
#if CONFIG_DDR_TYPE == 0
    {DIAG_DHL_DDR_TYPE_DDR3, init_ddr3_2x8_pek_1866_bin, init_ddr3_2x8_pek_1866_bin_len},
#else
    {DIAG_DHL_DDR_TYPE_DDR3, NULL, 0},
#endif
#if CONFIG_DDR_TYPE == 1
    {DIAG_DHL_DDR_TYPE_DDR4, init_ddr4_2x8_pek_3200_bin, init_ddr4_2x8_pek_3200_bin_len},
#else
    {DIAG_DHL_DDR_TYPE_DDR4, NULL, 0},
#endif
#if CONFIG_DDR_TYPE == 2
    {DIAG_DHL_DDR_TYPE_LPDDR4, init_lpddr4_pek_3200_bin, init_lpddr4_pek_3200_bin_len}
#else
    {DIAG_DHL_DDR_TYPE_LPDDR4, NULL, 0},
#endif
};

/**
 * @brief Put character to console
 *
 * @param c Character to be put
 * @return int Number of characters put
 */
static void ddr_putc(char c)
{
    // putchar(c);
}

/**
 * @brief Initialize DDR memory
 *
 * @param config Pointer to DDR configuration structure
 * @return int32_t ddr_status_t on success, -1 on failure
 */
ddr_status_t sys_ddr_init(const ddr_config_t *config)
{
    int ret;

#if CONFIG_DDR_TYPE == 1
    if (CONFIG_DDR_TYPE_DDR4 == 1 && config->type == DIAG_DHL_DDR_TYPE_DDR4)
    {
        ddr_hw_param_t ddr_hw_param = { .type = DDR_TYPE_DDR4, .sub_type = DDR_SUB_TYPE_NONE, .hw_cfg = DDR_HW_CFG_2X8, .rate_mhz = CONFIG_DDR_RATE, .cfg_str = "2x8" };

#if CONFIG_DDR4_CHIP_2X8
        ddr_hw_param.hw_cfg = DDR_HW_CFG_2X8;
        ddr_hw_param.cfg_str = "2x8";
#elif CONFIG_DDR4_CHIP_1X8
        ddr_hw_param.hw_cfg = DDR_HW_CFG_1X8;
        ddr_hw_param.cfg_str = "1x8";
#elif CONFIG_DDR4_CHIP_1X16
        ddr_hw_param.hw_cfg = DDR_HW_CFG_1X16;
        ddr_hw_param.cfg_str = "1x16";
#elif CONFIG_DDR4_CHIP_1X16_C81
        ddr_hw_param.hw_cfg = DDR_HW_CFG_1X16;
        ddr_hw_param.sub_type = DDR_SUB_TYPE_C81;
        ddr_hw_param.cfg_str = "1x16 C81";
#elif CONFIG_DDR4_CHIP_1X16_C82
        ddr_hw_param.hw_cfg = DDR_HW_CFG_1X16;
        ddr_hw_param.sub_type = DDR_SUB_TYPE_C82;
        ddr_hw_param.cfg_str = "1x16 C82";
#else
        /* Dynamically determine DDR4 config from SW straps (bits[3:1])*/
        LOG_ERR("SW straps for DDR configuration not supported on RDK board");
        return -EINVAL;
#endif
        if (!config->warm_boot) {
            /*LOG_INF("SW_STRAP:0x%02X", read_sw_strap());*/
            LOG_INF("Init %s %s @ %d", config->type ? (config->type == DIAG_DHL_DDR_TYPE_DDR4 ? "DDR4" : "LPDDR4") : "DDR3",
                                                    ddr_hw_param.cfg_str, ddr_hw_param.rate_mhz);
        }

        ddr_params[ddr_hw_param.type].type = ddr_hw_param.type;
        switch (ddr_hw_param.hw_cfg) {
            case DDR_HW_CFG_2X8:
                if(ddr_hw_param.type == DDR_TYPE_DDR4) {
                    if (ddr_hw_param.rate_mhz == 3200) {
                        ddr_params[ddr_hw_param.type].param_table = init_ddr4_2x8_pek_3200_bin;
                        ddr_params[ddr_hw_param.type].param_table_size = init_ddr4_2x8_pek_3200_bin_len;
                    } else if (ddr_hw_param.rate_mhz == 1600) {
                        ddr_params[ddr_hw_param.type].param_table = init_ddr4_2x8_pek_1600_bin;
                        ddr_params[ddr_hw_param.type].param_table_size = init_ddr4_2x8_pek_1600_bin_len;
                    } else {
                        LOG_ERR("Unsupported DDR rate: %d", ddr_hw_param.rate_mhz);
                        return DDR_INIT_ERROR_PARAM;
                    }
                } else {
                    LOG_ERR("Unsupported DDR type: %d", ddr_hw_param.type);
                    return DDR_INIT_ERROR_PARAM;
                }
                break;
            case DDR_HW_CFG_1X8:
                ddr_params[ddr_hw_param.type].param_table = init_ddr4_1x8_b0_pek_3200_bin;
                ddr_params[ddr_hw_param.type].param_table_size = init_ddr4_1x8_b0_pek_3200_bin_len;
                break;
            case DDR_HW_CFG_1X16:
                if (ddr_hw_param.sub_type == DDR_SUB_TYPE_C81) {
                    ddr_params[ddr_hw_param.type].param_table = init_ddr4_1x16_c81_3200_bin;
                    ddr_params[ddr_hw_param.type].param_table_size = init_ddr4_1x16_c81_3200_bin_len;
                } else if (ddr_hw_param.sub_type == DDR_SUB_TYPE_C82) {
                    ddr_params[ddr_hw_param.type].param_table = init_ddr4_1x16_c82_3200_bin;
                    ddr_params[ddr_hw_param.type].param_table_size = init_ddr4_1x16_c82_3200_bin_len;
                } else {
                    ddr_params[ddr_hw_param.type].param_table = init_ddr4_1x16_pek_3200_bin;
                    ddr_params[ddr_hw_param.type].param_table_size = init_ddr4_1x16_pek_3200_bin_len;
                }
                break;
            default:
                LOG_ERR("Invalid DDR config from strap: %d", ddr_hw_param.hw_cfg);
                return DDR_INIT_ERROR_PARAM;
        }
    }
#else
    LOG_INF("Init %s @ %d", (config->type == DIAG_DHL_DDR_TYPE_LPDDR4) ? "LPDDR4" : "DDR3", CONFIG_DDR_RATE);
#endif

    if (ddr_params[config->type].param_table == NULL) {
        LOG_ERR("No valid params for DDR type %d", config->type);
        return DDR_INIT_ERROR_UNSUPPORTED;
    }

    ret = dhl_set_putc_func(ddr_putc);
    if (ret != 0) {
        LOG_ERR("dhl_set_putc_func failed rc %d", ret);
        return DDR_INIT_ERROR_CALLBACK;
    }

    ret = dhl_ddr_set_reg_bases(SOCREG_REGION(MEMMAP_DDR_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MCTRLSS_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MC_DFI0_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MTEST_REG_BASE_ADDRESS));

    if (ret != 0) {
        LOG_ERR("dhl_ddr_set_reg_bases failed rc %d", ret);
        return DDR_INIT_ERROR_REG_BASE;
    }

    ret = dhl_ddr_init(config->type,
                       (void *)(ddr_params[config->type].param_table),
                       ddr_params[config->type].param_table_size, (config->warm_boot ? 1 : 0),
                       saved_ddr_settings, sizeof(saved_ddr_settings), 0);
    sys_cache_data_flush_range(saved_ddr_settings, sizeof(saved_ddr_settings));
    if (ret != 0) {
        LOG_ERR("dhl_ddr_init failed rc %d", ret);
        return DDR_INIT_ERROR_DHL_INIT;
    }

    return DDR_INIT_SUCCESS;
}

ddr_status_t sys_ddr_suspend(void)
{
    int ret;

    ret = dhl_set_putc_func(ddr_putc);
    if (ret != 0) {
        LOG_ERR("dhl_set_putc_func failed rc %d", ret);
        return DDR_INIT_ERROR_CALLBACK;
    }

    ret = dhl_ddr_set_reg_bases(SOCREG_REGION(MEMMAP_DDR_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MCTRLSS_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MC_DFI0_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MTEST_REG_BASE_ADDRESS));

    if (ret != 0) {
        LOG_ERR("dhl_ddr_set_reg_bases failed rc %d", ret);
        return DDR_INIT_ERROR_REG_BASE;
    }

    ret = dhl_ddr_sr_enter(1);
    if (ret != 0) {
        LOG_ERR("dhl_ddr_sr_enter failed rc %d", ret);
        return DDR_INIT_ERROR_DHL_INIT;
    }
    return DDR_INIT_SUCCESS;
}

ddr_status_t sys_ddr_power_down(void)
{
    int ret;

    ret = dhl_set_putc_func(ddr_putc);
    if (ret != 0) {
        LOG_ERR("dhl_set_putc_func failed rc %d", ret);
        return DDR_INIT_ERROR_CALLBACK;
    }

    ret = dhl_ddr_set_reg_bases(SOCREG_REGION(MEMMAP_DDR_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MCTRLSS_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MC_DFI0_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MTEST_REG_BASE_ADDRESS));

    if (ret != 0) {
        LOG_ERR("dhl_ddr_set_reg_bases failed rc %d", ret);
        return DDR_INIT_ERROR_REG_BASE;
    }

    ret = dhl_ddr_sdram_power_down_prepare();
    if (ret != 0) {
        LOG_ERR("dhl_ddr_sdram_power_down_prepare failed rc %d", ret);
        return DDR_INIT_ERROR_DHL_INIT;
    }
    return DDR_INIT_SUCCESS;
}


ddr_status_t sys_ddr_power_up(void)
{
    int ret;

    ret = dhl_set_putc_func(ddr_putc);
    if (ret != 0) {
        LOG_ERR("dhl_set_putc_func failed rc %d", ret);
        return DDR_INIT_ERROR_CALLBACK;
    }

    ret = dhl_ddr_set_reg_bases(SOCREG_REGION(MEMMAP_DDR_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MCTRLSS_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MC_DFI0_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS),
                                SOCREG_REGION(MEMMAP_MTEST_REG_BASE_ADDRESS));

    if (ret != 0) {
        LOG_ERR("dhl_ddr_set_reg_bases failed rc %d", ret);
        return DDR_INIT_ERROR_REG_BASE;
    }

    ret = dhl_ddr_sdram_power_up_reinit();
    if (ret != 0) {
        LOG_ERR("dhl_ddr_sdram_power_up_reinit failed rc %d", ret);
        return DDR_INIT_ERROR_DHL_INIT;
    }
    return DDR_INIT_SUCCESS;
}
