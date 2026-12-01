# Copyright (c) 2026 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

zephyr_library()
zephyr_library_sources_ifdef(CONFIG_PWM_TCPWM_SYNA tcpwm_syna.c)
set_property(TARGET drivers__pwm PROPERTY ALLOW_EMPTY TRUE)
zephyr_library_property(ALLOW_EMPTY TRUE)
