# Copyright (c) 2026 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

zephyr_sources(
  soc.c
  )

if(CONFIG_PM AND NOT CONFIG_MCUBOOT)
zephyr_sources(power.c)
zephyr_sources_ifdef(CONFIG_SHELL pm_shell.c)
endif()

zephyr_library_sources_ifdef(CONFIG_CPU_HAS_CUSTOM_FIXED_SOC_MPU_REGIONS mpu_regions.c)

zephyr_include_directories(${CMAKE_CURRENT_SOURCE_DIR})
zephyr_library_include_directories(${CMAKE_CURRENT_SOURCE_DIR})

set(SOC_LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/linker.ld
    CACHE INTERNAL ""
)

if(CONFIG_SOC_SRW1500)
    if(CONFIG_MCUBOOT)
        if(CONFIG_SRW1500_SRAM_RECOVERY)
            zephyr_sources(sram_security_counter.c)
            zephyr_include_directories(${ZEPHYR_MCUBOOT_MODULE_DIR}/boot/bootutil/include)
        endif()
        return()
    endif()
    if(CONFIG_FLASH_BASE_ADDRESS STREQUAL "0x28000000" OR
       (CONFIG_BUILD_WITH_TFM AND NOT CONFIG_XIP))
        set_property(TARGET zephyr_property_target PROPERTY
            TFM_NS_HEX_ADDRESS_OFFSET 0x10000000
        )
    endif()

    # --- Generate full image ---
    set(SRSDK_TOOLS_DIR ${ZEPHYR_BASE}/../srsdk_tools)
    set(SRW1500_TOOLS_DIR ${SRSDK_TOOLS_DIR}/srw1500_tools)
    set(SRW1500_INPUT_FILES_DIR ${SRW1500_TOOLS_DIR}/input_files)
    set(OUT_DIR ${CMAKE_BINARY_DIR}/zephyr)
    set(FLASH_INPUT_DIR ${SRW1500_INPUT_FILES_DIR})
    set(TFM_OUT_DIR ${CMAKE_BINARY_DIR}/tfm/bin)

    dt_chosen(SRW1500_FLASH_CTRL_PATH PROPERTY "zephyr,flash-controller")
    dt_nodelabel(SRW1500_XSPI_PATH NODELABEL "xspi")
    set(SRW1500_IS_XSPI_BUILD FALSE)
    if(DEFINED SRW1500_FLASH_CTRL_PATH AND DEFINED SRW1500_XSPI_PATH AND
        "${SRW1500_FLASH_CTRL_PATH}" STREQUAL "${SRW1500_XSPI_PATH}")
        set(SRW1500_IS_XSPI_BUILD TRUE)
    endif()

    set(APP_SIGNED_BIN ${OUT_DIR}/${KERNEL_NAME}.signed.bin)
    set(XSPI_OUTPUT_BIN ${OUT_DIR}/srw1500_zephyr_full_flash.bin)
    set(FLASH_TOOLS_DIR ${SRW1500_TOOLS_DIR})
    set(FLASH_SIGN_SCRIPT ${FLASH_TOOLS_DIR}/srw1500_image_gen.py)
    set(APBL_SIGNED_BIN ${OUT_DIR}/srw1500_apbl_signed.bin)
    set(FLASH_CREATE_SCRIPT ${FLASH_TOOLS_DIR}/createflashbin.py)
    set(FLASH_STRIP_SCRIPT ${FLASH_TOOLS_DIR}/strip_command.py)
    set(FLASH_WLAN_SCRIPT ${FLASH_TOOLS_DIR}/gen_wlan_flash_image.py)
    set(APBL_FLASH_SIGNED_BIN ${OUT_DIR}/srw1500_flash_apbl_signed.bin)
    if (CONFIG_OTP_PROVISIONED_ENABLED)
        set(SPK_FLASH_BIN  ${FLASH_INPUT_DIR}/v0.0.1-rc9-SPK_k1a_noopcodeheader.bin)
        set(KEYS_FLASH_BIN ${FLASH_INPUT_DIR}/Keys_NoHeader.bin)
        set(APBL_FLASH_BIN ${FLASH_INPUT_DIR}/srw1500_flash_apbl_signed.bin)
    elseif(CONFIG_OTP_PROVISIONED_V2_ENABLED)
        set(SPK_FLASH_BIN  ${FLASH_INPUT_DIR}/v0.0.1-rc9-SPK_otp_k1a_signed_noopcodeheader.bin)
        set(KEYS_FLASH_BIN ${FLASH_INPUT_DIR}/Keys_hsm_OTP_K0_signed_NoHeader.bin)
        set(APBL_FLASH_BIN ${FLASH_INPUT_DIR}/srw1500_flash_apbl_signed_otp_k1b.bin)
    else()
        set(SPK_FLASH_BIN  ${FLASH_INPUT_DIR}/v0.0.1-rc9-SPK_rom_k0_signed_noopcodeheader.bin)
        set(KEYS_FLASH_BIN ${FLASH_INPUT_DIR}/Keys_NoHeader.bin)
        set(APBL_FLASH_BIN ${FLASH_INPUT_DIR}/srw1500_flash_apbl_signed.bin)
    endif()

    if(CONFIG_BUILD_WITH_TFM)
        # TF-M's wrapper signs the merged Secure/Non-Secure image after zephyr_final.
        set(COMBINED_SIGNED_BIN ${OUT_DIR}/tfm_s_zephyr_ns_signed.bin)
    else()
        set(COMBINED_SIGNED_BIN ${OUT_DIR}/${KERNEL_NAME}.signed.bin)
    endif()

    if(NOT EXISTS ${FLASH_SIGN_SCRIPT})
        message(FATAL_ERROR "Missing ${FLASH_SIGN_SCRIPT}. Set up srw1500_tools/")
    endif()

    if (SRW1500_IS_XSPI_BUILD)
        add_custom_command(
            OUTPUT ${APBL_SIGNED_BIN}
            COMMAND ${CMAKE_COMMAND} -E echo "Generating srw1500_apbl_signed.bin ..."
            COMMAND ${Python3_EXECUTABLE} ${FLASH_SIGN_SCRIPT}
                -f ${OUT_DIR}/../../mcuboot/zephyr/zephyr.bin
                -private ${FLASH_TOOLS_DIR}/priv_4.pem
                -public ${FLASH_TOOLS_DIR}/pub_4.pem
                -i APBL
                -a ${OUT_DIR}/../../mcuboot/zephyr/zephyr.elf
                -o ${APBL_SIGNED_BIN}
            DEPENDS
                ${OUT_DIR}/../../mcuboot/zephyr/zephyr.bin
                ${OUT_DIR}/../../mcuboot/zephyr/zephyr.elf
            COMMENT "Generating srw1500_apbl_signed.bin"
        )

        add_custom_command(
            OUTPUT ${APBL_FLASH_SIGNED_BIN}
            COMMAND ${Python3_EXECUTABLE}
                ${FLASH_TOOLS_DIR}/strip_command.py
                ${APBL_SIGNED_BIN}
                ${APBL_FLASH_SIGNED_BIN}
            DEPENDS ${APBL_SIGNED_BIN}
            COMMENT "Stripping first 32 bytes from srw1500_apbl_signed.bin"
        )
        add_custom_target(srw1500_apbl_image ALL DEPENDS ${APBL_FLASH_SIGNED_BIN})

        if(CONFIG_BT_SECURE_BOOT)
            set(BT_FW_BIN ${FLASH_INPUT_DIR}/srw1500-asic-patch_ram-slna-combo-ctr_bt_betarc2_secure.pkg)
        else()
            set(BT_FW_BIN ${ZEPHYR_BASE}/../zephyr_srsdk/modules/hal_synaptics/bt/bt-firmware/srw1500/srw1500-asic-patch_ram-slna-combo-ctr.meta)
        endif()

        if(CONFIG_WIFI_ENABLED)
            set(WLAN_IMG_DIR ${ZEPHYR_BASE}/../zephyr_srsdk/modules/hal_synaptics/wifi/lib/syn765x/)
            set(GEN_WLAN_FLASH_IMG ${FLASH_WLAN_SCRIPT})

            # Check WLAN images and gen_wlan_flash_image.py are present
            if(EXISTS ${WLAN_IMG_DIR} AND EXISTS ${GEN_WLAN_FLASH_IMG})
                if(CONFIG_WLAN_SECURE_BOOT)
                    file(GLOB WLAN_FW_PKG "${WLAN_IMG_DIR}/rtecdc.pkg")
                    if(NOT WLAN_FW_PKG)
                        message(FATAL_ERROR "rtecdc.pkg not found in ${WLAN_IMG_DIR}")
                    endif()
                else()
                    file(GLOB WLAN_FW_PKG "${WLAN_IMG_DIR}/rtecdc.bin")
                    if(NOT WLAN_FW_PKG)
                        message(FATAL_ERROR "rtecdc.bin not found in ${WLAN_IMG_DIR}")
                    endif()
                endif()

                # Match only nvram.txt
                file(GLOB WLAN_NVRAM "${WLAN_IMG_DIR}/nvram.txt")
                if(NOT WLAN_NVRAM)
                    message(FATAL_ERROR "nvram.txt not found in ${WLAN_IMG_DIR}")
                endif()

                # Match only master.clm_blob
                file(GLOB WLAN_CLM "${WLAN_IMG_DIR}/master.clm_blob")
                if(NOT WLAN_CLM)
                    message(FATAL_ERROR "master.clm_blob not found in ${WLAN_IMG_DIR}")
                endif()

                if(CONFIG_WLAN_SECURE_BOOT)
                    set(WLAN_IMG_NAME "syn765x-secure_wlan_flash_img.bin")
                else()
                    set(WLAN_IMG_NAME "syn765x-non_secure_wlan_flash_img.bin")
                endif()

                # Generate WLAN flash image (non-secure for DEV, secure for release)
                if(CONFIG_WLAN_SECURE_BOOT)
                    set(GEN_WLAN_ARGS --secure --fw ${WLAN_FW_PKG})
                else()
                    set(GEN_WLAN_ARGS --fw ${WLAN_FW_PKG})
                endif()

                set(GEN_WLAN_DEPS ${WLAN_FW_PKG} ${GEN_WLAN_FLASH_IMG})
                list(APPEND GEN_WLAN_ARGS --nvram ${WLAN_NVRAM})
                list(APPEND GEN_WLAN_DEPS ${WLAN_NVRAM})
                list(APPEND GEN_WLAN_ARGS --clm ${WLAN_CLM})
                list(APPEND GEN_WLAN_DEPS ${WLAN_CLM})

                # Include the generated wlan_flash_img.bin with whole flash image
                set(WLAN_BIN ${OUT_DIR}/${WLAN_IMG_NAME})

                add_custom_command(
                    OUTPUT ${WLAN_BIN}
                    COMMAND ${Python3_EXECUTABLE}
                ${GEN_WLAN_FLASH_IMG}
                        ${GEN_WLAN_ARGS}
                        --out ${WLAN_BIN}
                    DEPENDS ${GEN_WLAN_DEPS}
                    COMMENT "Generating WLAN flash image: ${WLAN_IMG_NAME}"
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
                )
                message(STATUS "WLAN: Auto-generating flash image from ${WLAN_IMG_DIR}")
            else()
                message(FATAL_ERROR "WLAN FW assets (${WLAN_IMG_DIR}) or gen_wlan_flash_image.py not found.")
            endif()
            set(WLAN_FLASH_IMG_ENTRY ${WLAN_BIN} 0x480000)

        else()
            set(WLAN_FLASH_IMG_ENTRY "")
        endif()

        add_custom_command(
            OUTPUT ${XSPI_OUTPUT_BIN}
            COMMAND ${Python3_EXECUTABLE} ${FLASH_CREATE_SCRIPT} ${XSPI_OUTPUT_BIN}
                ${FLASH_INPUT_DIR}/partition_attr_flash_2000.bin 0x2000
                ${FLASH_INPUT_DIR}/attr_flash_0000.bin 0x0
                ${KEYS_FLASH_BIN} 0x4000
                ${SPK_FLASH_BIN} 0xB000
                ${APBL_FLASH_BIN} 0x2AD8C
                ${COMBINED_SIGNED_BIN} 0x72000
                ${WLAN_FLASH_IMG_ENTRY}
                ${BT_FW_BIN} 0x600000
            DEPENDS
                ${COMBINED_SIGNED_BIN}
                ${KEYS_FLASH_BIN}
                ${SPK_FLASH_BIN}
                ${APBL_FLASH_BIN}
                ${WLAN_BIN}
                ${BT_FW_BIN}
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            COMMENT "Generating ${XSPI_OUTPUT_BIN}"
        )

        add_custom_target(m52_fw_xspi_bin ALL DEPENDS ${XSPI_OUTPUT_BIN})
        add_custom_command(
            TARGET m52_fw_xspi_bin POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy ${APP_SIGNED_BIN} ${OUT_DIR}/srw1500_zephyr_m52_flash.bin
            COMMENT "Copying m52 flash image to out dir"
        )
        add_dependencies(m52_fw_xspi_bin srw1500_apbl_image)
        add_custom_command(
            TARGET m52_fw_xspi_bin POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E rm -f
                ${FLASH_TOOLS_DIR}/SPK_SHA512.bin
                ${FLASH_TOOLS_DIR}/SPK_SHA256_in.bin
                ${FLASH_TOOLS_DIR}/SPK_SHA256_out.bin
                ${FLASH_TOOLS_DIR}/SPK_Signature.bin
            COMMENT "Cleaning signing artifacts"
        )
        set_property(TARGET runners_yaml_props_target PROPERTY bin_file srw1500_zephyr_full_flash.bin)
    else()
        if(NOT CONFIG_BUILD_WITH_TFM OR NOT CONFIG_TFM_BL2)
            message(FATAL_ERROR "SRW1500 SRAM packaging requires TF-M-integrated MCUboot BL2")
        endif()
        set(RAM_BOOT_ELF ${CMAKE_BINARY_DIR}/../mcuboot/zephyr/zephyr.elf)
        set(RAM_BOOT_BIN ${CMAKE_BINARY_DIR}/../mcuboot/zephyr/zephyr.bin)
        set(RAM_OUTPUT_BIN ${OUT_DIR}/srw1500_zephyr_full_ram.bin)
        set(RAM_PRIVATE_KEY ${SRW1500_TOOLS_DIR}/priv_4.pem)
        set(RAM_PUBLIC_KEY ${SRW1500_TOOLS_DIR}/pub_4.pem)
        file(GLOB RAM_SIGNING_KEY_DEPENDS CONFIGURE_DEPENDS
            "${RAM_PRIVATE_KEY}" "${RAM_PUBLIC_KEY}")
        # Track key removal as well as addition without requiring missing files.
        set(RAM_SIGNING_KEY_STATE ${CMAKE_CURRENT_BINARY_DIR}/apbl_signing_keys.txt)
        file(GENERATE OUTPUT ${RAM_SIGNING_KEY_STATE}
            CONTENT "${RAM_SIGNING_KEY_DEPENDS}\n")
        if(CONFIG_OTP_PROVISIONED_V2_ENABLED)
            set(RAM_SPK ${SRW1500_INPUT_FILES_DIR}/v0.0.1-rc9-SPK_otp_k1a_signed.bin)
            set(RAM_KEYS ${SRW1500_INPUT_FILES_DIR}/Keys_hsm_OTP_K0_signed.bin)
            set(RAM_APBL ${SRW1500_INPUT_FILES_DIR}/srw1500_apbl_signed_otp_k1b.bin)
        elseif(CONFIG_OTP_PROVISIONED_ENABLED)
            set(RAM_SPK ${SRW1500_INPUT_FILES_DIR}/v0.0.1-rc9-SPK_k1a.bin)
            set(RAM_KEYS ${SRW1500_INPUT_FILES_DIR}/keys.bin)
            set(RAM_APBL ${SRW1500_INPUT_FILES_DIR}/srw1500_apbl_signed.bin)
        else()
            set(RAM_SPK ${SRW1500_INPUT_FILES_DIR}/v0.0.1-rc9-SPK_rom_k0_signed.bin)
            set(RAM_APBL ${SRW1500_INPUT_FILES_DIR}/srw1500_apbl_signed.bin)
        endif()
        add_custom_command(
            OUTPUT ${APBL_SIGNED_BIN}
            COMMAND ${Python3_EXECUTABLE} ${FLASH_SIGN_SCRIPT}
                -f ${RAM_BOOT_BIN}
                -private ${FLASH_TOOLS_DIR}/priv_4.pem
                -public ${FLASH_TOOLS_DIR}/pub_4.pem
                -i APBL
                -a ${RAM_BOOT_ELF}
                --artifact-dir ${CMAKE_BINARY_DIR}/apbl_signing
                -o ${APBL_SIGNED_BIN}
            DEPENDS
                ${OUT_DIR}/../../mcuboot/zephyr/zephyr.bin
                ${OUT_DIR}/../../mcuboot/zephyr/zephyr.elf
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            COMMENT "Generating srw1500_apbl_signed.bin from SRAM MCUboot"
            VERBATIM
        )
        set(RAM_INPUTS ${RAM_SPK} ${APBL_SIGNED_BIN})
        if(CONFIG_OTP_PROVISIONED_ENABLED OR CONFIG_OTP_PROVISIONED_V2_ENABLED)
            set(RAM_INPUTS ${RAM_KEYS} ${RAM_SPK} ${RAM_KEYS}
                ${APBL_SIGNED_BIN})
        endif()
        add_custom_command(
            OUTPUT ${RAM_OUTPUT_BIN}
            COMMAND ${CMAKE_COMMAND} -E cat ${RAM_INPUTS} > ${RAM_OUTPUT_BIN}
            DEPENDS ${RAM_INPUTS}
            VERBATIM
        )
        add_custom_target(srw1500_apbl_image ALL DEPENDS ${APBL_SIGNED_BIN})
        if(TARGET tfm)
            add_dependencies(srw1500_apbl_image tfm)
        endif()
        add_custom_target(m52_fw_ram_bin ALL DEPENDS ${RAM_OUTPUT_BIN})
        # Runs after the Zephyr ELF and the signed TF-M + Zephyr image exist.
        add_custom_target(srw1500_sram_layout_check ALL
            COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_LIST_DIR}/check_sram_layout.py
                --readelf ${CMAKE_READELF}
                --bl2 ${RAM_BOOT_ELF}
                --tfm ${CMAKE_BINARY_DIR}/tfm/bin/tfm_s.elf
                --zephyr ${OUT_DIR}/zephyr.elf
                --image ${OUT_DIR}/tfm_s_zephyr_ns_signed.bin
            COMMENT "Checking SRAM layout"
            VERBATIM
        )
        add_dependencies(srw1500_sram_layout_check zephyr_final)
        set_property(TARGET runners_yaml_props_target PROPERTY bin_file srw1500_zephyr_full_ram.bin)
        return()
    endif()
endif()
