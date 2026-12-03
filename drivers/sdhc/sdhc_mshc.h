/*
 * Copyright (c) 2026 Synaptics, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef ZEPHYR_DRIVERS_SDHC_MSHC_H
#define ZEPHYR_DRIVERS_SDHC_MSHC_H

#include <stdint.h>
#include <zephyr/device.h>

/* Vendor quirks per driver instance */
struct dwc_mshc_vendor_quirks {
	/* Called at the beginning of dwc_mshc_init() */
	int (*pre_enable)(const struct device *dev);
	int (*post_enable)(const struct device *dev);
};

#include "sdhc_mshc_vendor_quirks.h"

#define SDHC_MSHC_VENDOR_QUIRK_GET(n) \
	COND_CODE_1(DT_INST_NODE_HAS_COMPAT(n, syna_sl261x_a55_sd), \
		    (&klamath_sd_quirks_##n), \
		    (COND_CODE_1(DT_INST_NODE_HAS_COMPAT(n, syna_sl261x_emmc), \
			(&dwc_mshc_vendor_quirks_##n), (NULL))))

#endif /* ZEPHYR_DRIVERS_SDHC_MSHC_H */
