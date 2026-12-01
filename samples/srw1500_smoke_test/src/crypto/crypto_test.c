/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "crypto_test.h"

#include <errno.h>
#include <string.h>
#include <zephyr/sys/util.h>
#include <zephyr/kernel.h>
#include <zephyr/timing/timing.h>
#include <psa/crypto.h>

/* NIST SP 800-38A F.1 / F.2 plaintext (4 blocks). */
#define PT_HEX \
    "6bc1bee22e409f96e93d7e117393172a" \
    "ae2d8a571e03ac9c9eb76fac45af8e51" \
    "30c81c46a35ce411e5fbc1191a0a52ef" \
    "f69f2445df4f9b17ad2b417be66c3710"

#define KEY128_HEX "2b7e151628aed2a6abf7158809cf4f3c"
#define KEY256_HEX "603deb1015ca71be2b73aef0857d77811f352c073b6108d72d9810a30914dff4"
#define IV_HEX     "000102030405060708090a0b0c0d0e0f"

#define ECB128_CT_HEX \
    "3ad77bb40d7a3660a89ecaf32466ef97" \
    "f5d3d58503b9699de785895a96fdbaaf" \
    "43b1cd7f598ece23881b00e3ed030688" \
    "7b0c785e27e8ad3f8223207104725dd4"

#define ECB256_CT_HEX \
    "f3eed1bdb5d2a03c064b5a7e3db181f8" \
    "591ccb10d410ed26dc5ba74a31362870" \
    "b6ed21b99ca6f4f9f153e7b1beafed1d" \
    "23304b7a39f9f3ff067d8d8f9e24ecc7"

#define CBC128_CT_HEX \
    "7649abac8119b246cee98e9b12e9197d" \
    "5086cb9b507219ee95db113a917678b2" \
    "73bed6b8e3c1743b7116e69e22229516" \
    "3ff1caa1681fac09120eca307586e1a7"

#define SHA256_ABC_HEX   "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"
#define SHA256_EMPTY_HEX "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"
/* SHA-256 of 1000 bytes: msg[i] = (i * 7 + 3) & 0xff */
#define SHA256_1000_HEX  "1e9bc38cbf860b9ec31918b065f9b52476c549a782e0e7990bed8ce3868d2371"

#define MAX_DATA 64U
#define BULK_LEN 1024U /* > 512 B so the BCM scratchpad path loops more than once */
#define RNG_LEN  128U

/* Delay to allow UART hardware TX FIFO to flush before context switching to TF-M */
#define UART_FLUSH_DELAY() k_msleep(20)

/* ANSI Escape code for Bold Green text */
#define GRN_TIME "\x1B[33m[Time: %lu ns / %lu cycles]\x1B[0m"

struct kat_ctx {
    const struct shell *sh;
    unsigned int pass;
    unsigned int fail;
};

static void kat_result_time(struct kat_ctx *c, const char *name, bool ok, int detail, uint64_t ns, uint64_t cycles)
{
    if (ok) {
        c->pass++;
        shell_print(c->sh, "  PASS  %s " GRN_TIME, name, (unsigned long)ns, (unsigned long)cycles);
    } else {
        c->fail++;
        shell_error(c->sh, "  FAIL  %s (%d)", name, detail);
    }

	/* Wait for the Zephyr UART to finish transmitting the PASS/FAIL 
       string before we drop into TF-M for psa_destroy_key() */
    UART_FLUSH_DELAY();
}

static size_t from_hex(const char *hex, uint8_t *out, size_t max)
{
    size_t n = hex2bin(hex, strlen(hex), out, max);
    return n;
}

static psa_status_t import_aes_key(const uint8_t *key, size_t key_len, psa_algorithm_t alg,
                   psa_key_id_t *id)
{
    psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;

    psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_ENCRYPT | PSA_KEY_USAGE_DECRYPT);
    psa_set_key_algorithm(&attr, alg);
    psa_set_key_type(&attr, PSA_KEY_TYPE_AES);
    psa_set_key_bits(&attr, key_len * 8U);

    return psa_import_key(&attr, key, key_len, id);
}

