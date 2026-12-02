.. zephyr:board:: sr100_rdk

Overview
********

The Synaptics Astra™ SR100 Series of AI MCUs is designed to deliver
high-performance, AI-Native, multimodal compute to consumer, enterprise, and
industrial Internet of Things (IoT) workloads.

* The Astra Machina Micro SR100 Evaluation Platform Kit features the following
  key components:

  * Synaptics SR110 (122-FCCSP) Audio & Vision AI processor
  * Debug IC Synaptics SR100 (84-WCCSP)
  * Storage: 128 Mbit QSPI NOR Flash
  * PMIC: Buck-Boost DC/DC for SR100 VBAT
  * Highly sensitive ambient light sensor: TCS34303
  * 3-axis accelerometer: MC3479
  * M.2 E-key 2230 receptacle: Supports SDIO, UART, and PCM for Wi-Fi/BT modules
  * 2x USB 2.0 Type-C™ ports: Peripheral mode (Hi-Speed) and system power input
  * Push buttons for system reset and wake-up
  * Slide switches for image programming, mute control, and debugging
  * Several LEDs, including two user-controllable LEDs

* Daughter card interface options:

  * 2x MIPI CSI-2® 2-lane RX interfaces (1.5 Gb/s max bandwidth): CSI0 on
    Samtec™ connector (shared with DVP), CSI1 on 15-pin FPC connector
  * 1x MIPI CSI-2® TX interface (1.5 Gb/s max bandwidth) on 15-pin FPC connector
  * SWD JTAG daughter card for debugging
  * 2x 20-pin headers with GPIOs are for additional application
  * 4-pin header for UART debugging
  * 3-pin header for PIR

* System power supply:

  * USB Type-C
  * 2-pin, 2.0 mm pitch header for 1-cell Li-ion battery
  * 3-pin header for system power source selection

More information about Astra MCU series and the evaluation board can be found
at the `Synaptics website`_.

Supported Features
==================

.. zephyr:board-supported-hw::

Hardware Peripherals
--------------------

Drivers for the following hardware peripherals are supported:

* Caches, MPU
* UART (shell, console, logging)
* GPIOs, AON-GPIOs, GPIO expander, LEDs controlled through GPIOs
* DMA (SPI master & slave, UART, memory-to-memory including rotation)
* SD interface: SD/MMC & SDIO/WiFi cards
* Bluetooth
* xSPI flash controller (NOR-flash, SPI, quad & octa modes),
  filesystem support
* SPI master, slave
* I2C master, slave, I3C
* Timer
* Watchdog
* Mbox/IPC between M55 & M4
* TRNG
* Audio: I2S, DMIC
* Video: MIPI capture, JPEG encoder, person detection
* TFlite-micro (person detection)
* USB device

Boot & Storage
--------------

The Zephyr firmware can be installed on XSPI-NOR flash or loaded via JTAG, UART
or USB.
Zephyr supports the internal memories (ITCM, SRAM).
As storage  devices, xSPI-NOR or SD cards can be used.

Connections and IOs
===================

A detailed description of the hardware connections, IOs and peripherals can be found on the
`Synaptics Astra MCU website`_ and in the `Synaptics Platform Guide`_.

Programming and Debugging
*************************

.. zephyr:board-supported-runners::

The Synaptics SR110 SoC must be flashed before running a Zephyr application. This can be
achieved by following Synaptics Astra Machina Eval platform instructions.

Setup
=====


WSL
---

Open Windows PowerShell and run:

.. code-block:: console

   wsl --install
   wsl.exe --install Ubuntu-24.04

Now switch to the WSL terminal and run:

.. code-block:: console

   cd ~
   sudo apt update && sudo apt upgrade -y
   sudo apt install python3-pip python3-venv
   python3 -m venv ~/.venvs/syna_zephyr
   source ~/.venvs/syna_zephyr/bin/activate
   pip install pycryptodome pexpect
   pip install --upgrade pip
   pip install west
   sudo apt install zip unzip usbutils openocd
   sudo apt install ninja-build
   sudo apt install binutils-arm-none-eabi
   pip install cmake


Linux
-----

On a Linux host terminal, run:

.. code-block:: console

   cd ~
   sudo apt update && sudo apt upgrade -y
   sudo apt install python3-pip python3-venv
   python3 -m venv ~/.venvs/syna_zephyr
   source ~/.venvs/syna_zephyr/bin/activate
   pip install pycryptodome pexpect
   pip install --upgrade pip
   pip install west
   sudo apt install zip unzip usbutils openocd
   sudo apt install ninja-build
   sudo apt install binutils-arm-none-eabi
   pip install cmake


