# Copyright (c) 2026 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

zephyr_library()

zephyr_library_sources_ifdef(CONFIG_SM_PM pm_core.c pm_wakeup.c pm_runtime.c)
zephyr_library_sources_ifdef(CONFIG_SM_PM pm_domain.c sm_ipc.c sys_mng.c)
zephyr_include_directories(.)
zephyr_library_property(ALLOW_EMPTY TRUE)
