/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 2026 Synaptics Incorporated
 */
#ifndef CON_BOOT_CONSOLE_H
#define CON_BOOT_CONSOLE_H

#include <stdint.h>

/*
 * Read the bootloader console ring and acknowledge its handoff.
 *
 * console_mailbox_addr: MCU-visible AXI address of the shared console word
 *
 * mcu2css_window:       Configured MCU2CSS window used to validate the
 *                       bootloader-reported console address and map it to the
 *                       MCU-visible AXI aperture.
 */
struct con_boot_window;
int32_t bl_console_read_and_handoff(uint32_t console_mailbox_addr,
                                    const struct con_boot_window *mcu2css_window);

#endif /* CON_BOOT_CONSOLE_H */