static void aes_ecb_kat(struct kat_ctx *c, const char *name, const char *key_hex,
            const char *ct_hex)
{
    uint8_t key[32], pt[MAX_DATA], ct[MAX_DATA], out[MAX_DATA];
    size_t key_len = from_hex(key_hex, key, sizeof(key));
    size_t pt_len = from_hex(PT_HEX, pt, sizeof(pt));
    size_t ct_len = from_hex(ct_hex, ct, sizeof(ct));
    psa_key_id_t id = PSA_KEY_ID_NULL;
    size_t out_len = 0;
    psa_status_t st;
    timing_t start_t, end_t;
    uint64_t cycles, ns;

    st = import_aes_key(key, key_len, PSA_ALG_ECB_NO_PADDING, &id);
    if (st != PSA_SUCCESS) {
        kat_result_time(c, name, false, st, 0, 0);
        return;
    }

    UART_FLUSH_DELAY();
    timing_start();
    start_t = timing_counter_get();
    st = psa_cipher_encrypt(id, PSA_ALG_ECB_NO_PADDING, pt, pt_len, out, sizeof(out), &out_len);
    end_t = timing_counter_get();
    timing_stop();
    
    cycles = timing_cycles_get(&start_t, &end_t);
    ns = timing_cycles_to_ns(cycles);

    kat_result_time(c, name, st == PSA_SUCCESS && out_len == ct_len && memcmp(out, ct, ct_len) == 0, st, ns, cycles);

    memset(out, 0, sizeof(out));

    UART_FLUSH_DELAY();
    timing_start();
    start_t = timing_counter_get();
    st = psa_cipher_decrypt(id, PSA_ALG_ECB_NO_PADDING, ct, ct_len, out, sizeof(out), &out_len);
    end_t = timing_counter_get();
    timing_stop();

    cycles = timing_cycles_get(&start_t, &end_t);
    ns = timing_cycles_to_ns(cycles);

    kat_result_time(c, "  decrypt", st == PSA_SUCCESS && out_len == pt_len && memcmp(out, pt, pt_len) == 0, st, ns, cycles);

    psa_destroy_key(id);
}

static psa_status_t cbc_run(psa_key_id_t id, bool encrypt, const uint8_t *iv, const uint8_t *in,
                size_t in_len, uint8_t *out, size_t out_size, size_t *out_len)
{
    psa_cipher_operation_t op = PSA_CIPHER_OPERATION_INIT;
    size_t n = 0, total = 0;
    psa_status_t st;

    st = encrypt ? psa_cipher_encrypt_setup(&op, id, PSA_ALG_CBC_NO_PADDING)
             : psa_cipher_decrypt_setup(&op, id, PSA_ALG_CBC_NO_PADDING);
    if (st == PSA_SUCCESS) {
        st = psa_cipher_set_iv(&op, iv, 16);
    }
    if (st == PSA_SUCCESS) {
        st = psa_cipher_update(&op, in, in_len, out, out_size, &n);
        total = n;
    }
    if (st == PSA_SUCCESS) {
        st = psa_cipher_finish(&op, out + total, out_size - total, &n);
        total += n;
    }
    if (st != PSA_SUCCESS) {
        psa_cipher_abort(&op);
    }

    *out_len = total;
    return st;
}

static void aes_cbc_kat(struct kat_ctx *c)
{
    uint8_t key[16], iv[16], pt[MAX_DATA], ct[MAX_DATA], out[MAX_DATA];
    size_t key_len = from_hex(KEY128_HEX, key, sizeof(key));
    size_t pt_len = from_hex(PT_HEX, pt, sizeof(pt));
    size_t ct_len = from_hex(CBC128_CT_HEX, ct, sizeof(ct));
    psa_key_id_t id = PSA_KEY_ID_NULL;
    size_t out_len = 0;
    psa_status_t st;
    timing_t start_t, end_t;
    uint64_t cycles, ns;

    from_hex(IV_HEX, iv, sizeof(iv));

    st = import_aes_key(key, key_len, PSA_ALG_CBC_NO_PADDING, &id);
    if (st != PSA_SUCCESS) {
        kat_result_time(c, "AES-128-CBC", false, st, 0, 0);
        return;
    }

    UART_FLUSH_DELAY();
    timing_start();
    start_t = timing_counter_get();
    st = cbc_run(id, true, iv, pt, pt_len, out, sizeof(out), &out_len);
    end_t = timing_counter_get();
    timing_stop();

    cycles = timing_cycles_get(&start_t, &end_t);
    ns = timing_cycles_to_ns(cycles);

    kat_result_time(c, "AES-128-CBC encrypt KAT",
            st == PSA_SUCCESS && out_len == ct_len && memcmp(out, ct, ct_len) == 0, st, ns, cycles);

    UART_FLUSH_DELAY();
    timing_start();
    start_t = timing_counter_get();
    st = cbc_run(id, false, iv, ct, ct_len, out, sizeof(out), &out_len);
    end_t = timing_counter_get();
    timing_stop();

    cycles = timing_cycles_get(&start_t, &end_t);
    ns = timing_cycles_to_ns(cycles);

    kat_result_time(c, "AES-128-CBC decrypt KAT",
            st == PSA_SUCCESS && out_len == pt_len && memcmp(out, pt, pt_len) == 0, st, ns, cycles);

    psa_destroy_key(id);
}

