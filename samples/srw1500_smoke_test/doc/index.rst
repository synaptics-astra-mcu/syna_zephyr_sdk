SRW1500 Smoke Test
===================

Overview
********

This sample is a shell-driven peripheral and security smoke test for the
Synaptics SRW1500 RDK. Every test case is registered under a single ``tests``
shell command and is invoked as ``tests <subcommand> [args]``.

See `SRW1500 RDK Documentation <../../../boards/syna/astra_sr/srw1500/doc/index.rst>`_
for the full build and programming instructions (board targets, RAM boot,
XIP boot, and the exact ``west build`` invocations).

Connecting to the console
**************************

UART0 (default)
----------------

Connect to UART0 at 230400 baud through the FTDI interface. This is the
default console and shell backend for every build of this sample.

UART over USB (CDC-ACM)
------------------------

XIP builds (``srw1500_rdk_xip.conf``) also bring up a USB high-speed CDC-ACM
device at boot, regardless of build target. ``main()`` calls
``srw1500_usb_debug_init()`` whenever ``CONFIG_USB_DEVICE_STACK_NEXT`` is set,
which registers the USB descriptors (product ``Srw1500``, manufacturer
``Srw1500 Manufacturer``, serial ``26.09.20.01``, VID ``0x06CB`` / PID
``0x0066``), adds the high-speed configuration, registers the ``cdc_acm_0``
class instance, and enables the device.

By default this USB serial device enumerates on the host but carries no
console or shell traffic - both stay on UART0. To route the console and
shell over USB instead:

1. Build with ``srw1500_rdk_xip.conf`` as usual (see the board documentation).
2. In ``boards/syna/astra_sr/srw1500/srw1500_rdk_xip.overlay``, uncomment::

       zephyr,console = &cdc_acm_uart0;
       zephyr,shell-uart = &cdc_acm_uart0;

3. In ``srw1500_rdk_xip.conf``, flip the matching Kconfig options::

       CONFIG_LOG_BACKEND_UART=n
       CONFIG_SHELL_LOG_BACKEND=y

4. Rebuild with ``west build --pristine ...`` and connect to the board's USB
   port. The console and shell now appear on the enumerated CDC-ACM serial
   device (for example ``/dev/ttyACM0``) instead of the FTDI UART0 port.

All test cases
**************

* ``gpio_test <out|in>``
* ``pwm_test [capture <0|25|50|75|100>]``
* ``i2c_master_test``
* ``i2c_loopback_test``
* ``spi_master_test``
* ``spi_loopback_test``
* ``timer_test``
* ``slowclk_timer_test``
* ``watchdog_test``
* ``slowclk_watchdog_test``
* ``flash_test``
* ``flash_rww_irq_test``
* ``flash_rww_task_switch_test``
* ``cache_benchmark``
* ``littlefs_test``
* ``ramfs_test`` (not built by the default configuration)
* ``sdio_f2_rx_test``
* ``sdio_f2_tx_test``
* ``heap_test``
* ``npu_test`` (XIP build only)
* ``trng_test``
* ``psa_framework_version`` (TF-M build only)
* ``tfm_storage_test`` (TF-M build only)
* ``crypto [aes|sha256|trng|all]`` (TF-M build only)

Use ``tests`` with no arguments, or shell Tab completion, to list the
subcommands actually available in the build you flashed.

Test case details
******************

gpio_test
---------

Run: ``tests gpio_test out`` or ``tests gpio_test in``

* ``out`` drives ``MCU_GPIO26`` (GPIO3 pin 2) high for 3 seconds, then low.
* ``in`` configures ``MCU_GPIO27`` (GPIO3 pin 3) as an interrupt input and
  waits for a rising edge before reporting it detected. wiring: SRW1500 GPIO27 
  should be connected to ground while starting test, after it prints Waiting 
  for rising edge, release it to trigger the interrupt.

pwm_test
--------

