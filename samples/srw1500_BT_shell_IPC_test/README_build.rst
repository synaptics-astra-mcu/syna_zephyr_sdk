.. zephyr:code-sample:: srw1500_bt_shell_ipc
   :name: SRW1500 Bluetooth IPC Shell

   Bluetooth shell sample using the SRW1500 BTSS IPC transport.

Building and Running
********************

Run from the west workspace root. Use this command for the non-secure OTP V2
P214 board with FTDI/GPADC UART:

.. code-block:: console

   west build --pristine -b srw1500_rdk zephyr_srsdk/samples/srw1500_BT_shell_IPC_test --sysbuild -- \
     -DEXTRA_CONF_FILE="$PWD/zephyr_srsdk/boards/syna/astra_sr/srw1500/srw1500_rdk_xip.conf;$PWD/zephyr_srsdk/samples/srw1500_BT_shell_IPC_test/dev_build.conf" \
     -DEXTRA_DTC_OVERLAY_FILE="$PWD/zephyr_srsdk/boards/syna/astra_sr/srw1500/srw1500_rdk_xip.overlay;$PWD/zephyr_srsdk/boards/syna/astra_sr/srw1500/uart0_ftdi_gpadc.overlay"

Use this command for a board matching the sample's default configuration:

.. code-block:: console

   west build --pristine -b srw1500_rdk zephyr_srsdk/samples/srw1500_BT_shell_IPC_test --sysbuild -- \
     -DEXTRA_CONF_FILE="$PWD/zephyr_srsdk/boards/syna/astra_sr/srw1500/srw1500_rdk_xip.conf" \
     -DEXTRA_DTC_OVERLAY_FILE="$PWD/zephyr_srsdk/boards/syna/astra_sr/srw1500/srw1500_rdk_xip.overlay"

Flash ``build/srw1500_BT_shell_IPC_test/zephyr/srw1500_zephyr_full_flash.bin``

Shell Commands
**************

After boot, open the UART console and run:

.. code-block:: console

   tests littlefs_test
   bt init

.. Command output omitted.
