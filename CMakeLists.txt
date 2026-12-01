#-------------------------------------------------------------------------------
# Synaptics Zephyr Example Application
#
# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

zephyr_include_directories(include)

add_subdirectory_ifdef(CONFIG_SOC_SRW1500 modules/hal_synaptics/con_boot)
add_subdirectory(drivers)
add_subdirectory_ifdef(CONFIG_SYNA_BTSS_IPC_TRANSPORT modules/hal_synaptics/bt/bt_ipc)
add_subdirectory(subsys)
add_subdirectory(utilities)
add_subdirectory(modules/hal_synaptics/video/sr100)

list(APPEND BOARD_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/)