Run: ``tests pwm_test`` or ``tests pwm_test capture <0|25|50|75|100>``

* With no arguments, sweeps the PWM output through 0/25/50/75/100% duty
  cycle at a 1 ms period, pausing 1 second between steps.
* With ``capture <duty>``, drives the requested duty cycle and measures it
  back using the PWM capture input, reporting the measured period and pulse
  width. Requires ``GPADC_IN5`` wired directly to ``MCU_GPIO18``.

i2c_master_test
---------------

Run: ``tests i2c_master_test``

Configures I2C0 as a Fast-mode (400 kHz) controller, writes 4 bytes to an
external target at address ``0x42`` ("Sabre"), then reads 8 bytes back, and
prints a PASS/FAIL summary for each direction. Wiring: SRW1500 GPIO20 ->
Sabre I2CS SDA, GPIO21 -> Sabre I2CS SCL, grounds tied together.

**Note:** both SDA and SCL need external pull-up resistors to work.

i2c_loopback_test
------------------

Run: ``tests i2c_loopback_test``

Registers the on-board I2CS0 controller as an I2C target, then uses I2C0 as
a controller to write to and read from that same target address, all on one
board (no external device needed). Reports PASS/FAIL for the controller
write/read and whether the target's write/read/stop callbacks fired.

**Board rework required:** ``i2cs0`` uses ``MCU_GPIO28`` as its SDA line
(``GPIO_6__I2C_SLV_SDA``, paired with ``MCU_GPIO29``/``GPIO_7__I2C_SLV_SCL``
for SCL). On the RDK, ``MCU_GPIO28`` is a shared net with several possible
destinations selected by 0-ohm resistor population, and the board ships with
R50 populated, which routes it to ``MCU_GPIO28_JTAG_A_CONN``/TP47 (JTAG-A
Reset) by default instead of the I2C connector. With the factory population,
the I2CS0 target's SDA pin is not connected to the I2C0 controller pins used
by this test, so ``i2c_loopback_test`` will not work out of the box. To
bring the signal to the I2C side instead:

* De-populate **R50** (removes the ``MCU_GPIO28`` -> JTAG-A Reset / TP47
  path).
* Populate **R242** (0-ohm), which connects ``MCU_GPIO28`` to
  ``MCU_GPIO28_I2C_CONN`` instead.

**Note:** both SDA and SCL need external pull-up resistors to work.

spi_master_test
-----------------

Run: ``tests spi_master_test``

Sends a 4-byte command over SPI0 and prints 4 version bytes read back from
the response. The command bytes (``0x5B 0x5A 0x33 0x0A``) match the ones
``i2c_master_test`` sends to the external "Sabre" target, so this is the
same reference target queried over SPI instead of I2C.

Wiring: SRW1500 ``MCU_GPIO22``/MOSI -> Sabre SDI, ``MCU_GPIO23``/CLK ->
Sabre SCLK, ``MCU_GPIO24``/CS -> Sabre CS, ``MCU_GPIO25``/MISO -> Sabre SDO,
Sabre GND -> SRW1500 GND. Use the connector and resistor population in the
table below to match Sabre's logic-level voltage.

**Connector selection by voltage domain:** SPI0's four signals
(``MCU_GPIO22``/MOSI, ``MCU_GPIO23``/CLK, ``MCU_GPIO24``/CS,
``MCU_GPIO25``/MISO) are each routed by 0-ohm resistor population to one of
several connectors, with the Arduino SPI connector populated by default
(``ARDU_SPI_CONN``, labeled "Default: Expansion header"). For wiring an
external SPI target to run ``spi_master_test``, use:

* **ARDU_SPI_CONN** (the Arduino expansion header) when the target device
  uses **1.8 V** signaling.
* **LCD_CONN** when the target device uses **3.3 V** signaling.

