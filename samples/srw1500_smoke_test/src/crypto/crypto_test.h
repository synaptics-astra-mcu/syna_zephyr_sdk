/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef SRW1500_SMOKE_TEST_CRYPTO_TEST_H_
#define SRW1500_SMOKE_TEST_CRYPTO_TEST_H_

#include <stddef.h>
#include <zephyr/shell/shell.h>

/* crypto_test [aes|sha256|trng|all]: PSA Crypto -> TF-M -> AppCrypto known-answer tests. */
int crypto_test(const struct shell *sh, size_t argc, char **argv);

#endif /* SRW1500_SMOKE_TEST_CRYPTO_TEST_H_ */
