#SRSDK Drivers - bt_ipc_driver - CMakeLists.txt

if(CONFIG_BT_HCI_SYNA_IPC)
    zephyr_library_sources(pal_ipc.c)
    zephyr_library_sources(pal_mcu2btss.c)
endif()