Everywhere earlier guidance referred to wiring through ``LCD_CONN``, use
``ARDU_SPI_CONN`` instead for 1.8 V targets; keep ``LCD_CONN`` for 3.3 V
targets.

Population resistors per signal:

======================  ================  ================
Signal (pin)            ARDU_SPI_CONN     LCD_CONN
======================  ================  ================
MCU_GPIO22 (MOSI)       R57               R61
MCU_GPIO23 (CLK)        R56               R65
MCU_GPIO24 (CS)         R44               R241
MCU_GPIO25 (MISO)       R240              R239
======================  ================  ================

Populate the resistor for the connector you are wiring to and de-populate
the other one for that same signal.

spi_loopback_test
-------------------

Run: ``tests spi_loopback_test``

Transmits a known 12-byte pattern over SPI0 and compares it against what is
received, printing ``SPI loopback: PASS`` or ``FAIL``. Requires GPIO2 (MOSI)
wired directly to GPIO5 (MISO).

timer_test
----------

Run: ``tests timer_test``

Starts the general-purpose timer counter, arms a 1-second top-value
callback, waits 1.5 seconds for it to fire, then stops the counter.

slowclk_timer_test
--------------------

Run: ``tests slowclk_timer_test``

Enables the LFRC oscillator for the slow-clock domain, then runs the same
1-second top-value callback test as ``timer_test`` but against the
slow-clock timer peripheral.

watchdog_test
--------------

Run: ``tests watchdog_test``

Installs a two-stage watchdog timeout (warning, then expiry) with a 1-second
window and ``WDT_FLAG_RESET_NONE``, feeds it once after 1.5 seconds, then
waits 5 seconds and disables it so the expiry callback can be observed
without resetting the SoC.

slowclk_watchdog_test
------------------------

Run: ``tests slowclk_watchdog_test``

Same two-stage timeout/feed/disable sequence as ``watchdog_test``, but
against the slow-clock watchdog peripheral (also enables the LFRC
oscillator first).

flash_test
----------

Run: ``tests flash_test``

Erases a fixed test region of external xSPI flash, writes a known pattern,
reads it back and verifies it matches, then erases the region again and
verifies every byte reads back as ``0xFF``.

flash_rww_irq_test
---------------------

Run: ``tests flash_rww_irq_test``

Starts a periodic timer, then erases several flash blocks and performs a
write-after-erase while that timer's ISR executes code from the same xSPI
flash via XIP (read-while-write). Fails if no XIP fetch window is observed
during the erase/write.

flash_rww_task_switch_test
------------------------------

Run: ``tests flash_rww_task_switch_test``

Similar to ``flash_rww_irq_test``, but exercises read-while-write under a
Zephyr thread/task switch instead of an ISR: a high-priority thread runs
concurrently with a lower-priority thread erasing flash, and the test fails
if the high-priority thread never got to execute during the erase.

cache_benchmark
---------------

Run: ``tests cache_benchmark``

Benchmarks xSPI read throughput through the on-the-fly (OTF) cache.

littlefs_test
-------------

Run: ``tests littlefs_test``

Mounts (formatting first if needed) a LittleFS filesystem on the
``storage_partition`` flash area at ``/lfs``, writes ``hello littlefs``
to ``/lfs/test.txt``, reads it back, and verifies the contents match. The
message printed on success differs by build: *"NS LittleFS read/write on
FILESYSTEM_AREA passed"* on the TF-M build, or *"LittleFS read/write on
Secure FILESYSTEM_AREA passed"* on the non-TF-M build - the storage area
itself is the same partition either way.

ramfs_test
----------

Not built by the default configuration. This command only compiles in place
of ``littlefs_test`` if the application selects ``CONFIG_FAT_FILESYSTEM_ELM``
instead of ``CONFIG_FILE_SYSTEM_LITTLEFS`` on a non-TF-M build; this sample's
``prj.conf`` always selects LittleFS, so this path is not reachable as
configured. Where it does build, it mounts a RAM-backed FAT filesystem at
``/RAM:``, writes a line, and reads it back.

