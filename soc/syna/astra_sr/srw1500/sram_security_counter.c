/* SPDX-License-Identifier: Apache-2.0 */

#include <errno.h>
#include <zephyr/logging/log.h>
#include "bootutil/security_cnt.h"

LOG_MODULE_REGISTER(sram_counter, LOG_LEVEL_INF);

/* Same volatile bring-up policy as TF-M's OTP_NV_COUNTERS_RAM_EMULATION.
 * This is not a hardware monotonic counter and must not be used in production.
 */
static uint32_t security_counter;

fih_ret boot_nv_security_counter_init(void)
{
	LOG_WRN("SRAM security counter is volatile; persistent rollback protection unavailable");
	FIH_RET(FIH_SUCCESS);
}

fih_ret boot_nv_security_counter_get(uint32_t image_id, fih_int *value)
{
	if (image_id != 0 || value == NULL) {
		LOG_ERR("Invalid security-counter read");
		FIH_RET(FIH_FAILURE);
	}
	*value = fih_int_encode(security_counter);
	FIH_RET(FIH_SUCCESS);
}

int32_t boot_nv_security_counter_update(uint32_t image_id, uint32_t value)
{
	if (image_id != 0 || value < security_counter) {
		LOG_ERR("Invalid security-counter update");
		return -EINVAL;
	}
	security_counter = value;
	return 0;
}
