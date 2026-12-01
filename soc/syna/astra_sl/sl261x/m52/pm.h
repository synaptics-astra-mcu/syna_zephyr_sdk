/*
 * Copyright (c) 2026 Synaptics Incorporated.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __PM_H__
#define __PM_H__

#ifdef __cplusplus
extern "C" {
#endif

void asoc_init_clock(void);
int ppu_set_power_mode(uint32_t /*power_state_e*/ mode);
int ppu_set_dynamic_transition(bool enable_dynamic_transition);
int pcsm_ctrl_config_ds_mode(uint32_t /*power_state_e*/ pstate);

#ifdef __cplusplus
}
#endif

#endif /* __PM_H__ */
