# Copyright (c) 2026 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0
cmake_minimum_required(VERSION 3.20.0)

if(NOT BOARD STREQUAL "sl2619_rdk/sl2619/m52")
  message(FATAL_ERROR "system_manager only supports sl2619_rdk/sl2619/m52. Got: ${BOARD}")
endif()

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(system_manager)

target_sources(app PRIVATE main.c image_parser.c gpt_parser.c gpt_blockdev_emmc.c gpt_blockdev_sdio.c)
target_sources_ifdef(CONFIG_SHELL app PRIVATE prompt.c)
target_sources_ifdef(CONFIG_SHELL app PRIVATE syna_shell.c)
