#Copyright 2022 - 2026 Synaptics Incorporated
#SPDX-License-Identifier: Apache-2.0

set(BUILD_SRW1500_ZEPHYR ON CACHE BOOL "" FORCE)

if(DEFINED ZEPHYR_HOSTAP_MODULE_DIR AND NOT "${ZEPHYR_HOSTAP_MODULE_DIR}" STREQUAL "")
	set(HOSTAP_BASE ${ZEPHYR_HOSTAP_MODULE_DIR})
else()
	set(HOSTAP_BASE ${ZEPHYR_BASE}/modules/hostap)
endif()

set(HOSTAP_SRC_BASE ${HOSTAP_BASE}/src)

zephyr_library_include_directories(
	${CMAKE_CURRENT_SOURCE_DIR}
	${HOSTAP_BASE}
	${HOSTAP_SRC_BASE}
	${HOSTAP_SRC_BASE}/common
	${HOSTAP_SRC_BASE}/crypto
	${HOSTAP_SRC_BASE}/drivers
	${HOSTAP_SRC_BASE}/rsn_supp
	${HOSTAP_SRC_BASE}/utils
)

if(CONFIG_WIFI_BUILD_DEVEL)
    set(MHD_SRC ${CMAKE_CURRENT_SOURCE_DIR}/mhd)
    if(IS_DIRECTORY "${MHD_SRC}")
	file(GLOB MHD_DIR_CONTENTS "${MHD_SRC}/*")
	if(MHD_DIR_CONTENTS)
	    add_subdirectory("${MHD_SRC}")
	    zephyr_library_link_libraries(mhd_lib)
	else()
	    message(FATAL_ERROR  "RUN: git -C zephyr_srsdk/drivers/wifi/synaptics/supp_drv submodule update --init mhd")
	endif()
    else()
	message(FATAL_ERROR [=[ RUN: git clone -b main git@github.com:syna-wireless/MHD.git zephyr_srsdk/drivers/wifi/synaptics/supp_drv/mhd/]=])
    endif()
else()
    set(MHD_BASE ${ZEPHYR_BASE}/../zephyr_srsdk/modules/hal_synaptics/wifi)
    zephyr_library_include_directories(
	${MHD_BASE}/include
    )
    zephyr_library_link_libraries(${MHD_BASE}/lib/libmhd_lib.a)
    zephyr_library_link_libraries(con_boot)

endif()

if(CONFIG_SOC_SRW1500 AND CONFIG_WIFI_ENABLED)
    # The SoC image generator consumes this fixed HAL directory. Preserve its
    # original assets across pristine builds and development/release switches.
    set(_wlan_hal "${ZEPHYR_BASE}/../zephyr_srsdk/modules/hal_synaptics/wifi/lib/syn765x")
    set(_wlan_source "${CMAKE_CURRENT_SOURCE_DIR}/mhd/lib/srw1500")
    set(_wlan_backup "${_wlan_hal}/.supp_drv_backup")
    set(_wlan_files nvram.txt master.clm_blob)
    if(CONFIG_WLAN_SECURE_BOOT)
        list(APPEND _wlan_files rtecdc.pkg)
    else()
        list(APPEND _wlan_files rtecdc.bin)
    endif()

    if(CONFIG_WIFI_BUILD_DEVEL AND NOT EXISTS "${_wlan_source}/.git")
        find_package(Git REQUIRED)
        message(STATUS "Initializing MHD WLAN resource submodule")
        execute_process(
            COMMAND ${GIT_EXECUTABLE} submodule update --init -- lib/srw1500
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/mhd"
            RESULT_VARIABLE _wlan_init_result
            OUTPUT_VARIABLE _wlan_init_output
            ERROR_VARIABLE _wlan_init_error
        )
        if(NOT _wlan_init_result EQUAL 0)
            message(FATAL_ERROR "Failed to initialize MHD lib/srw1500: ${_wlan_init_error}")
        endif()
    endif()

    # Include previously staged files for restoration when changing modes.
    set(_wlan_managed_files rtecdc.bin rtecdc.pkg nvram.txt master.clm_blob)

    # Validate the entire set before replacing any files. A hash records the last
    # staged version, so subsequent configuration preserves manual HAL edits.
    foreach(_wlan_file IN LISTS _wlan_managed_files)
        if(CONFIG_WIFI_BUILD_DEVEL AND _wlan_file IN_LIST _wlan_files AND NOT EXISTS "${_wlan_source}/${_wlan_file}")
            message(FATAL_ERROR "Missing MHD WLAN asset ${_wlan_source}/${_wlan_file}; initialize the MHD lib/srw1500 submodule")
        endif()
        if(EXISTS "${_wlan_backup}/${_wlan_file}.sha256")
            file(READ "${_wlan_backup}/${_wlan_file}.sha256" _wlan_staged_hash)
            file(SHA256 "${_wlan_hal}/${_wlan_file}" _wlan_current_hash)
            if(NOT _wlan_current_hash STREQUAL _wlan_staged_hash)
                message(FATAL_ERROR "HAL WLAN asset ${_wlan_file} changed after staging; preserve the local edit before reconfiguring")
            endif()
        elseif(CONFIG_WIFI_BUILD_DEVEL AND _wlan_file IN_LIST _wlan_files AND NOT EXISTS "${_wlan_hal}/${_wlan_file}")
            message(FATAL_ERROR "Missing original HAL WLAN asset ${_wlan_hal}/${_wlan_file}")
        endif()
    endforeach()

    foreach(_wlan_file IN LISTS _wlan_managed_files)
        if(CONFIG_WIFI_BUILD_DEVEL AND _wlan_file IN_LIST _wlan_files)
            file(MAKE_DIRECTORY "${_wlan_backup}")
            if(NOT EXISTS "${_wlan_backup}/${_wlan_file}.sha256")
                file(COPY_FILE "${_wlan_hal}/${_wlan_file}"
                    "${_wlan_backup}/${_wlan_file}" ONLY_IF_DIFFERENT)
            endif()
            configure_file("${_wlan_source}/${_wlan_file}"
                "${_wlan_hal}/${_wlan_file}" COPYONLY)
            file(SHA256 "${_wlan_hal}/${_wlan_file}" _wlan_staged_hash)
            file(WRITE "${_wlan_backup}/${_wlan_file}.sha256" "${_wlan_staged_hash}")
        elseif(EXISTS "${_wlan_backup}/${_wlan_file}.sha256")
            file(COPY_FILE "${_wlan_backup}/${_wlan_file}"
                "${_wlan_hal}/${_wlan_file}" ONLY_IF_DIFFERENT)
            file(REMOVE "${_wlan_backup}/${_wlan_file}.sha256")
        endif()
    endforeach()
endif()

zephyr_library_link_libraries(hostap)

# Match the shared hostap structures used by the vendor driver.
zephyr_library_compile_definitions_ifdef(CONFIG_WIFI_NM_HOSTAPD_AP HOSTAPD CONFIG_ACS)
zephyr_library_compile_definitions_ifdef(CONFIG_WIFI_NM_WPA_SUPPLICANT_WPS CONFIG_WPS)
zephyr_library_compile_definitions_ifdef(CONFIG_WIFI_NM_WPA_SUPPLICANT_MBO CONFIG_MBO)

zephyr_library_sources(
	syna_wifi.c
	syna_wifi_events.c
	supplicant_mhd_event.c
	supplicant_mhd_adaptor.c
	supplicant_mhd_transport_zephyr.c
	syna_wifi_zephyr.c
)
