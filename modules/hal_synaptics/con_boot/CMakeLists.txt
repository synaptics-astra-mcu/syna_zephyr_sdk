#
# SPDX-License-Identifier: BSD-2-Clause
#
# Copyright (c) 2026 Synaptics Incorporated
#

cmake_minimum_required(VERSION 3.15.6)

if(NOT DEFINED CON_BOOT_PLATFORM)
	if(DEFINED ZEPHYR_BASE)
		set(CON_BOOT_PLATFORM zephyr CACHE STRING "con_boot platform adapter (zephyr or freertos)")

	else()
		set(CON_BOOT_PLATFORM freertos CACHE STRING "con_boot platform adapter (zephyr or freertos)")

	endif()

	set_property(CACHE CON_BOOT_PLATFORM PROPERTY STRINGS zephyr freertos)

endif()

if(NOT CON_BOOT_PLATFORM)
	message(FATAL_ERROR "CON_BOOT_PLATFORM must be set to zephyr or freertos")
endif()

if(CON_BOOT_PLATFORM STREQUAL "zephyr")
	set(CON_BOOT_PLATFORM_DEFINE CON_BOOT_PLATFORM_ZEPHYR)

elseif(CON_BOOT_PLATFORM STREQUAL "freertos")
	set(CON_BOOT_PLATFORM_DEFINE CON_BOOT_PLATFORM_FREERTOS)

else()
	message(FATAL_ERROR "Unsupported CON_BOOT_PLATFORM: ${CON_BOOT_PLATFORM}")
endif()

if(NOT DEFINED CON_BOOT_TRACE_LOG)

	if(DEFINED CONFIG_CON_BOOT_TRACE_LOG)
		set(CON_BOOT_TRACE_LOG ${CONFIG_CON_BOOT_TRACE_LOG})

	elseif(CONFIG_BUILD_TYPE_DEBUG OR CONFIG_BT_IPC_DEBUG OR CONFIG_WIFI_LOG_LEVEL_DBG)
		set(CON_BOOT_TRACE_LOG ON)

	else()
		set(CON_BOOT_TRACE_LOG OFF)

	endif()
endif()

# Secure debug uses trace output to present its challenge and response prompts.
if(CONFIG_CON_BOOT_SECURE_DEBUG_WLAN OR CONFIG_CON_BOOT_SECURE_DEBUG_BT)
	set(CON_BOOT_TRACE_LOG ON)
endif()

set(CON_BOOT_PLATFORM_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/platform/${CON_BOOT_PLATFORM})
set(CON_BOOT_PLATFORM_SOURCE ${CON_BOOT_PLATFORM_DIR}/con_boot_platform.c)

if(NOT DEFINED CON_BOOT_PLATFORM_INCLUDE_DIRS)

	if(CON_BOOT_PLATFORM STREQUAL "zephyr" AND DEFINED ZEPHYR_BASE)
		set(CON_BOOT_PLATFORM_INCLUDE_DIRS "" CACHE STRING "Platform SDK include directories required by con_boot")

	else()
		set(CON_BOOT_PLATFORM_INCLUDE_DIRS
			${CMAKE_SOURCE_DIR}/soc/SRW1500/cm52/include
			${CMAKE_SOURCE_DIR}/soc
			${CMAKE_SOURCE_DIR}/soc/SRW1500/cm52
			${CMAKE_SOURCE_DIR}/soc/SRW1500/cm52/config
			${CMAKE_SOURCE_DIR}/soc/SRW1500/cm52/device
			${CMAKE_SOURCE_DIR}/soc/SRW1500/cm52/include/registers
			${CMAKE_SOURCE_DIR}/drivers/romlib_lld/include
			${CMAKE_SOURCE_DIR}/drivers/romlib_lld/include/xspi
			${CMAKE_SOURCE_DIR}/third_party/cmsis/repo/CMSIS/Core/Include
			CACHE STRING "Platform SDK include directories required by con_boot")

	endif()
endif()

add_library(con_boot_platform OBJECT ${CON_BOOT_PLATFORM_SOURCE})
target_include_directories(con_boot_platform PRIVATE
	${CON_BOOT_PLATFORM_INCLUDE_DIRS}
	${CON_BOOT_PLATFORM_DIR}
)
if(CON_BOOT_PLATFORM STREQUAL "freertos" AND DEFINED TARGET)
	if(TARGET ${TARGET})
		target_include_directories(con_boot_platform PRIVATE $<TARGET_PROPERTY:${TARGET},INCLUDE_DIRECTORIES>)
	endif()
endif()

add_library(con_boot_bus OBJECT src/common/con_boot_bus.c)
add_library(con_boot_transfer OBJECT src/common/con_boot_transfer.c)
add_library(con_boot_windows OBJECT src/chip/srw1500/con_boot_windows.c)
add_library(con_boot_console OBJECT src/chip/srw1500/subsystem/con_boot_console.c)
add_library(con_boot_secure_debug OBJECT src/chip/srw1500/con_boot_secure_debug.c)

