SRW1500 Bluetooth Shell over IPC
================================

Description
***********

This sample demonstrates the Zephyr Bluetooth shell on the Synaptics SRW1500
RDK. The Zephyr Bluetooth Host runs on the MCU and communicates with the BTSS
Bluetooth Controller through shared-memory IPC.

The application supports Bluetooth LE Central and Peripheral roles, scanning,
advertising, connections, GATT operations, and pairing through shell commands.
The default Bluetooth device name is ``Zephyr SRW1500``.

The HCI transport uses the following path::

    Zephyr Bluetooth Host
        -> Zephyr HCI IPC driver
        -> Synaptics BTSS IPC Service backend
        -> PAL shared-memory transport
        -> BTSS Bluetooth Controller

The BTSS IPC backend and PAL sources are located in
``modules/hal_synaptics/bt/bt_ipc``. The application also includes peripheral,
LittleFS, heap, cache, and optional NPU tests inherited from the SRW1500 smoke
test application.

Requirements
************

* Synaptics SRW1500 RDK.
* A configured Synaptics Zephyr workspace with the required SDK patches applied.
* A supported Zephyr toolchain and the ``srsdk_tools`` image-generation assets.
* An FTDI UART connection for the console and shell.
* A compatible BT firmware image in external XSPI Flash.
* A Bluetooth LE peer or mobile application for connection and GATT testing.

The board target used by this sample is ``srw1500_rdk``. The build command below
selects the Secure application XIP configuration with MCUboot. It does not select
the ``/ns`` TF-M application target.

IPC interface
*************

HCI traffic is exchanged internally through shared memory and the BTSS interrupt;
no external HCI UART connection is required.

The build below uses ``uart0_ftdi_gpadc.overlay`` to route the application console
to the following UART0 pins:

* ``GPADC_IN4``: UART0 TX, connect to the adapter RX.
* ``GPADC_IN6``: UART0 RX, connect to the adapter TX.
* Connect the adapter and board grounds together.

Building and Running
********************

Build the application
---------------------

Activate the workspace's Zephyr build environment. Run the following command
from the workspace root, which contains ``zephyr`` and ``zephyr_srsdk``::

    west build --pristine -b srw1500_rdk \
        zephyr_srsdk/samples/srw1500_BT_shell_IPC_test/ \
        --sysbuild -d build_bt_shell_ipc -- \
        -DEXTRA_CONF_FILE="$PWD/zephyr_srsdk/boards/syna/astra_sr/srw1500/srw1500_rdk_xip.conf" \
        -DEXTRA_DTC_OVERLAY_FILE="$PWD/zephyr_srsdk/boards/syna/astra_sr/srw1500/srw1500_rdk_xip.overlay;$PWD/zephyr_srsdk/boards/syna/astra_sr/srw1500/uart0_ftdi_gpadc.overlay"

This command uses POSIX shell syntax, including ``$PWD`` and backslash line
continuations. Keep the overlay list quoted because it contains a semicolon.
The sample's ``app.overlay`` is added by its ``CMakeLists.txt``.

The principal configuration options in ``prj.conf`` are::

    CONFIG_BT=y
    CONFIG_BT_SHELL=y
    CONFIG_BT_CENTRAL=y
    CONFIG_BT_PERIPHERAL=y
    CONFIG_IPC_SERVICE_BACKEND_SYNA_BTSS=y
    CONFIG_BT_SMP=y
    CONFIG_BT_SETTINGS=y
    CONFIG_SETTINGS_FILE_PATH="/lfs/settings/run"
    CONFIG_SRAM_VECTOR_TABLE=n

The ``zephyr,bt-hci-ipc`` devicetree node selects the HCI IPC driver. The
``syna,btss-ipc`` parent node selects the Synaptics transport backend.

Program the Flash image
-----------------------

The generated application files are under::

    build_bt_shell_ipc/srw1500_BT_shell_IPC_test/zephyr/

