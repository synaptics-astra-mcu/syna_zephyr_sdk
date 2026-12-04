.. zephyr:board:: srw1500_rdk

Overview
********

The Synaptics Astra™ SRW1500 Series is an advanced AI-native connected MCU
with 2.4/5/6 GHz single-chip IEEE 802.11ax and 802.11be support, a 1x1 MAC,
baseband, and radio, plus integrated Bluetooth 6.0 and an 802.15.4 radio.
It is purpose-built for intelligent IoT systems that demand real-time inference,
low-latency responsiveness, and advanced wireless connectivity.

Supported Features
==================

.. zephyr:board-supported-hw::

The Astra SRW1500 Evaluation Platform Kit has the
following key features:

* Arm Cortex-M52 with Arm Helium vector extensions, 1 MB SRAM
* Integrated Arm Ethos-U55, with a 50 GOPS NPU for efficient on-device AI inference
* Embedded security architecture including Arm TrustZone®, AES, SAU, and MPU
* Comprehensive peripherals: SDIO, SPI, UART, I²C, PDM, ADC, DAC, PWM, and USB
* Wireless Connectivity: Tri-band 1x1 Wi-Fi 7 (2.4/5/6 GHz) operation: STA mode,
  SoftAP mode, Secure Boot, WPA2, WPA3, Wi-Fi 7 zperf traffic, 11k, WPS (client)
* Synaptics Smart Co-Ex™ technology for optimized 2.4 GHz Wi-Fi and
  Bluetooth coexistence
* Supports FreeRTOS and Zephyr operating systems

Hardware Peripherals
--------------------

The SRW1500 board support includes:

* UART for console, shell, logging, and MCUboot serial recovery
* GPIO and pin control
* I2C master and target controllers, plus SPI
* SDIO device interface
* xSPI NOR flash, flash map, and filesystem storage
* Counters, timers, slow-clock timer, and watchdogs
* PWM and USB device controller
* Ethos-U55 neural processing unit and its SRAM
* OTP and TRNG controllers
* Secure mailbox and security protection controllers, including SAU, TGU,
  MPC, PPC, and PPU
* TF-M AppCrypto backend for AES, SHA-256, and TRNG in TF-M builds

Boot and Storage
================

The board supports two application load modes:

* **RAM boot:** ROM UART downloads the Secure MCUboot image and application
  package to SRAM. The Non-Secure application is built with TF-M.
* **XIP boot:** MCUboot and the application execute from external xSPI NOR
  flash. The application can use TF-M or run as a single Secure Zephyr image.

Sysbuild builds standalone Zephyr MCUboot for the supported profiles. The
SRAM profile uses a Secure MCUboot image and a TF-M/Zephyr Non-Secure
application. The XIP profiles use Secure MCUboot with either a TF-M Non-Secure
application or a Secure Zephyr application.

Connections and I/Os
====================

UART0 is routed to the default FTDI pins at 230400 baud. To route FTDI UART to
the GPADC pins (P214 or newer boards), add ``uart0_ftdi_gpadc.overlay`` to the build. For example:

.. code-block:: console

   west build -b srw1500_rdk/srw1500/ns \
      zephyr_srsdk/samples/srw1500_smoke_test/ --sysbuild -- \
      -DEXTRA_DTC_OVERLAY_FILE="$PWD/zephyr_srsdk/boards/syna/astra_sr/srw1500/uart0_ftdi_gpadc.overlay"

For an XIP build, include the UART overlay alongside
``srw1500_rdk_xip.overlay`` in the semicolon-separated
``EXTRA_DTC_OVERLAY_FILE`` value.

Programming and Debugging
*************************

.. zephyr:board-supported-runners::

Strap settings
--------------

For programming the board, set STRAP 5 high (PU). After programming, set
STRAP 5 low (PD) before booting from flash. Use these settings for the
documented host-boot flow:

* STRAP 0: PD
* STRAP 1: PU
* STRAP 2: PD
* STRAP 3: PD
* STRAP 4: PD
* STRAP 5: PU while programming; PD when booting from flash
* STRAP 6: PD
* STRAP 7: PD
* STRAP 8: PU
* STRAP 9: PU

Flashing an XIP image
---------------------