sdio_f2_rx_test
-----------------

Run: ``tests sdio_f2_rx_test``

Sets up an RX DMA descriptor on SDIO function 2, submits it, waits for the
host to enable function 2 and for the DMA to complete, then prints the
first bytes received.

sdio_f2_tx_test
-----------------

Run: ``tests sdio_f2_tx_test``

Fills a buffer with a known pattern, submits it as a TX DMA descriptor on
SDIO function 2, waits for the host to enable function 2, and waits for the
transfer to complete.

heap_test
---------

Run: ``tests heap_test``

Allocates memory with ``k_malloc``/``k_calloc`` and libc ``malloc``/``calloc``,
checks that every allocation lands inside the ``sram_heap0`` region, writes
and reads back a pattern through the kernel and libc allocations, and checks
that the ``calloc`` allocations are zero-initialized.

npu_test
--------

Run: ``tests npu_test``

Only present in XIP builds (needs ``CONFIG_TENSORFLOW_LITE_MICRO`` and
``CONFIG_ETHOS_U`` from ``srw1500_rdk_xip.conf``). Runs a TFLite-Micro
keyword-spotting CNN inference on the Arm Ethos-U55 NPU and reports the
result. On the TF-M/Non-Secure target, TF-M must first enable the NPU clock,
release its reset, and grant Non-secure PPC access before Zephyr starts; see
``src/npu/README.rst`` for the register-level detail and model-generation
steps.

trng_test
---------

Run: ``tests trng_test [word-count]``

Reads ``word-count`` (default 1, max 12) 32-bit words from the chosen
entropy device and prints them in hex.

psa_framework_version
------------------------

TF-M build only (``CONFIG_BUILD_WITH_TFM``).

Run: ``tests psa_framework_version``

Calls ``psa_framework_version()`` across the Non-Secure to Secure boundary
and prints the returned PSA Framework version, confirming the TF-M IPC
connection is working.

tfm_storage_test
-----------------

TF-M build only.

Run: ``tests tfm_storage_test``

Exercises the PSA Internal Trusted Storage (ITS) API end to end: set, get
(full value, a middle slice, a truncated tail, an at-end zero-length read,
and an out-of-range offset that must fail), get_info, overwrite with a
shorter value, and remove, checking every result and error code along the
way.

**Note:** For tfm_storage_test , ITS will be stored in RAM currently.

crypto
------

TF-M build only (``CONFIG_PSA_CRYPTO``, enabled by
``boards/syna/astra_sr/srw1500/sysbuild/application_tfm.conf``).

Run: ``tests crypto [aes|sha256|trng|all]`` (default ``all``)

Runs PSA Crypto known-answer tests routed through TF-M's AppCrypto secure
partition:

* ``aes`` - AES encrypt/decrypt known-answer test for ECB and CBC mode.
* ``sha256`` - SHA-256 known-answer test.
* ``trng`` - ``psa_generate_random()`` through the AppCrypto TRNG.
* ``all`` - runs all three and prints a final ``crypto_test: N passed, N
  failed`` summary.

The TF-M secure side also logs ``[appcrypto] ...`` for each operation; add
``fragments/crypto_trace.conf`` (below) for more detailed TF-M-side logging.

Tracing TF-M requests
**********************

The ``fragments/`` directory contains optional Kconfig fragments useful when
debugging the TF-M-only test cases above. Add one with ``EXTRA_CONF_FILE``,
alongside any other extra conf files already required by the chosen build
profile:

* ``fragments/tfm_req_trace.conf`` - Print ``[TFM][<PARTITION>] ...`` for
  every request reaching a TF-M partition. Works without PSA Crypto.
* ``fragments/crypto_trace.conf`` - Enable AppCrypto and TF-M SPM/partition
  debug logging for the ``crypto`` test case.
