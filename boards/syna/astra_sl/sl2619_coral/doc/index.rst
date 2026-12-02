.. zephyr:board:: sl2619_coral

Overview
********

Information about Astra SL series and the Coralboard™  can be found
at the `Synaptics website`_ and `Synaptics Coralboard SL`_ .

The Synaptics Coralboard™ SL is powered by the Synaptics Astra™ SL2619 Edge AI SoC that integrates
the 1 TOPS Synaptics Torq™ inference engine featuring the industry's first implementation of Coral
NPU. The board offers a rich set of hardware interfaces, including camera and display support using
CSI/DSI and USB, microphone inputs, and Wi-Fi®/Bluetooth® connectivity through an M.2 expansion
slot.

Features & interfaces:

* Synaptics Astra® SL2619 SoC with Coral NPU
* 2GB DDR4
* MicroSD card slot
* NOR flash memory
* USB-C for power (5V only, no power negotiations) and data (device mode)
* USB-A host
* Battery – no charging functionality
* CSI (Camera Serial Interface) MIPI 2-lane connector – 22-pin, 0.5mm pitch
* DSI (Digital Serial Interface) MIPI 4-lane display interface
* I2S2 audio IO – stereo digital audio I/O using the standard I²S (Inter-IC Sound) protocol
* I2S3 audio IO
* I3C connector
* Qwiic Connect System for I2C
* mikroBUS connector
* GPIO header (2 x 10 male pin header, 2.54mm pitch)
* M.2 E-key or E+A key (SDIO 3.0, UART/PCM, and GPIOs)
* Debug interface – UART for kernel msg., etc. (see GPIO header below)
* Three LEDs – power and 2 user (1 default heartbeat)
* JTAG interface, THT holes for use with POGO-pin probe clip
* Two buttons (reset and user), 90-degree angled
* No power button
* Reset button is USB boot during reset

.. image:: img/sl261x_coralboard.png
   :align: center
   :alt: Synaptics Coralboard SL


Supported Features
==================

.. zephyr:board-supported-hw::

Hardware Peripherals
--------------------

Drivers for the following hardware peripherals are supported:

* Caches, MPU
* UART (shell, console, logging)
* GPIOs
* SD interface: eMMC, SD/MMC & SDIO/WiFi cards
* Ethernet, MDIO
* DDR, NPU memories
* ICTL interrupt controller (interrupts from A55)
* xSPI flash controller (NOR-flash, SPI, quad & octa modes),
  filesystem support
* SPI master, slave
* I2C master, slave, I3C
* Timer
* Watchdog
* Mbox/IPC between M52 & A55
* TRNG
* CAN
* USB (device)

Boot & Storage
--------------

The Zephyr firmware can be built for and installed on XSPI, SD card or
loaded via USB.
Zephyr supports the internal and DDR & NPU memories. As storage devices,
xSPI-NOR and SD/MMC can be used.

Connections and IOs
===================

A detailed description of the hardware connections, IOs and peripherals can be found here:
`Synaptics Coralboard Datasheet`_.


Programming and Debugging
*************************

.. zephyr:board-supported-runners::

The Synaptics SL261X SoC needs to be installed prior to running a Zephyr application.
This can be achieved by following the Synaptics Coralboard™ SL platform instructions.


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
   pip install --upgrade pip
   pip install west
   sudo apt install unzip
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
   pip install --upgrade pip
   pip install west
   sudo apt install unzip
   sudo apt install ninja-build
   sudo apt install binutils-arm-none-eabi
   pip install cmake


Initialization
==============

Next, obtain ``zephyr_srsdk`` either by ``west init`` or from a ``.zip`` file.

**Option 1: west init**

Initialize the workspace folder (``syna_zephyr``). Make sure your ssh keys for accessing the
Synaptics repositories are added to github and authenticated. Run the following command:

.. code-block:: console

   west init -m https://github.com/syna-eepd/zephyr_srsdk --mr main syna_zephyr

The --mr option selects the manifest revision. Replace main with the required
branch name when building another SDK revision.

**Option 2: .zip file**

.. code-block:: console

   cd ~/syna_zephyr
   unzip zephyr_srsdk-main.zip
   mv zephyr_srsdk-main syna_zephyr_srsdk
   west init -l .

**Common setup (required for both options)**

.. code-block:: console

   cd ~/syna_zephyr
   west update
   west sdk install --version 1.0.0 --toolchains arm-zephyr-eabi aarch64-zephyr-elf
   pip install -r ~/syna_zephyr/zephyr/scripts/requirements.txt

**Additional requirement (GICv2 support)**

.. note::

   This patch is required for proper GICv2 interrupt controller support.

Upstream PR:
``https://github.com/zephyrproject-rtos/zephyr/pull/105253``

