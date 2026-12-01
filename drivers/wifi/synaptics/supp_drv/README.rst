Synaptics Wi-Fi Design Note
===========================

Purpose
-------

This note describes the current Synaptics Wi-Fi integration in this workspace.
It is intended as a short guide for developers working with the driver family
and the SRW1500 validation flow.

Synaptics Wi-Fi supports building Zephyr's upstream Wi-Fi shell application for
SRW1500, while older chips continue to use the native API backend. The goal is
to let both generations coexist under one Zephyr-facing model.

Design Summary
--------------

The current design keeps one public Synaptics Wi-Fi feature switch,
``CONFIG_WIFI_SYNAPTICS``, and selects the implementation path from the chip
choice in Kconfig.

* Older chips such as 4381, 43711, and 4612 continue to use the native API
  backend.
* SRW1500 uses the supplicant-based backend.
* Backend selection is automatic from Kconfig, so application code does not
  need backend-specific logic.

This lets multiple chip generations live under one driver family instead of
creating separate product-specific integrations at the Zephyr API boundary.

Architecture Overview
---------------------

.. code-block:: text

   Application or sample
           |
           v
   Zephyr Wi-Fi API and net_mgmt
           |
           v
   CONFIG_WIFI_SYNAPTICS
           |
           v
      Selected chip
       /         \
      v           v
   Older chips   SRW1500
      |             |
      v             v
   Native API     Supplicant
    backend        backend
      |             |
      v             v
   Synaptics     Synaptics
   native_api    supplicant
   backend        backend
      \             /
       v           v
   MHD and chip-specific firmware assets

   Validation flow:

   * Older chips: legacy Synaptics validation sample
   * SRW1500: upstream Zephyr Wi-Fi shell sample with Synaptics overlays

SRW1500 Runtime Path
--------------------

.. code-block:: text

   User runs a Wi-Fi shell command
           |
           v
   Zephyr Wi-Fi shell sample
           |
           v
   net_mgmt and Zephyr Wi-Fi APIs
           |
           v
   CONFIG_WIFI_SYNAPTICS
           |
           v
   CONFIG_WIFI_SRW1500
           |
           v
   CONFIG_SYNA_WIFI_BACKEND_SUPPLICANT
           |
           v
   Synaptics supplicant backend
           |
           v
   wpa_supplicant integration
           |
           v
   MHD adaptor and event bridge
           |
           v
   SRW1500 Wi-Fi firmware and transport
           |
           v
   Scan, connect, disconnect, status

How Old Chips And New Chips Come Together
-----------------------------------------

The merge point is the Synaptics driver family under the Wi-Fi driver tree.

* ``zephyr_srsdk/drivers/wifi/CMakeLists.txt`` exposes one Synaptics subtree.
* ``zephyr_srsdk/drivers/wifi/synaptics/Kconfig.synaptics`` provides one
  public enable switch and one chip-selection choice.
* ``zephyr_srsdk/drivers/wifi/synaptics/CMakeLists.txt`` routes the build to
  the appropriate backend.

The practical split is:

* Legacy SDIO-oriented chips keep the existing native API path.
* SRW1500 takes the supplicant path because it aligns with the Zephyr Wi-Fi
  management flow used by the upstream shell sample.

The split happens below the Zephyr Wi-Fi API, not at the application-facing
sample layer:

* Both old and new chips enter through the same Zephyr Wi-Fi subsystem model.
* Chip choice decides the backend.
* The backend decides how it talks to MHD and chip-specific firmware assets.
* The validation sample strategy differs today: older chips still have a legacy
  Synaptics sample, while SRW1500 uses the upstream Wi-Fi shell sample as the
  main flow.

The shared flow is::

   Application -> Zephyr Wi-Fi APIs -> Synaptics driver family -> selected backend -> chip support package

The differing part is::

   Older chips: existing native_api backend + legacy Synaptics validation sample
   SRW1500: supplicant backend + upstream Zephyr Wi-Fi shell sample