static void aes_cbc_bulk(struct kat_ctx *c)
{
    static uint8_t plain[BULK_LEN], cipher[BULK_LEN], back[BULK_LEN];
    uint8_t key[16], iv[16];
    psa_key_id_t id = PSA_KEY_ID_NULL;
    size_t n = 0;
    psa_status_t st;
    timing_t start_t, end_t;
    uint64_t total_ns = 0, cycles;

    from_hex(KEY128_HEX, key, sizeof(key));
    from_hex(IV_HEX, iv, sizeof(iv));
    for (size_t i = 0; i < sizeof(plain); i++) {
        plain[i] = (uint8_t)(i * 5U + 1U);
    }

    st = import_aes_key(key, sizeof(key), PSA_ALG_CBC_NO_PADDING, &id);
    if (st != PSA_SUCCESS) {
        kat_result_time(c, "AES-128-CBC 1 KiB round trip", false, st, 0, 0);
        return;
    }

    UART_FLUSH_DELAY();
    timing_start();
    start_t = timing_counter_get();
    st = cbc_run(id, true, iv, plain, sizeof(plain), cipher, sizeof(cipher), &n);
    if (st == PSA_SUCCESS) {
        st = cbc_run(id, false, iv, cipher, n, back, sizeof(back), &n);
    }
    end_t = timing_counter_get();
    timing_stop();

    cycles = timing_cycles_get(&start_t, &end_t);
    total_ns = timing_cycles_to_ns(cycles);

    kat_result_time(c, "AES-128-CBC 1 KiB round trip",
            st == PSA_SUCCESS && n == sizeof(plain) &&
            memcmp(plain, back, sizeof(plain)) == 0 &&
            memcmp(plain, cipher, sizeof(plain)) != 0, st, total_ns, cycles);

    psa_destroy_key(id);
}

static int aes_test(struct kat_ctx *c)
{
    shell_print(c->sh, "\r\nAES (PSA -> TF-M -> AppCrypto):");
    UART_FLUSH_DELAY(); 
    aes_ecb_kat(c, "AES-128-ECB encrypt KAT", KEY128_HEX, ECB128_CT_HEX);
    aes_ecb_kat(c, "AES-256-ECB encrypt KAT", KEY256_HEX, ECB256_CT_HEX);
    aes_cbc_kat(c);
    aes_cbc_bulk(c);
    return 0;
}

static void sha256_check_oneshot(struct kat_ctx *c, const char *name, const uint8_t *msg,
                 size_t len, const char *expect_hex)
{
    uint8_t expect[32], out[32];
    size_t out_len = 0;
    psa_status_t st;
    timing_t start_t, end_t;
    uint64_t cycles, ns;

    from_hex(expect_hex, expect, sizeof(expect));

    UART_FLUSH_DELAY();
    timing_start();
    start_t = timing_counter_get();
    st = psa_hash_compute(PSA_ALG_SHA_256, msg, len, out, sizeof(out), &out_len);
    end_t = timing_counter_get();
    timing_stop();

    cycles = timing_cycles_get(&start_t, &end_t);
    ns = timing_cycles_to_ns(cycles);

    kat_result_time(c, name, st == PSA_SUCCESS && out_len == sizeof(out) &&
            memcmp(out, expect, sizeof(out)) == 0, st, ns, cycles);
}

static void sha256_multipart(struct kat_ctx *c, const uint8_t *msg, size_t len,
                 const char *expect_hex)
{
    static const size_t split[] = {13U, 300U, 1U};
    psa_hash_operation_t op = PSA_HASH_OPERATION_INIT;
    uint8_t expect[32], out[32];
    size_t out_len = 0, off = 0;
    timing_t start_t, end_t;
    uint64_t cycles, ns;

    from_hex(expect_hex, expect, sizeof(expect));

    UART_FLUSH_DELAY();
    timing_start();
    start_t = timing_counter_get();

    psa_status_t st = psa_hash_setup(&op, PSA_ALG_SHA_256);
    for (size_t i = 0; st == PSA_SUCCESS && i < ARRAY_SIZE(split); i++) {
        st = psa_hash_update(&op, msg + off, split[i]);
        off += split[i];
    }
    if (st == PSA_SUCCESS) {
        st = psa_hash_update(&op, msg + off, len - off);
    }
    if (st == PSA_SUCCESS) {
        st = psa_hash_finish(&op, out, sizeof(out), &out_len);
    } else {
        psa_hash_abort(&op);
    }
    
    end_t = timing_counter_get();
    timing_stop();

    cycles = timing_cycles_get(&start_t, &end_t);
    ns = timing_cycles_to_ns(cycles);

    kat_result_time(c, "SHA-256 1000 B in 13/300/1/686 B chunks",
            st == PSA_SUCCESS && out_len == sizeof(out) &&
            memcmp(out, expect, sizeof(out)) == 0, st, ns, cycles);
}