.. code-block:: console

   cd ~/syna_zephyr/zephyr
   git config user.name "<USER>"
   git config user.email "<EMAIL ID>"
   git fetch origin pull/105253/head:pr-105253
   git cherry-pick 58ed79495d1

**Apply patches**

.. code-block:: console

   cd ~/syna_zephyr
   west syna-patch apply


Building
========

Before building, set the toolchain environment for each target.

**A55 DDRLESS image**

.. code-block:: console

   cd syna_zephyr

   export ZEPHYR_TOOLCHAIN_VARIANT=zephyr
   export ZEPHYR_SDK_INSTALL_DIR=<path/to/zephyr-sdk-1.0.0>

   west build -b sl2619_coral/sl2619/a55/ddrless \
       zephyr/samples/subsys/shell/shell_module \
       -p auto -d build/a55_image


**M52 bootloader image (with A55 image bundled)**

.. code-block:: console

   export ZEPHYR_TOOLCHAIN_VARIANT=gnuarmemb
   export GNUARMEMB_TOOLCHAIN_PATH=<path/to/arm-gnu-toolchain>

   west build -b sl2619_coral/sl2619/m52 \
       syna_zephyr_srsdk/samples/boot_a55 \
       -p auto \
       -DSL261X_A55_OUT="../../build/a55_image" \
       -d build/<final_build_dir>


Serial Console Setup
--------------------

Connect a USB-TTL adaptor to the 20-pin GPIO header (RX, TX, GND) and open a serial terminal:

.. code-block:: console

   minicom -D <tty_device> -b 115200

Example:

``/dev/ttyUSB0``


Installation
============

The Synaptics Coralboard™ SL is enabled by the Astra SDK (Yocto-project Linux) that is bootable from a micro SD card.

Synaptics continuously updates the Astra SDK. New releases are available on the Astra SDK releases page.

Official Astra SDK support for the Coralboard Google I/O edition was introduced in v2.6.1.

Updating the Linux image requires flashing a micro SD Card.

Installation on SD Card
-----------------------

Steps:

* Visit the Astra SDK releases page: `Synaptics Astra SDK Releases`_
  Select the latest version from the Release list on the left side.

  Under **sl2619** locate the SD Card Image for ``sl2619_coralboard_oobe_scarthgap``.

  Click to download.

* Download Balena Etcher

* Follow the steps at Writing Bootable Images to the SD Card in the Astra SDK docs.

* With the power disconnected, insert the SD card into the micro SD card slot, then power up the board.

Flash the Zephyr Image via U-Boot
---------------------------------

Generated file:
Copy the generated ``spi_boot.bin`` file from the build output to the USB drive.

.. code-block:: none

   build/<final_build_dir>/image/spi/spi_boot.bin


**Load image**

.. code-block:: console

   => usb reset
   => fatload usb 0 0x10000000 spi_boot.bin


**Installation on SPI-NOR Flash**

.. code-block:: console

   => sf probe
   => sf erase 0 0x400000
   => sf write 0x10000000 0x0 0x400000


Boot Flow Summary
-----------------

1. Flash SD card (Linux)
2. Boot A55 Linux
3. Flash Zephyr to XSPI
4. Reset board
5. Zephyr runs



Sample Applications
*******************

CAN
===

See ``syna_zephyr_sdk/samples/drivers/can/README.rst``.

UART, xSPI-NOR flash, I2C, SPI, GPIO, HW Info, PWM
==================================================

See ``syna_zephyr_sdk/samples/shell/README.rst``.

Ethernet
========

See ``syna_zephyr_sdk/samples/drivers/ethernet/README.rst``.
Standard Zephyr samples like ``zephyr/samples/net/dhcpv4_client`` and
``zephyr/samples/net/zperf`` can be built.

eMMC & SD card
==============

See ``syna_zephyr_sdk/samples/sdhc/README.rst``.

DMA
===

The DMA sample supports UART peripheral and memory-to-memory transfers,
including rotation.
See ``syna_zephyr_sdk/samples/drivers/dma/README.rst`` and
``syna_zephyr_sdk/samples/dma``.

Mbox/IPC
========

See ``syna_zephyr_sdk/samples/drivers/mbox/README.rst``.

USB Device
==========

Standard Zephyr samples like ``zephyr/samples/subsys/usb/cdc_acm`` can be
built.

System Manager & Power Management
=================================

See ``syna_zephyr_sdk/samples/system_manager/README.rst``.

References
**********

.. target-notes::

.. _Synaptics website: https://www.synaptics.com/products/embedded-processors/sl2610-product-line
.. _Synaptics Coralboard SL: https://developer.synaptics.com/docs/developer-kits/coralboard/sl/get-started
.. _Synaptics Coralboard Datasheet: https://developer.synaptics.com/docs/developer-kits/coralboard/sl/datasheet
.. _Synaptics Astra SDK Releases: https://synaptics-astra.github.io/doc/v/latest/linux/index.html
