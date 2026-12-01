# Copyright (c) 2026 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

zephyr_library()

zephyr_library_link_libraries(con_boot)

zephyr_library_sources(
  bt_ipc_driver/pal_ipc.c
  bt_ipc_driver/pal_mcu2btss.c
)

zephyr_library_sources_ifdef(
  CONFIG_IPC_SERVICE_BACKEND_SYNA_BTSS
  ipc_syna_btss.c
)

zephyr_library_include_directories(bt_ipc_driver)