static int sha256_test(struct kat_ctx *c)
{
    static uint8_t msg[1000];

    for (size_t i = 0; i < sizeof(msg); i++) {
        msg[i] = (uint8_t)(i * 7U + 3U);
    }

    shell_print(c->sh, "\r\nSHA-256 (PSA -> TF-M -> AppCrypto):");
    UART_FLUSH_DELAY();
    sha256_check_oneshot(c, "SHA-256 \"\"", (const uint8_t *)"", 0, SHA256_EMPTY_HEX);
    sha256_check_oneshot(c, "SHA-256 \"abc\"", (const uint8_t *)"abc", 3, SHA256_ABC_HEX);
    sha256_check_oneshot(c, "SHA-256 1000 B one-shot", msg, sizeof(msg), SHA256_1000_HEX);
    sha256_multipart(c, msg, sizeof(msg), SHA256_1000_HEX);
    return 0;
}

static int trng_test_psa(struct kat_ctx *c)
{
    static uint8_t a[RNG_LEN], b[RNG_LEN];
    unsigned int ones = 0;
    psa_status_t st;
    timing_t start_t, end_t;
    uint64_t cycles, ns;

    shell_print(c->sh, "\r\nTRNG (psa_generate_random -> TF-M -> AppCrypto TRNG):");
    UART_FLUSH_DELAY();

    timing_start();
    start_t = timing_counter_get();
    st = psa_generate_random(a, sizeof(a));
    end_t = timing_counter_get();
    timing_stop();

    cycles = timing_cycles_get(&start_t, &end_t);
    ns = timing_cycles_to_ns(cycles);

    if (st == PSA_SUCCESS) {
        /* Draw second batch outside timing window */
        st = psa_generate_random(b, sizeof(b));
    }
    
    if (st != PSA_SUCCESS) {
        kat_result_time(c, "psa_generate_random", false, st, ns, cycles);
        return 0;
    }

    for (size_t i = 0; i < sizeof(a); i++) {
        ones += POPCOUNT(a[i]);
    }

    shell_hexdump(c->sh, a, 16);
    kat_result_time(c, "two draws differ", memcmp(a, b, sizeof(a)) != 0, 0, ns, cycles);
    /* 1024 bits, sigma = 16: accept +/- 6 sigma around 512. */
    kat_result_time(c, "monobit sanity", ones > 416U && ones < 608U, (int)ones, ns, cycles);
    return 0;
}

int crypto_test(const struct shell *sh, size_t argc, char **argv)
{
    struct kat_ctx c = {.sh = sh, .pass = 0, .fail = 0};
    const char *what = (argc > 1) ? argv[1] : "all";
    bool all = strcmp(what, "all") == 0;
    psa_status_t st;

    if (!all && strcmp(what, "aes") && strcmp(what, "sha256") && strcmp(what, "trng")) {
        shell_error(sh, "Usage: crypto [aes|sha256|trng|all]");
        return -EINVAL;
    }

    st = psa_crypto_init();
    if (st != PSA_SUCCESS) {
        shell_error(sh, "psa_crypto_init failed: %d", (int)st);
        return -EIO;
    }
    
    timing_init();

    if (IS_ENABLED(CONFIG_SRW1500_TFM_APPCRYPTO_TRACE)) {
        shell_print(sh, "TF-M secure world prints \"[appcrypto] ...\" for each engine operation");
    }

    if (all || strcmp(what, "aes") == 0) {
        aes_test(&c);
    }
    if (all || strcmp(what, "sha256") == 0) {
        sha256_test(&c);
    }
    if (all || strcmp(what, "trng") == 0) {
        trng_test_psa(&c);
    }

    shell_print(sh, "\r\ncrypto_test: %u passed, %u failed", c.pass, c.fail);
    return c.fail ? -EIO : 0;
}