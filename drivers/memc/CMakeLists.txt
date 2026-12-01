# Copyright (c) 2026 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

zephyr_library()
zephyr_library_sources_ifdef(CONFIG_MEMC_CAD_XSPI memc_cadence_xspi.c)

set_property(TARGET drivers__memc PROPERTY ALLOW_EMPTY TRUE)