Initialization
==============

Next, obtain ``syna_zephyr_sdk`` either by ``west init`` or from a ``.zip`` file.

Option 1: west init

The first step is to initialize the workspace folder (``~/syna_zephyr``) where
the example application and all Zephyr modules will be cloned. Run the following
command:

.. code-block:: console

   west init -m https://github.com/synaptics-astra-mcu/syna_zephyr_sdk.git --mr main  ~/syna_zephyr

The --mr option selects the manifest revision. Replace main with the required
branch name when building another SDK revision.

Option 2: .zip file

Copy the ``syna_zephyr_sdk-main.zip`` file into ``~/syna_zephyr`` and run:

.. code-block:: console

   cd ~/syna_zephyr
   unzip syna_zephyr_sdk-main.zip
   mv syna_zephyr_sdk-main syna_zephyr_sdk
   west init -l .


**Common setup (required for both options)**

The file ``west.yml`` defines the external modules required for building
the various applications and samples; they are fetched by running ``west
update``. ``tflite-micro`` is an optional project and needs to be explicitly
included (per default optional projects are skipped).

.. code-block:: console

   cd ~/syna_zephyr
   west config manifest.project-filter -- +tflite-micro
   west update
   west sdk install --version 1.0.0 --gnu-toolchains arm-zephyr-eabi
   pip install -r ~/syna_zephyr/zephyr/scripts/requirements.txt

The image generation tools require the python package ``pycryptodome`` and the
executable ``arm-none-eabi-objcopy`` from the ARM GNU toolchain in your PATH.

**Apply patches**

.. code-block:: console

   cd ~/syna_zephyr
   west syna-patch apply

Building
========

To build an application, use the standard Zephyr command. Here is an example for the
:zephyr:code-sample:`hello_world` application.

.. zephyr-app-commands::
   :zephyr-app: samples/hello_world
   :board: sr100_rdk/sr100/m55
   :goals: build

You can also try the shell and blinky examples:

.. code-block:: console

   cd ~/syna_zephyr/syna_zephyr_sdk
   export ZEPHYR_TOOLCHAIN_VARIANT=zephyr
   export ZEPHYR_SDK_INSTALL_DIR=<path/to/zephyr-sdk-1.0.0>
   west build -b sr100_rdk/sr100/m55 ../zephyr/samples/subsys/shell/shell_module
   west build -b sr100_rdk/sr100/m55 ../zephyr/samples/basic/blinky


For a clean rebuild:

.. code-block:: bash

   cd ~/syna_zephyr/syna_zephyr_sdk
   export ZEPHYR_TOOLCHAIN_VARIANT=zephyr
   export ZEPHYR_SDK_INSTALL_DIR=<path/to/zephyr-sdk-1.0.0>
   west build -p always -b sr100_rdk/sr100/m55 ../zephyr/samples/subsys/shell/shell_module

**PSRAM**

In case a Hyperram is assembled on the SR100-RDK board at U4 it can be enabled
by adding the devicetree overlay
``boards/syna/astra_sr/sr100/sr100_rdk_m55_hyperram.overlay``. The memory can
be accessed at address 0x3c000000. See ``samples/drivers/memc/README.rst``.

Sysbuild & MCUBoot
==================

Building the M4 firmware is implemented through sysbuild, by setting
``SB_CONFIG_APP_M4=y``. The path to the M4 firmware can be specified
with the variable ``SB_CONFIG_APP_M4_SOURCE_DIR``. If not set, the same
application as for the M55 is used:

.. code-block:: console

   west build -b sr100_rdk/sr100/m55 ../zephyr/samples/subsys/shell/shell_module --sysbuild -DSB_CONFIG_APP_M4=y

MCUBoot is supported through sysbuild as well. Simply set ``SB_CONFIG_BOOTLOADER_MCUBOOT=y``:

.. code-block:: console

   west build -b sr100_rdk/sr100/m55 ../zephyr/samples/subsys/shell/shell_module --sysbuild -DSB_CONFIG_BOOTLOADER_MCUBOOT=y

Without MCUBoot, the SRSDK-APBL bootloader will be used. Once ``-sysbuild``
and ``SB_CONFIG_BOOTLOADER_MCUBOOT`` is enabled, MCUBoot will replace the APBL.