Use ``srw1500_zephyr_full_flash.bin`` for initial programming. It contains the
boot assets, application image, and BT firmware at their configured offsets.
The image starts at Flash offset ``0x0``.

The application-only ``srw1500_zephyr_m52_flash.bin`` starts at Flash offset
``0x72000``. It does not contain the BT firmware and assumes that compatible
boot assets and BT firmware are already programmed.

Follow the SRW1500 board documentation in
``boards/syna/astra_sr/srw1500/doc/index.rst`` for the complete programming setup.
With the board's OpenOCD programming tools installed, copy the full image to the
programming tool directory and run::

    python openocd_flash_erase.py srw1500_zephyr_full_flash.bin

Use the board's documented strap configuration: select host-boot mode with
STRAP 2 pulled up for programming, then pull STRAP 2 down and power-cycle the
board for Flash boot. Full-image programming can overwrite existing filesystem
data; preserve any files that must survive reprogramming.

Initialize Bluetooth
--------------------

After boot, the application displays the ``Srw1500:$`` shell prompt. Bluetooth
initialization is started explicitly with ``bt init``.

To mount LittleFS before using the filesystem-backed settings, run::

    Srw1500:$ tests littlefs_test
    Srw1500:$ bt init

The LittleFS test mounts ``/lfs`` and creates or updates ``/lfs/test.txt``. If the
initial mount fails, the test attempts to format the storage partition, which
removes existing files in that partition. The Bluetooth shell loads settings after successful
initialization by default. Use ``bt settings-load`` to reload them explicitly
after mounting if needed.

On ``bt init``, the IPC backend powers and prepares BTSS, downloads its firmware,
configures the shared-memory transport, and enables HCI communication.

Scan for nearby devices::

    Srw1500:$ bt scan on
    Srw1500:$ bt scan off

Advertise as a Bluetooth LE Peripheral::

    Srw1500:$ bt advertise on
    Srw1500:$ bt advertise off

Use ``help`` and the shell's Tab completion to discover the available ``bt``,
``gatt``, and ``tests`` subcommands. Connection and pairing commands depend on
the peer address and the enabled Zephyr shell features.

Sample output
*************

The following is an illustrative shell session. Firmware logs, device addresses,
and scan results depend on the firmware version and nearby devices::

    Srw1500:$ bt init
    ... BTSS firmware download and HCI initialization messages ...
    Bluetooth initialized
    Settings Loaded
    Srw1500:$ bt advertise on
    Advertising started
    Srw1500:$ bt advertise off
    ...
    Srw1500:$ bt scan on
    Bluetooth active scan enabled
    ... discovered device reports ...
    Srw1500:$ bt scan off
    Scan successfully stopped

Advertising, pairing, and Battery Service
-----------------------------------------

The following session shows advertising, a connection from a phone, Numeric
Comparison pairing, bonding, and a Battery Service level update. Connect from
the phone after advertising starts, confirm the displayed passkey on both
devices, and enable Battery Level notifications on the phone::

    Srw1500:$ bt init
    Srw1500:$ bt bondable on
    Srw1500:$ bt auth yesno
    Srw1500:$ bt advertise on name-ad
    Advertising started
    Connected: 45:D1:D7:ED:D2:35 (random)
    LE conn param req: int (0x0018, 0x0028) lat 0 to 500
    LE conn param updated: int 0x0027 lat 0 to 500
    LE conn param updated: int 0x0028 lat 0 to 42
    Confirm passkey for 45:D1:D7:ED:D2:35 (random): 845503
    Srw1500:$ bt auth-passkey-confirm
    Security changed: 45:D1:D7:ED:D2:35 (random) level 4
    Identity resolved 45:D1:D7:ED:D2:35 (random) -> B0:D5:FB:BE:74:76 (public)
    Bonded with B0:D5:FB:BE:74:76 (public)
    Srw1500:$ [00:05:00.180,000] <inf> bas: BAS Notifications enabled
    Srw1500:$ tests bas_level 90
    Battery level set to 90%
