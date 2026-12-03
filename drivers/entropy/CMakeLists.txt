# SPDX-License-Identifier: Apache-2.0

zephyr_syscall_header(${ZEPHYR_BASE}/include/zephyr/drivers/entropy.h)

zephyr_library_sources_ifdef(CONFIG_ENTROPY_SYNA_BCM entropy_syna_bcm.c)
zephyr_library_sources_ifdef(CONFIG_ENTROPY_DWC_TRNG entropy_dwc_trng.c)
set_property(TARGET drivers__entropy PROPERTY ALLOW_EMPTY TRUE)

if(CONFIG_ENTROPY_OPTEE)
  zephyr_library_named(syna_entropy_optee)
  zephyr_library_sources(entropy_optee.c)
endif()
