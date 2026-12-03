/*
 * Copyright (c) 2026 Synaptics Incorporated
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef ZEPHYR_DRIVERS_USB_COMMON_DWC2_SYNA_SL_USB2_H
#define ZEPHYR_DRIVERS_USB_COMMON_DWC2_SYNA_SL_USB2_H

#include <zephyr/drivers/clock_control.h>
#include <zephyr/drivers/reset.h>
#include <zephyr/kernel.h>

#include <syna_usb_phy.h>

struct usb_dw_syna_sl_config {
	const struct device *clk_dev;
	const clock_control_subsys_t clk_id;
	const struct reset_dt_spec core_rst;
	const struct reset_dt_spec mahb_rst;
	const struct reset_dt_spec sync_rst;
	const struct syna_usb_phy *phy;
};

static inline int syna_sl_usb2_init(const struct usb_dw_syna_sl_config *cfg, bool host)
{
	int ret;

	if (!device_is_ready(cfg->clk_dev)) {
		return -ENODEV;
	}
	ret = clock_control_on(cfg->clk_dev, cfg->clk_id);
	if (ret < 0) {
		return ret;
	}

	reset_line_toggle_dt(&cfg->sync_rst);
	reset_line_assert_dt(&cfg->core_rst);
	reset_line_assert_dt(&cfg->mahb_rst);

	ret = cfg->phy->enable(cfg->phy);
	if (ret < 0) {
		return ret;
	}

	reset_line_deassert_dt(&cfg->core_rst);
	k_busy_wait(10);
	reset_line_deassert_dt(&cfg->mahb_rst);
	k_busy_wait(50);

	return cfg->phy->set_mode(cfg->phy, host);
}

#define SYNA_SL_USB2_CONFIG(n) \
	{ \
		.clk_dev = DEVICE_DT_GET(DT_INST_CLOCKS_CTLR(n)),		\
		.clk_id = (clock_control_subsys_t)				\
			DT_INST_CLOCKS_CELL(n, clkid),				\
		.core_rst = RESET_DT_SPEC_INST_GET_BY_IDX(n, 0),		\
		.mahb_rst = RESET_DT_SPEC_INST_GET_BY_IDX(n, 1),		\
		.sync_rst = RESET_DT_SPEC_INST_GET_BY_IDX(n, 2),		\
		.phy = &USB_SYNA_PHY_PSEUDODEV_NAME(DT_DRV_INST(n)),	\
	}

#endif /* ZEPHYR_DRIVERS_USB_COMMON_DWC2_SYNA_SL_USB2_H */
