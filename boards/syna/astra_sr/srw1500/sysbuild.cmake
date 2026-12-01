#
# Copyright 2026, Synaptics Incorporated
#
# SPDX-License-Identifier: Apache-2.0
#

if(TARGET ${DEFAULT_IMAGE})
	set(SRW1500_BUILD_IN_SRAM ${SB_CONFIG_SRW1500_SRAM_BUILD})
	zephyr_get(SRW1500_APP_EXTRA_CONF_FILE MERGE
		VAR ${DEFAULT_IMAGE}_EXTRA_CONF_FILE EXTRA_CONF_FILE)
	set(${DEFAULT_IMAGE}_EXTRA_CONF_FILE
		${SRW1500_APP_EXTRA_CONF_FILE})
	if(BOARD_QUALIFIERS MATCHES "(^|/)ns$")
		set(SRW1500_TFM_APP_CONF_FILE
			${CMAKE_CURRENT_LIST_DIR}/sysbuild/application_tfm.conf)
		list(APPEND SRW1500_APP_EXTRA_CONF_FILE
			${SRW1500_TFM_APP_CONF_FILE})
		list(REMOVE_DUPLICATES SRW1500_APP_EXTRA_CONF_FILE)
		set(${DEFAULT_IMAGE}_EXTRA_CONF_FILE
			${SRW1500_APP_EXTRA_CONF_FILE}
			CACHE STRING "SRW1500 TF-M application configuration" FORCE)
	endif()
	# Select the bootloader layout before configuring either image.
	foreach(conf_file IN LISTS SRW1500_APP_EXTRA_CONF_FILE)
		cmake_path(ABSOLUTE_PATH conf_file BASE_DIRECTORY "${APP_DIR}")
		set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${conf_file}")
		file(STRINGS "${conf_file}" xip_settings
			REGEX "^(CONFIG_XIP=[yn]|# CONFIG_XIP is not set)$")
		foreach(setting IN LISTS xip_settings)
			if(setting STREQUAL "CONFIG_XIP=y")
				set(SRW1500_BUILD_IN_SRAM FALSE)
			else()
				set(SRW1500_BUILD_IN_SRAM TRUE)
			endif()
		endforeach()
	endforeach()

	if(SRW1500_BUILD_IN_SRAM)
		message(STATUS "SRW1500 MCUboot profile: sram_tfm")
		if(NOT SB_CONFIG_BOOTLOADER_MCUBOOT OR NOT TARGET mcuboot)
			message(FATAL_ERROR "SRW1500 SRAM recovery requires standalone MCUboot")
		endif()
		if(NOT SB_CONFIG_BOOT_SIGNATURE_TYPE_NONE AND
		   NOT SB_CONFIG_BOOT_SIGNATURE_TYPE_ECDSA_P256)
			message(FATAL_ERROR "SRW1500 SRAM recovery supports MCUboot signature types NONE or ECDSA_P256")
		endif()
		set(mcuboot_BOARD srw1500_rdk/srw1500 CACHE STRING "Secure SRAM MCUboot board" FORCE)
		set_property(TARGET mcuboot PROPERTY BOARD srw1500_rdk/srw1500)
		set(mcuboot_DTS_SOURCE
			${CMAKE_CURRENT_LIST_DIR}/sysbuild/mcuboot.dts
			CACHE INTERNAL "MCUboot base devicetree" FORCE)
		set(mcuboot_EXTRA_CONF_FILE
			${CMAKE_CURRENT_LIST_DIR}/sysbuild/mcuboot_sram.conf
			CACHE INTERNAL "SRAM MCUboot configuration" FORCE)
		set(mcuboot_DTC_OVERLAY_FILE
			${CMAKE_CURRENT_LIST_DIR}/sysbuild/mcuboot_sram.overlay
			CACHE INTERNAL "SRAM MCUboot memory layout" FORCE)
		if(SB_CONFIG_SRW1500_SRAM_RECOVERY_SDIO)
			set_config_bool(mcuboot CONFIG_BOOT_SERIAL_UART n)
			set_config_bool(mcuboot CONFIG_BOOT_SERIAL_CDC_ACM n)
			set_config_bool(mcuboot CONFIG_BOOT_SERIAL_SDIO y)
			set_config_bool(mcuboot CONFIG_DCACHE n)
		else()
			set_config_bool(mcuboot CONFIG_BOOT_SERIAL_UART y)
		endif()
		list(APPEND ${DEFAULT_IMAGE}_EXTRA_CONF_FILE
			${CMAKE_CURRENT_LIST_DIR}/sysbuild/application_sram.conf)
		list(REMOVE_DUPLICATES ${DEFAULT_IMAGE}_EXTRA_CONF_FILE)
		set(${DEFAULT_IMAGE}_EXTRA_CONF_FILE
			${${DEFAULT_IMAGE}_EXTRA_CONF_FILE}
			CACHE STRING "SRAM application configuration" FORCE)
		list(APPEND ${DEFAULT_IMAGE}_EXTRA_DTC_OVERLAY_FILE
			${CMAKE_CURRENT_LIST_DIR}/sysbuild/application_sram.overlay)
		list(REMOVE_DUPLICATES ${DEFAULT_IMAGE}_EXTRA_DTC_OVERLAY_FILE)
		set(${DEFAULT_IMAGE}_EXTRA_DTC_OVERLAY_FILE
			${${DEFAULT_IMAGE}_EXTRA_DTC_OVERLAY_FILE}
			CACHE STRING "SRAM application memory layout" FORCE)
		if(SB_CONFIG_BOOT_SIGNATURE_TYPE_ECDSA_P256)
			set_config_string(${DEFAULT_IMAGE} CONFIG_TFM_KEY_FILE_S "${SB_CONFIG_BOOT_SIGNATURE_KEY_FILE}")
		endif()
		add_dependencies(${DEFAULT_IMAGE} mcuboot)
		set_property(TARGET mcuboot PROPERTY MCUBOOT_FOOTER_UPDATE_IMAGES "")
		return()
	endif()
	if(NOT SB_CONFIG_BOOTLOADER_MCUBOOT OR NOT TARGET mcuboot)
		return()
	endif()
	set(mcuboot_BOARD srw1500_rdk/srw1500 CACHE STRING "Secure XIP MCUboot board" FORCE)
	set_property(TARGET mcuboot PROPERTY BOARD srw1500_rdk/srw1500)
	set(mcuboot_DTS_SOURCE
		${CMAKE_CURRENT_LIST_DIR}/sysbuild/mcuboot.dts
		CACHE INTERNAL "MCUboot base devicetree" FORCE)
	if(BOARD_QUALIFIERS MATCHES "(^|/)ns$")
		set(SRW1500_MCUBOOT_PROFILE xip_tfm)
	else()
		set(SRW1500_MCUBOOT_PROFILE xip_secure)
	endif()
	message(STATUS "SRW1500 MCUboot profile: ${SRW1500_MCUBOOT_PROFILE}")
	option(SRW1500_BUILD_SIGNED_APBL "Package a locally built, trusted-key-signed Secure MCUboot" OFF)
	if(SRW1500_BUILD_SIGNED_APBL)
		if(NOT SB_CONFIG_BOOT_SIGNATURE_TYPE_ECDSA_P256 OR
		   NOT EXISTS "${SB_CONFIG_BOOT_SIGNATURE_KEY_FILE}")
			message(FATAL_ERROR "Signed APBL requires ECDSA_P256 and an explicit application verification key")
		endif()
		foreach(key SRW1500_APBL_PRIVATE_KEY SRW1500_APBL_PUBLIC_KEY)
			if(NOT DEFINED ${key} OR NOT EXISTS "${${key}}")
				message(FATAL_ERROR "Set ${key} to an existing trusted APBL key file")
			endif()
		endforeach()
		set(mcuboot_BOARD srw1500_rdk/srw1500 CACHE STRING "Secure MCUboot board" FORCE)
		set_property(TARGET mcuboot PROPERTY BOARD srw1500_rdk/srw1500)
		set_config_int(mcuboot CONFIG_FLASH_BASE_ADDRESS 0x38000000)
		set_config_bool(mcuboot CONFIG_TRUSTED_EXECUTION_SECURE y)
		set_config_bool(mcuboot CONFIG_BOOT_SIGNATURE_TYPE_NONE n)
		set_config_bool(mcuboot CONFIG_BOOT_SIGNATURE_TYPE_ECDSA_P256 y)
		set_config_string(${DEFAULT_IMAGE} CONFIG_TFM_KEY_FILE_S "${SB_CONFIG_BOOT_SIGNATURE_KEY_FILE}")
		set_config_string(${DEFAULT_IMAGE} CONFIG_TFM_KEY_FILE_NS "${SB_CONFIG_BOOT_SIGNATURE_KEY_FILE}")
	endif()
	set(mcuboot_EXTRA_CONF_FILE
			"${CMAKE_CURRENT_LIST_DIR}/sysbuild/mcuboot.conf;${CMAKE_CURRENT_LIST_DIR}/sysbuild/mcuboot_${SRW1500_MCUBOOT_PROFILE}.conf"
			CACHE INTERNAL "Mode-specific XIP MCUboot configuration" FORCE
	)
	set(mcuboot_DTC_OVERLAY_FILE
			"${CMAKE_CURRENT_LIST_DIR}/sysbuild/mcuboot_${SRW1500_MCUBOOT_PROFILE}.overlay"
			CACHE INTERNAL "XIP profile-specific MCUboot memory layout" FORCE
	)

    add_dependencies(${DEFAULT_IMAGE} mcuboot)

    set_property(TARGET mcuboot PROPERTY MCUBOOT_FOOTER_UPDATE_IMAGES "")

endif()

# _EP_CMAKE_ARGS is what ExternalZephyrProject_Cmake() hands to each image's cmake run.
if(SB_CONFIG_SRW1500_CMAKE_TRACE)
        foreach(image ${DEFAULT_IMAGE} mcuboot)
                if(TARGET ${image})
                        set_property(TARGET ${image} APPEND PROPERTY _EP_CMAKE_ARGS
                                --trace-expand --trace-format=human
                                --trace-redirect=${CMAKE_BINARY_DIR}/${image}/cmaketrace_${image}.txt)
                endif()
        endforeach()
endif()