set(CON_BOOT_TARGETS con_boot_platform con_boot_bus con_boot_transfer con_boot_windows
	con_boot_console con_boot_secure_debug)
set(CON_BOOT_OBJECTS
	$<TARGET_OBJECTS:con_boot_platform>
	$<TARGET_OBJECTS:con_boot_bus>
	$<TARGET_OBJECTS:con_boot_transfer>
	$<TARGET_OBJECTS:con_boot_windows>
	$<TARGET_OBJECTS:con_boot_console>
	$<TARGET_OBJECTS:con_boot_secure_debug>)

if(CON_BOOT_PLATFORM STREQUAL "freertos" AND
	(CONFIG_CON_BOOT_SECURE_DEBUG_WLAN OR CONFIG_CON_BOOT_SECURE_DEBUG_BT))
	target_include_directories(con_boot_secure_debug PRIVATE
		${CMAKE_SOURCE_DIR}/drivers/uart
		${CMAKE_SOURCE_DIR}/utilities/common/dev
	)
endif()

# Select subsystem code from the owning platform's existing build options.
if((CON_BOOT_PLATFORM STREQUAL "zephyr" AND CONFIG_WIFI_SRW1500) OR
	(CON_BOOT_PLATFORM STREQUAL "freertos" AND CONFIG_WIFI_ENABLED))

	add_library(con_boot_wlan OBJECT src/chip/srw1500/subsystem/wlan/con_boot_wlan.c)
	if(CON_BOOT_PLATFORM STREQUAL "freertos")
		target_include_directories(con_boot_wlan PRIVATE
			${CMAKE_SOURCE_DIR}/drivers/uart
			${CMAKE_SOURCE_DIR}/utilities/common/dev
		)
	endif()

	if(DEFINED CONFIG_WLAN_SECURE_BOOT)
		target_compile_definitions(con_boot_wlan PRIVATE
			CONFIG_WLAN_SECURE_BOOT=$<BOOL:${CONFIG_WLAN_SECURE_BOOT}>)
	endif()

	list(APPEND CON_BOOT_TARGETS con_boot_wlan)
	list(APPEND CON_BOOT_OBJECTS $<TARGET_OBJECTS:con_boot_wlan>)

endif()

if((CON_BOOT_PLATFORM STREQUAL "zephyr" AND CONFIG_IPC_SERVICE_BACKEND_SYNA_BTSS) OR
	(CON_BOOT_PLATFORM STREQUAL "freertos" AND (CONFIG_BLUETOOTH_ENABLED OR CONFIG_BT_IPC_INCLUDE)))

	add_library(con_boot_bt OBJECT src/chip/srw1500/subsystem/bluetooth/con_boot_bt.c)

	if(DEFINED CONFIG_BT_SECURE_BOOT)
		target_compile_definitions(con_boot_bt PRIVATE
			CONFIG_BT_SECURE_BOOT=$<BOOL:${CONFIG_BT_SECURE_BOOT}>)
	endif()

	list(APPEND CON_BOOT_TARGETS con_boot_bt)
	list(APPEND CON_BOOT_OBJECTS $<TARGET_OBJECTS:con_boot_bt>)

endif()

foreach(con_boot_target IN ITEMS ${CON_BOOT_TARGETS})
	target_compile_definitions(${con_boot_target} PRIVATE ${CON_BOOT_PLATFORM_DEFINE}=1)
	target_include_directories(${con_boot_target}
		PRIVATE
			${CMAKE_CURRENT_SOURCE_DIR}/include
			${CMAKE_CURRENT_SOURCE_DIR}/src
			src/common
			src/chip/srw1500
			${CMAKE_CURRENT_SOURCE_DIR}/src/platform
			${CMAKE_CURRENT_SOURCE_DIR}/src/chip/srw1500/subsystem
			${CON_BOOT_PLATFORM_INCLUDE_DIRS}
	)

	target_compile_definitions(${con_boot_target} PRIVATE
		CON_BOOT_TRACE_LOG=$<BOOL:${CON_BOOT_TRACE_LOG}>)

	if(TARGET zephyr_interface)
		target_link_libraries(${con_boot_target} PRIVATE zephyr_interface)
	endif()

endforeach()

add_library(con_boot STATIC ${CON_BOOT_OBJECTS})

if(CON_BOOT_PLATFORM STREQUAL "zephyr")
	set_source_files_properties(${CON_BOOT_PLATFORM_SOURCE} PROPERTIES OBJECT_DEPENDS
		${ZEPHYR_BINARY_DIR}/include/generated/zephyr/heap_constants.h)
endif()

target_include_directories(con_boot PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