With STRAP 5 high, flash the generated full-flash image:

.. code-block:: console

   python3 openocd_dltre_xspi_open.py <IMAGE_PATH>

Replace ``<IMAGE_PATH>`` with the full path to ``srw1500_zephyr_full_flash.bin``.

When flashing is complete, set STRAP 5 low and reset the board to boot from flash.

Setup
=====

Use this Linux host setup and workspace initialization:
.. note::

   Note: The minimum required Python version is 3.12.x.

.. code-block:: console

   sudo apt update
   sudo apt install python3-pip python3-venv zip unzip usbutils openocd gperf ninja-build binutils-arm-none-eabi
   python3 -m venv ~/.venvs/syna_zephyr
   source ~/.venvs/syna_zephyr/bin/activate
   python -m pip install --upgrade pip
   python -m pip install pycryptodome pexpect west cmake
   # In the next command (west init), --mr selects the manifest revision.
   # Replace main with the required SDK revision's branch name.
   west init -m https://github.com/synaptics-astra-mcu/syna_zephyr_sdk.git --mr main ~/syna_zephyr
   cd ~/syna_zephyr
   west update --group-filter +optional
   python -m pip install -r zephyr/scripts/requirements.txt
   west sdk install --version 1.0.0
   west syna-patch apply

Building
========

Build the application with Sysbuild. The SRW1500 board configuration selects
MCUboot; use a pristine build when switching between RAM and XIP profiles.

**RAM boot with TF-M**

.. code-block:: console

   west build --pristine -b srw1500_rdk/srw1500/ns \
      zephyr_srsdk/samples/srw1500_smoke_test/ --sysbuild

This is the default Non-Secure sysbuild profile. It builds Secure MCUboot and
the TF-M/Zephyr application for SRAM execution.

**XIP boot with TF-M**

.. code-block:: console

   west build --pristine -b srw1500_rdk/srw1500/ns \
      zephyr_srsdk/samples/srw1500_smoke_test/ --sysbuild -- \
      -DEXTRA_CONF_FILE="$PWD/zephyr_srsdk/boards/syna/astra_sr/srw1500/srw1500_rdk_xip.conf" \
      -DEXTRA_DTC_OVERLAY_FILE="$PWD/zephyr_srsdk/boards/syna/astra_sr/srw1500/srw1500_rdk_xip.overlay"

**Secure XIP boot without TF-M**

Use the Secure board target to build a single Secure Zephyr application with
standalone MCUboot:

.. code-block:: console

   west build --pristine -b srw1500_rdk \
      zephyr_srsdk/samples/srw1500_smoke_test/ --sysbuild -- \
      -DEXTRA_CONF_FILE="$PWD/zephyr_srsdk/boards/syna/astra_sr/srw1500/srw1500_rdk_xip.conf" \
      -DEXTRA_DTC_OVERLAY_FILE="$PWD/zephyr_srsdk/boards/syna/astra_sr/srw1500/srw1500_rdk_xip.overlay"

OTP Provisioning
-----------------

OTP provisioning is disabled by default in the smoke test. Select the mode
that matches the target board in
``zephyr_srsdk/samples/srw1500_smoke_test/prj.conf``.

For example, to select OTP V2:

.. code-block:: cfg

   CONFIG_OTP_PROVISIONED_DISABLED=n
   CONFIG_OTP_PROVISIONED_ENABLED=n
   CONFIG_OTP_PROVISIONED_V2_ENABLED=y

Smoke Test Cases
=================

For the full list of ``srw1500_smoke_test`` shell test cases, how to run
each one, and board rework/wiring notes, see the `SRW1500 Smoke Test Guide
</samples/srw1500_smoke_test/doc/index.rst>`_.

Wi-Fi Setup
===========

For Wi-Fi build instructions and shell commands, see the `SRW1500 Wi-Fi Setup
Guide </samples/net/wifi/shell/README_SRW1500.rst>`_.

Known Limitations
=================
- Wi-Fi SoftAP support currently limited HE mode. EHT mode support is in evaluation.
- Wi-Fi CSI support will be introduced in the upcoming releases.
- Production ready software will be available in early Q2 2027. 
- Intermediate Releases will be provided periodically based on new bug-fixes, 
  enhancements and optimizations.