Sysbuild supports building all three images: MCUBoot, M55 firmware and M4
firmware, controlled by the options ``SB_CONFIG_APP_M4`` and
``SB_CONFIG_BOOTLOADER_MCUBOOT``. The dual-slot layout of the SRSDK tools is
reused. If ``SB_CONFIG_MCUBOOT_MODE_SINGLE_APP`` is set, only one slot will be
used.  In case of MCUBoot, the (signed) M55 binary images are stored in the
"SDK" A and B partitions, while the M4 binary images are placed in the
"APP" A and B partitions.

To summarize, two different boot flows with slight differences in the flash
layout are supported:

#. Legacy boot flow using APBL (with or without M4 firmware). The M55 & M4
   firmware files are bundled together and stored in the "SDK" A & B
   partitions.

#. Boot flow using MCUBoot (with or without M4 firmware). The M55 & M4
   firmware files are maintained in dedicated partitions ("SDK" A & B and
   "APP" A & B).

The corresponding offsets inside the XSPI flash are configured in the file
``Input_Config/NVM_data.json`` in the SRSDK tools and must match the
partition offsets specified in the devicetree file ``sr100_rdk_partitions.dtsi``
(``slot0_partition``, ``slot1_partition`` etc.).

The MCUBoot firmware image itself is verified by the SPK (Synaptics SecureBoot
flow, using RSA-4096), while MCUBoot verifies subsequent M55 and M4 images
using mbedtls and different keys (RSA-2048).
Note that the default MCUBoot signature files (``mcuboot/root-sra-2048.pem``)
are used for image verification. These keys are intended for debugging only.
Assign ``CONFIG_MCUBOOT_SIGNATURE_KEY_FILE`` to your key file.

With MCUBoot, the load address of the M55 image is set to VM0 starting at
0x33EA0000 (``sram0`` in the M55 Zephyr devicetree). The whole application
image loaded by MCUBoot needs to fit in the specified memory area; therefore
VM0 is chosen instead of ITCM. If the load address is changed (to ITCM),
the option ``CONFIG_BOOT_IMAGE_EXECUTABLE_RAM_START`` and the parameter
``--load-addr`` for MCUBoot (in ``boards/syna/astra_sr/sr100/sysbuild.cmake``)
need to be adapted.

Flashing
========

For installation on the target, the Astra image generator scripts need to be
invoked to create a combined image (SPK, APBL/bootloader & M55-firmware).

The default path to the image generator is ``~/syna_zephyr/srsdk_tools`` but can
be modified with the parameter ``-DSRSDK_IMGGEN=path`` when calling ``west build``.
The resulting image file is stored in ``build/zephyr/zephyr_flash.bin``.

Connect the SR110 board's J14 port using a USB-C connector to your host machine for flashing (top-view-of-astra-machina-micro-sr110_).
Make sure you can see the CMSIS-DAP endpoint using ``lsusb``:

Debugging on WSL
----------------

To use ``west debugserver``, the CMSIS-DAP device must be attached to WSL.

Use ``usbipd`` from Windows PowerShell with admin permission to list and attach the device:

.. code-block:: bash
   winget install --id=dorssel.usbipd-win -e # Install usbipd if not already installed
   usbipd list
   usbipd bind --busid <bus_id> --force # Bind the device to WSL
   usbipd attach --wsl --busid <bus_id> # Attach the device to WSL

.. code-block:: console

   $ lsusb | grep CMSIS-DAP
   Bus 001 Device 058: ID cafe:4006 Synaptics, Inc SR100 CMSIS-DAP

Next, run the ``west debugserver`` command.

.. zephyr-app-commands::
   :zephyr-app: samples/hello_world
   :board: sr100_rdk/sr100/m55
   :goals: debugserver

.. code-block:: console

   cd ~/syna_zephyr/syna_zephyr_sdk
   west debugserver

Flashing image using WSL/Linux
------------------------------

To flash the image, need to terminate the debug server if it's running, and then run the following command:

.. code-block:: console

   cd ~/syna_zephyr/srsdk_tools
   python openocd_flash.py --openocd <path/openocd> --flash-offset 0x0 --file-offset 0x0 --cfg_path ~/syna_zephyr/srsdk_tools/Input_Config/sr100_m55.cfg --image <path_to_sdk>/build/zephyr/zephyr_flash.bin

Flashing image using Windows
----------------------------