Why SRW1500 Uses Wi-Fi Shell
----------------------------

For SRW1500, the primary flow is the upstream Zephyr Wi-Fi shell sample with a
Synaptics overlay and Synaptics driver enablement.

The main integration points are:

* ``zephyr/samples/net/wifi/shell/prj.conf`` for the upstream sample defaults.
* ``zephyr_srsdk/boards/syna/astra_sr/srw1500/srw1500_rdk_xip.conf`` for the
  SRW1500 RDK XIP configuration.
* ``zephyr_srsdk/samples/net/wifi/shell/synaptics/overlay_srw1500.conf`` for
  Synaptics SRW1500 enablement.
* ``zephyr_srsdk/boards/syna/astra_sr/srw1500/srw1500_rdk_xip.overlay`` for
  the board device-tree overlay.
* ``zephyr_srsdk/drivers/wifi/synaptics/Kconfig.synaptics`` for chip choice
  and backend selection.
* ``zephyr_srsdk/drivers/wifi/synaptics/CMakeLists.txt`` for backend build
  routing.

Build
-----

From the workspace root, build the upstream Zephyr Wi-Fi shell sample for the
SRW1500 RDK with a pristine build directory::

   west build --pristine -d build-wifi-shell-srw1500 -b srw1500_rdk zephyr/samples/net/wifi/shell -- \
     -DEXTRA_CONF_FILE="$PWD/zephyr_srsdk/boards/syna/astra_sr/srw1500/srw1500_rdk_xip.conf;$PWD/zephyr_srsdk/samples/net/wifi/shell/synaptics/overlay_srw1500.conf" \
     -DEXTRA_DTC_OVERLAY_FILE=$PWD/zephyr_srsdk/boards/syna/astra_sr/srw1500/srw1500_rdk_xip.overlay

Test
----

Flash the resulting image to the SRW1500 RDK and boot the system. The Zephyr
shell will be available after startup. Use the standard Zephyr Wi-Fi shell
commands to scan for networks and connect::

   wifi scan
   wifi connect -s myap -p mypassword -k 1

Replace ``myap`` and ``mypassword`` with the access point SSID and password.
The Wi-Fi shell also provides commands for disconnecting and checking
connection status. This exercises the standard Zephyr Wi-Fi shell workflow
through the Synaptics SRW1500 supplicant backend.

Current Scope And Non-Goals
---------------------------

Current scope:

* Keep a unified Synaptics Wi-Fi driver family.
* Reuse the upstream Zephyr Wi-Fi shell flow for SRW1500.
* Preserve support for older chips that still depend on the native API path.

Non-goals for now:

* No separate SRW1500 Wi-Fi sample owned by this team.
* No forced migration of all older-chip validation flows in one step.
* No backend-specific behavior exposed to applications unless a real product
  requirement makes that unavoidable.

Additional Design Notes
-----------------------

* Keep ``CONFIG_WIFI_SYNA`` only as a compatibility alias for existing
  Synaptics applications, while new integrations enable
  ``CONFIG_WIFI_SYNAPTICS`` directly.
* Keep chip-specific firmware, NVRAM, and CLM assets under the Synaptics HAL
  module so the application layer does not need per-chip file handling.
* Keep backend selection in Kconfig and build routing in CMake so the app layer
  stays simple.
* Limit Synaptics-specific sample additions to overlays and board configuration
  files where possible.
* Preserve the older ``zephyr_srsdk/samples/wifi/synaptics`` sample as a
  legacy validation path for native API chips until there is a clear reason to
  converge further.

Expected Evolution
------------------

The near-term architecture is a single Synaptics Wi-Fi family with two backend
implementations behind it:

* Native API backend for older chips.
* Supplicant backend for SRW1500-class devices.

If the Zephyr flow for Synaptics converges further, the preferred direction is
to converge on common Zephyr networking workflows first and only then reduce
duplicate sample coverage. Until then, compatibility and clean layering are
more important than forcing one internal implementation.
