.. zephyr:code-sample:: memc
   :name: xSPI memory controller (PSRAM/Hyperram)

   xSPI memory controller integration

Overview
********

The xSPI controller supports PSRAMs (Hyperram / Profile 2). The memory space
is accessible at address 0x3c000000 and can be used like any other memory area.

Building and Running
********************

.. zephyr-app-commands::
   :zephyr-app: samples/subsys/shell/shell_module
   :board: sr100_rdk/sr100/m55
   :goals: build
   :gen-args: -DDTC_OVERLAY_FILE=boards/syna/astra_sr/sr100/sr100_rdk_m55_hyperram.overlay

The memory area can be accessed with the ``devmem`` commands, e.g.,

.. code-block:: console

   devmem 0x3c000000 32 0x12345678
   devmem 0x3c000000

Note that per default the data cache is enabled for this memory area.