To flash the image, need to terminate the debug server if it's running, unbind the CMSIS-DAP device from WSL using below command in Windows PowerShell with admin permission:

.. code-block:: bash
   usbipd list
   usbipd unbind --busid <bus_id> --force # Unbind the device from WSL

Then run the following command in Windows PowerShell / Command Prompt:

.. code-block:: console

   cd ~/syna_zephyr/srsdk_tools
   python openocd_flash.py --openocd <path/openocd.exe> --flash-offset 0x0 --file-offset 0x0 --cfg_path <path\srsdk_tools\Input_Config\sr100_m55.cfg> --image <path_to_sdk>\build\zephyr\zephyr_flash.bin>



Verify shell module application is running
------------------------------------------

After flashing the image, disconnect USB-C from the SR110 board's J14 port. Then connect power to the SR110 board through the J13 UART port by connecting it to the host machine.

For logs and shell interaction, connect GPIO 23 and GPIO 24 from J25 to the RX and TX pins of a USB-to-UART converter, respectively. Then connect the USB-to-UART converter to your host machine. refer to the `Synaptics Astra MCU website`_ and the `Synaptics Platform Guide`_ for more details on the pin connections.

On the host, open a serial terminal (for example, Tera Term) on the corresponding COM port at 230400 baud. You should see the shell prompt:

.. code-block:: console

   uart:~$


Sample Applications
*******************

Audio: I2S, DMIC
================

See ``syna_zephyr_sdk/samples/drivers/dmic_shell/README.rst`` and
``syna_zephyr_sdk/samples/drivers/i2s_shell/README.rst``.

UART, xSPI-NOR flash, I2C, GPIO, HW Info
========================================

See ``syna_zephyr_sdk/samples/shell/README.rst`` and
``syna_zephyr_sdk/samples/drivers/flash/README.rst``.

SDIO
====

See ``syna_zephyr_sdk/samples/sdio/README.rst``.

DMA
===

The DMA sample supports SPI master & slave, UART peripheral and memory-to-memory
transfers, including rotation.
See ``syna_zephyr_sdk/samples/drivers/dma/README.rst`` and
``syna_zephyr_sdk/samples/dma``.

Bluetooth
=========

See ``syna_zephyr_sdk/samples/bluetooth/README.rst``.

Mbox/IPC
========

See ``syna_zephyr_sdk/samples/drivers/mbox/README.rst`` and
``syna_zephyr_sdk/samples/ipc_data_pipeline/README.rst``.

Timer
=====

See ``syna_zephyr_sdk/samples/drivers/timer/README.rst``.

USB Device
==========

See ``syna_zephyr_sdk/samples/subsys/usb_composite_hid_dual_cdc/README.rst``.
Standard Zephyr samples like ``zephyr/samples/subsys/usb/cdc_acm`` can be
built.

Host API system
===============

See ``syna_zephyr_sdk/samples/subsys/host_api_system/README.rst``.

Video / Camera / NPU
====================

See ``syna_zephyr_sdk/samples/person_detection_mipi/README.rst``,
``syna_zephyr_sdk/samples/modules/tflite-micro/person_detection/README.rst``,
``syna_zephyr_sdk/samples/drivers/video/enc/README.rst``,
``syna_zephyr_sdk/samples/drivers/video/mipi_capture/README.rst`` and
``syna_zephyr_sdk/samples/drivers/video/mipi_capture_to_enc/README.rst``.

CMSIS-DSP
=========

See ``syna_zephyr_sdk/samples/modules/cmsis_dsp/README.rst``.

MCUBoot, combined image with M4
===============================

See section above and ``syna_zephyr_sdk/samples/m4/README.rst``.


References
**********

.. target-notes::

.. _Synaptics website: https://www.synaptics.com/assets/product-brief/sr-series
.. _Synaptics Astra MCU website: https://synaptics-astra-mcu.github.io/doc/v/latest/platform/Astra_Machina_Micro_SR100_Series_Evaluation_Platform_Kit_RevC_UG_511-001445-02_RevA.html
.. _Synaptics Platform Guide: https://synaptics-astra-mcu.github.io/doc/v/latest/srsdk/docs/SR110/SR110_platform_Guide.html
.. _top-view-of-astra-machina-micro-sr110: https://synaptics-astra-mcu.github.io/doc/v/latest/platform/Astra_Machina_Micro_SR100_Series_Evaluation_Platform_Kit_RevC_UG_511-001445-02_RevA.html#top-view-of-astra-machina-micro-sr110
