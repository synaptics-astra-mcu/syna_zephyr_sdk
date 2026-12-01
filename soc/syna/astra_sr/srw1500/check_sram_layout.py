#!/usr/bin/env python3
# Copyright (c) 2026, Synaptics Incorporated. All rights reserved.
# SPDX-License-Identifier: Apache-2.0
"""Post-build SRAM layout check for the SRW1500 SRAM-only boot chain.

Secure (0x32xxxxxx) and Non-Secure (0x22xxxxxx) SRAM aliases are normalised to
physical SRAM offsets before any overlap test.
"""
import argparse
import os
import re
import subprocess
import sys

SRAM_ALIAS = (0x22000000, 0x32000000)
SRAM_SIZE = 0x100000
DTCM_ALIASES = (0x20000000, 0x30000000)
DTCM_SIZE = 0x20000
ITCM_ALIASES = (0x00000000, 0x10000000)
ITCM_SIZE = 0x20000
TFM_ITCM_CODE_SIZE = 0x10000
NS_ITCM_OFFSET = 0x10000  # Non-Secure ITCM starts at this physical offset
NS_ITCM_SIZE = 0x10000    # Non-Secure ITCM is 64 KB
SECURE_DTCM_SIZE = 0x10000

BL2_CODE = (0xF2000, 0x100000)          # physical SRAM offsets: 0x320F2000..0x32100000
SLOT = (0x10000, 0xB0000)               # upload slot, executes in place
HEAP = (0xD0000, 0xF0000)               # BL2 temp heap / Zephyr NS heap


def segments(readelf, elf):
    out = subprocess.check_output([readelf, "-lW", elf], text=True)
    segs = []
    for line in out.splitlines():
        m = re.match(r"\s*LOAD\s+0x\w+\s+(0x\w+)\s+(0x\w+)\s+(0x\w+)\s+(0x\w+)", line)
        if m:
            v, p, fsz, msz = (int(x, 16) for x in m.groups())
            segs.append((v, p, fsz, msz))
    return segs


def region(addr):
    """Return (space, offset) with SRAM aliases normalised."""
    for base in SRAM_ALIAS:
        if base <= addr < base + SRAM_SIZE:
            return "sram", addr - base
    for base in DTCM_ALIASES:
        if base <= addr < base + DTCM_SIZE:
            return "dtcm", addr - base
    for base in ITCM_ALIASES:
        if base <= addr < base + ITCM_SIZE:
            return "itcm", addr - base
    return None, addr


def overlap(a, b):
    return a[0] < b[1] and b[0] < a[1]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--readelf", required=True)
    ap.add_argument("--bl2", required=True)
    ap.add_argument("--tfm", required=True)
    ap.add_argument("--zephyr", required=True)
    ap.add_argument("--image", required=True, help="signed TF-M S + Zephyr NS image")
    a = ap.parse_args()
    errs = []

    def run_ranges(elf, name):
        r = []
        for v, p, fsz, msz in segments(a.readelf, elf):
            if msz == 0:
                continue
            sp, off = region(v)
            # The flash simulator reserves the exact slot as NOLOAD; it is
            # upload storage, not bootloader-private runtime memory.
            if name == "BL2" and sp == "sram" and (off, off + msz) == SLOT and fsz == 0:
                continue
            limit = {"sram": SRAM_SIZE, "dtcm": DTCM_SIZE, "itcm": ITCM_SIZE}.get(sp, 0)
            if sp is None or off + msz > limit:
                errs.append(f"{name}: segment 0x{v:08x}+0x{msz:x} outside known memory")
                continue
            if name == "TF-M S" and sp == "itcm" and off + msz > TFM_ITCM_CODE_SIZE:
                errs.append(f"TF-M S: segment 0x{v:08x}+0x{msz:x} exceeds its Secure ITCM code window")
            if name == "Zephyr NS" and sp == "itcm":
                # NS ITCM is allowed only in the second 64 KB (0x10000-0x1FFFF physical)
                # Check if virtual address is in NS alias range (0x10000000-0x1000FFFF)
                if off < NS_ITCM_OFFSET or off + msz > ITCM_SIZE:
                    errs.append(f"Zephyr NS: segment 0x{v:08x}+0x{msz:x} outside NS ITCM region (0x{NS_ITCM_OFFSET:05x}-0x{ITCM_SIZE:05x})")
                # Zephyr NS runs from the Non-Secure alias (itcm_ns at 0x00010000);
                # 0x10000000+ is the Secure alias.
                if v >= ITCM_ALIASES[1]:
                    errs.append(f"Zephyr NS: segment 0x{v:08x} uses the Secure ITCM alias, must use NS alias (0x00010000+)")
            if sp == "dtcm":
                if name in ("BL2", "TF-M S") and off + msz > SECURE_DTCM_SIZE:
                    errs.append(f"{name}: segment 0x{v:08x}+0x{msz:x} exceeds Secure DTCM half")
                if name == "Zephyr NS" and off < SECURE_DTCM_SIZE:
                    errs.append(f"Zephyr NS: segment 0x{v:08x} overlaps Secure DTCM half")
            if name == "BL2" and fsz:
                load_space, load_off = region(p)
                if (load_space != "sram" or load_off < BL2_CODE[0] or
                        load_off + fsz > BL2_CODE[1]):
                    errs.append(f"BL2 load segment 0x{p:08x}+0x{fsz:x} exceeds code region")
            r.append((sp, off, off + msz, v))
        return r

    bl2 = run_ranges(a.bl2, "BL2")
    tfm = run_ranges(a.tfm, "TF-M S")
    zep = run_ranges(a.zephyr, "Zephyr NS")

    for sp, lo, hi, v in bl2:
        if sp == "sram" and (lo < BL2_CODE[0] or hi > BL2_CODE[1]):
            errs.append(f"BL2 code 0x{v:08x} exceeds BL2 region 0x{BL2_CODE[1]:x}")
    for name, rs in (("TF-M S", tfm), ("Zephyr NS", zep)):
        for sp, lo, hi, v in rs:
            if sp == "sram" and overlap((lo, hi), BL2_CODE):
                errs.append(f"{name} segment 0x{v:08x} overlaps BL2 code")
    # Secure vs Non-Secure runtime ranges must not overlap physically.
    for s in (r for r in tfm if r[0] in ("sram", "itcm", "dtcm")):
        for n in (r for r in zep if r[0] in ("sram", "itcm", "dtcm")):
            if s[0] == n[0] and overlap(s[1:3], n[1:3]):
                errs.append(f"TF-M S 0x{s[3]:08x} overlaps Zephyr NS 0x{n[3]:08x} physically")

    size = os.path.getsize(a.image)
    slot_size = SLOT[1] - SLOT[0]
    if size > slot_size:
        errs.append(f"signed image {size} B exceeds slot {slot_size} B")
    if SLOT[1] > HEAP[0] or overlap(SLOT, BL2_CODE):
        errs.append("slot overlaps BL2 code or heap")

    print(f"signed image {size} B, slot {slot_size} B, free {slot_size - size} B")
    if errs:
        for e in errs:
            print("LAYOUT ERROR:", e, file=sys.stderr)
        return 1
    print("SRAM layout check passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
