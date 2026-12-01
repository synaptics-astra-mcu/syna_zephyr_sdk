.. zephyr:code-sample:: system-manager
   :name: sl261x system manager

   The system manager loads and boots the firmware images for the A-cores. It
   listens to IPC messages from Linux and manages power management, e.g.,
   suspend-to-memory.

Overview
********

The system manager can only be built for the SL261x-M52.


Building and Running
********************

Build the Zephyr firmware:

.. zephyr-app-commands::
   :zephyr-app: samples/system_manager
   :board: sl2619_rdk/sl2619/m52
   :goals: build

The firmware can be loaded through USB (``build/image/usb_boot/m52bl.bin``), installed on the SPI
(``build/image/spi/spi_boot.bin``) or eMMC (``build/image/eMMCimg/preboot.subimg``).

For debugging, the configuration options ``CONFIG_SHELL*`` in the file
``samples/system_manager/prj.conf`` can be activated. There is a command to select to boot source
and load images: ``syna boot <boot-src>`` (1: XSPI or SD card, 2: eMMC)

Sample Output
*************

Except for the Zephyr header, there is no additional output on UART, except for the A-core
messages:

.. code-block:: console

   *** Booting Zephyr OS build v4.4.1 ***
   NOTICE:  BL31: v2.7(release):v2.7.0-1-g57ad82b788e-dirty
   NOTICE:  BL31: Built : 15:02:46, Jun  1 2022
   ...

The following logs show Linux going into suspend-to-ram and waking up due to a UART event:

.. code-block:: console

   root@sl2619:~# echo mem >/sys/power/state
   [   31.394463] PM: suspend entry (deep)
   [   31.406980] Filesystems sync: 0.008 seconds
   [   31.411682] Freezing user space processes
   [   31.417985] Freezing user space processes completed (elapsed 0.002 seconds)
   [   31.425047] OOM killer disabled.
   [   31.428282] Freezing remaining freezable tasks
   [   31.433954] Freezing remaining freezable tasks completed (elapsed 0.001 seconds)
   [   31.441378] printk: Suspending console(s) (use no_console_suspend to debug)
   [00:00:39.500,000] <inf> sm_pm: [IPC_MNG] Action: System Suspend Poweroff Requested
   [00:00:41.143,000] <inf> sm_pm: Resume Time 4ms
   [00:00:41.294,000] <inf> sm_pm: [IPC_MNG] Action: System Warmup Requested
   [   31.452452] stmmaceth f7a06000.ethernet eth0: Link is Down
   [   31.453646] berlin_i2s_dai_suspend i2s_rx 5
   [   31.453658] berlin_i2s_dai_suspend i2s_tx 4
   ...
