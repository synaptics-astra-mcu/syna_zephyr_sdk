#!/usr/bin/env python3
"""FW update tool using the Host API client method (CLIENT_START/WRITE/END)."""

from __future__ import annotations

import argparse
import struct
import sys
import time
from pathlib import Path

from host_api_common import (
    add_serial_args,
    build_request,
    exchange,
    expect_header,
    open_port,
    parse_u32,
    print_exchange,
    reopen_after_reset,
)


SERVICE_FW_UPDATE = 0x0B

FW_UPDATE_OPCODE_CLIENT_START = 0x0F
FW_UPDATE_OPCODE_CLIENT_WRITE = 0x10
FW_UPDATE_OPCODE_CLIENT_END = 0x11
FW_UPDATE_OPCODE_CLIENT_GET_APP_VER = 0x12

FW_UPDATE_OPCODE_ACCEPT = 0x07
FW_UPDATE_OPCODE_CLEAN = 0x09
FW_UPDATE_OPCODE_GET_STATE = 0x0B
FW_UPDATE_OPCODE_GET_COMPONENT_STATE = 0x0C

FW_UPDATE_RC_OK = 0
FW_UPDATE_STATE_READY = 0
FW_UPDATE_STATE_TRIAL = 4
FW_UPDATE_STATE_UPDATED = 7

FW_UPDATE_IMG_TYPE_LAST = 4

FW_UPD_CLIENT_PAGE_SIZE = 256
FW_UPDATE_HDR_MAGIC = 0x46696C65  # ASCII "File"
FW_UPDATE_HDR_VERSION = 1
MAX_IMAGES = 4

SERVICE_FLASH_AUX = 0x03
FLASH_AUX_OPCODE_START = 0x01
FLASH_AUX_OPCODE_READ_PAGE = 0x06
FLASH_AUX_PAGE_SIZE = 256

# Image descriptor: img_type(u32) + img_size(u32) + img_enabled(u32) + img_offset(u32)
IMG_DESC_FMT = "<IIII"
IMG_DESC_SIZE = struct.calcsize(IMG_DESC_FMT)

# Header: magic(u32) + ver(u32) + num_images(u32)
HDR_PREFIX_FMT = "<III"
HDR_PREFIX_SIZE = struct.calcsize(HDR_PREFIX_FMT)

# Full header size including all 4 image descriptor slots
FULL_HDR_SIZE = HDR_PREFIX_SIZE + MAX_IMAGES * IMG_DESC_SIZE


def run_rc_command(port, args: argparse.Namespace, label: str, opcode: int, payload: bytes = b"") -> int:
    request = build_request(SERVICE_FW_UPDATE, opcode, payload)
    header, resp_payload = exchange(port, request)
    print_exchange(label, request, header, resp_payload, verbose=args.verbose)
    expect_header(header, SERVICE_FW_UPDATE, opcode, 4)
    if len(resp_payload) != 4:
        raise ValueError(f"{label}: expected 4-byte RC payload, got {len(resp_payload)}")

    rc = int.from_bytes(resp_payload, "little")
    if args.verbose:
        print(f"  RC      : 0x{rc:08x}")
    if rc != FW_UPDATE_RC_OK:
        raise ValueError(f"{label}: FW update RC is 0x{rc:08x}")
    return rc


def run_client_get_app_ver(port, args: argparse.Namespace) -> int:
    request = build_request(SERVICE_FW_UPDATE, FW_UPDATE_OPCODE_CLIENT_GET_APP_VER)
    header, payload = exchange(port, request)
    print_exchange("CLIENT_GET_APP_VER", request, header, payload, verbose=args.verbose)
    expect_header(header, SERVICE_FW_UPDATE, FW_UPDATE_OPCODE_CLIENT_GET_APP_VER, 4)
    ver = int.from_bytes(payload, "little")
    major = (ver >> 16) & 0xFF
    minor = (ver >> 8) & 0xFF
    rev = ver & 0xFF
    print(f"  App Ver : {major}.{minor}.{rev} (0x{ver:08x})")
    return ver


def build_client_header(images: list[dict]) -> bytes:
    """Build the fw update client header (first page sent via CLIENT_WRITE).

    Each image dict has keys: type (int), size (int), offset (int), enabled (bool).
    """
    if len(images) > MAX_IMAGES:
        raise ValueError(f"too many images: {len(images)}, max {MAX_IMAGES}")

    hdr = struct.pack(HDR_PREFIX_FMT, FW_UPDATE_HDR_MAGIC, FW_UPDATE_HDR_VERSION, len(images))

    for i in range(MAX_IMAGES):
        if i < len(images):
            img = images[i]
            hdr += struct.pack(
                IMG_DESC_FMT,
                img["type"],
                img["size"],
                1 if img.get("enabled", True) else 0,
                img["offset"],
            )
        else:
            hdr += struct.pack(IMG_DESC_FMT, 0, 0, 0, 0)

    return hdr


def load_image(path: Path) -> bytes:
    if not path.is_file():
        raise FileNotFoundError(f"image file not found: {path}")
    data = path.read_bytes()
    if not data:
        raise ValueError(f"image file is empty: {path}")
    return data


IMAGE_TYPE_NAMES = {0: "SPK", 1: "APBL", 2: "SDK", 3: "MODEL"}


def parse_client_header(blob: bytes) -> tuple[int, int, list[dict]]:
    """Parse the client header and return (ver, num_images, image_descriptors)."""
    if len(blob) < FULL_HDR_SIZE:
        raise ValueError(
            f"blob too small ({len(blob)} bytes); minimum header size is {FULL_HDR_SIZE}"
        )
    magic, ver, num_images = struct.unpack_from(HDR_PREFIX_FMT, blob, 0)
    if magic != FW_UPDATE_HDR_MAGIC:
        raise ValueError(
            f"invalid magic 0x{magic:08x}; expected 0x{FW_UPDATE_HDR_MAGIC:08x}"
        )
    if num_images > MAX_IMAGES:
        raise ValueError(f"header declares {num_images} images; max is {MAX_IMAGES}")

    images = []
    for i in range(num_images):
        off = HDR_PREFIX_SIZE + i * IMG_DESC_SIZE
        img_type, img_size, img_enabled, img_offset = struct.unpack_from(IMG_DESC_FMT, blob, off)
        images.append({
            "type": img_type,
            "size": img_size,
            "enabled": img_enabled != 0,
            "offset": img_offset,
        })
    return ver, num_images, images


def print_blob_manifest(ver: int, images: list[dict]) -> None:
    """Print the image manifest from a parsed client header."""
    print(f"Header ver   : {ver}")
    print(f"Num images   : {len(images)}")
    for i, img in enumerate(images):
        name = IMAGE_TYPE_NAMES.get(img["type"], f"?{img['type']}")
        status = "ENABLED" if img["enabled"] else "disabled"
        if img["enabled"]:
            print(f"  [{i}] {name}  size={img['size']}  offset=0x{img['offset']:08x}  {status}")
        else:
            print(f"  [{i}] {name}  {status}")


def repack_prebuilt_blob(path: Path) -> tuple[bytes, int, list[dict]]:
    """Load a pre-built blob, parse its header, extract enabled images, and
    rebuild a page-aligned stream suitable for CLIENT_WRITE.

    Pre-built blobs (e.g. SDK_secured.bin) store image data at the offset
    specified in img_offset, which is typically right after the 76-byte header
    (e.g. 0x50) — NOT page-aligned to 256 bytes.  The device discards the
    entire first 256-byte page after parsing the header, so we must repack:
      page 0: header (padded to 256)
      page 1+: concatenated enabled image data (padded to 256)
    """
    raw = load_image(path)
    ver, _, images = parse_client_header(raw)

    enabled = [img for img in images if img["enabled"]]
    if not enabled:
        raise ValueError("no enabled images found in the pre-built blob")

    # Extract each enabled image's data using its offset and size
    extracted: list[bytes] = []
    for img in enabled:
        start = img["offset"]
        end = start + img["size"]
        if end > len(raw):
            name = IMAGE_TYPE_NAMES.get(img["type"], str(img["type"]))
            raise ValueError(
                f"image {name}: data range 0x{start:08x}..0x{end:08x} "
                f"exceeds file size {len(raw)}"
            )
        extracted.append(raw[start:end])

    # Rebuild header with page-aligned offsets
    repacked_images: list[dict] = []
    current_offset = FW_UPD_CLIENT_PAGE_SIZE
    for img, data in zip(enabled, extracted):
        repacked_images.append({
            "type": img["type"],
            "size": len(data),
            "offset": current_offset,
            "enabled": True,
        })
        # Align each image to page boundary so no cross-image pages
        aligned_size = len(data)
        aligned_size += (FW_UPD_CLIENT_PAGE_SIZE - (aligned_size % FW_UPD_CLIENT_PAGE_SIZE)) % FW_UPD_CLIENT_PAGE_SIZE
        current_offset += aligned_size

    header_page = build_client_header(repacked_images)
    header_page += b"\x00" * (FW_UPD_CLIENT_PAGE_SIZE - len(header_page))

    # Pad each image individually to page boundary
    page_aligned_parts: list[bytes] = []
    for data in extracted:
        pad_len = (FW_UPD_CLIENT_PAGE_SIZE - (len(data) % FW_UPD_CLIENT_PAGE_SIZE)) % FW_UPD_CLIENT_PAGE_SIZE
        page_aligned_parts.append(data + b"\xFF" * pad_len)
    payload = b"".join(page_aligned_parts)

    return header_page + payload, ver, repacked_images


def build_blob_from_images(image_specs: list[str]) -> tuple[bytes, list[dict]]:
    """Build a complete client blob (header + image data) from --image specs."""
    image_files: list[tuple[int, Path]] = []
    for spec in image_specs:
        parts = spec.split(":", 1)
        if len(parts) != 2:
            raise ValueError(
                f"invalid --image spec '{spec}'; expected TYPE_ID:PATH  "
                f"(e.g. 0:spk.bin or 2:sdk.bin)"
            )
        img_type = int(parts[0], 0)
        img_path = Path(parts[1])
        image_files.append((img_type, img_path))

    image_data: list[tuple[int, bytes]] = []
    for img_type, img_path in image_files:
        data = load_image(img_path)
        image_data.append((img_type, data))

    images: list[dict] = []
    current_offset = FW_UPD_CLIENT_PAGE_SIZE
    for img_type, data in image_data:
        images.append({
            "type": img_type,
            "size": len(data),
            "offset": current_offset,
            "enabled": True,
        })
        aligned_size = len(data)
        aligned_size += (FW_UPD_CLIENT_PAGE_SIZE - (aligned_size % FW_UPD_CLIENT_PAGE_SIZE)) % FW_UPD_CLIENT_PAGE_SIZE
        current_offset += aligned_size

    header_page = build_client_header(images)
    header_page += b"\x00" * (FW_UPD_CLIENT_PAGE_SIZE - len(header_page))

    page_aligned_parts: list[bytes] = []
    for _, data in image_data:
        pad_len = (FW_UPD_CLIENT_PAGE_SIZE - (len(data) % FW_UPD_CLIENT_PAGE_SIZE)) % FW_UPD_CLIENT_PAGE_SIZE
        page_aligned_parts.append(data + b"\xFF" * pad_len)
    payload_blob = b"".join(page_aligned_parts)

    return header_page + payload_blob, images


def run_get_state(port, args: argparse.Namespace) -> int:
    request = build_request(SERVICE_FW_UPDATE, FW_UPDATE_OPCODE_GET_STATE)
    header, payload = exchange(port, request)
    print_exchange("GET_STATE", request, header, payload, verbose=args.verbose)
    expect_header(header, SERVICE_FW_UPDATE, FW_UPDATE_OPCODE_GET_STATE, 4)
    return int.from_bytes(payload, "little")


def run_get_component_state(port, args: argparse.Namespace, image_id: int) -> int:
    request = build_request(
        SERVICE_FW_UPDATE,
        FW_UPDATE_OPCODE_GET_COMPONENT_STATE,
        image_id.to_bytes(4, "little"),
    )
    header, payload = exchange(port, request)
    print_exchange("GET_COMPONENT_STATE", request, header, payload, verbose=args.verbose)
    expect_header(header, SERVICE_FW_UPDATE, FW_UPDATE_OPCODE_GET_COMPONENT_STATE, 4)
    return int.from_bytes(payload, "little")


def run_clean(args: argparse.Namespace) -> None:
    with open_port(args) as port:
        state = run_get_state(port, args)
        print(f"Global state : {state}")

        any_trial = False
        for img_id in range(FW_UPDATE_IMG_TYPE_LAST):
            cs = run_get_component_state(port, args, img_id)
            name = IMAGE_TYPE_NAMES.get(img_id, str(img_id))
            print(f"  {name} component state : {cs}")
            if cs == FW_UPDATE_STATE_TRIAL:
                any_trial = True

        if state == FW_UPDATE_STATE_TRIAL or any_trial:
            print("Accepting trial image before clean...")
            run_rc_command(port, args, "ACCEPT", FW_UPDATE_OPCODE_ACCEPT)
            state = run_get_state(port, args)
            print(f"Global state after ACCEPT : {state}")

        if state != FW_UPDATE_STATE_READY:
            for img_id in range(FW_UPDATE_IMG_TYPE_LAST):
                cs = run_get_component_state(port, args, img_id)
                if cs != FW_UPDATE_STATE_READY:
                    print(f"Cleaning component {IMAGE_TYPE_NAMES.get(img_id, str(img_id))}...")
                    run_rc_command(
                        port, args, f"CLEAN[{img_id}]",
                        FW_UPDATE_OPCODE_CLEAN,
                        img_id.to_bytes(4, "little"),
                    )

        final = run_get_state(port, args)
        if final != FW_UPDATE_STATE_READY:
            raise ValueError(f"expected READY after clean, got {final}")
        print("PASS: all components READY")


def run_query(args: argparse.Namespace) -> None:
    with open_port(args) as port:
        run_client_get_app_ver(port, args)
        state = run_get_state(port, args)
        print(f"Global state : {state}")
        for img_id in range(FW_UPDATE_IMG_TYPE_LAST):
            name = IMAGE_TYPE_NAMES.get(img_id, str(img_id))
            print(f"  {name} component state : {run_get_component_state(port, args, img_id)}")


def stream_blob(port, args: argparse.Namespace, full_blob: bytes, ver: int, images: list[dict]) -> None:
    """Send CLIENT_START, stream all pages via CLIENT_WRITE, then CLIENT_END."""
    total_pages = len(full_blob) // FW_UPD_CLIENT_PAGE_SIZE

    print_blob_manifest(ver, images)
    print(f"Total pages  : {total_pages}")
    print(f"Total bytes  : {len(full_blob)}")

    run_client_get_app_ver(port, args)

    print("Sending CLIENT_START...")
    run_rc_command(port, args, "CLIENT_START", FW_UPDATE_OPCODE_CLIENT_START)

    flash_start = time.time()
    print("Streaming pages via CLIENT_WRITE...")
    for page_idx in range(total_pages):
        offset = page_idx * FW_UPD_CLIENT_PAGE_SIZE
        page = full_blob[offset:offset + FW_UPD_CLIENT_PAGE_SIZE]

        percent = ((page_idx + 1) * 100.0) / total_pages
        if page_idx == 0 or (page_idx + 1) == total_pages or (page_idx % 16 == 0):
            print(f"[{percent:3.0f}%] page {page_idx + 1}/{total_pages}")

        run_rc_command(port, args, f"CLIENT_WRITE[{page_idx + 1}]", FW_UPDATE_OPCODE_CLIENT_WRITE, page)

    elapsed = time.time() - flash_start
    print(f"All pages written in {elapsed:.1f}s")

    print("Sending CLIENT_END (install + auto-reset)...")
    run_rc_command(port, args, "CLIENT_END", FW_UPDATE_OPCODE_CLIENT_END)
    print("CLIENT_END accepted; device will reset")


def run_flash(args: argparse.Namespace) -> None:
    if args.bin_file:
        print(f"Loading pre-built blob: {args.bin_file}")
        full_blob, ver, images = repack_prebuilt_blob(Path(args.bin_file))
    else:
        print("Building client blob from individual images...")
        full_blob, images = build_blob_from_images(args.image)
        ver = FW_UPDATE_HDR_VERSION

    port = open_port(args)
    try:
        stream_blob(port, args, full_blob, ver, images)
    finally:
        port.close()

    if args.reconnect:
        print("Waiting for device to come back after reset...")
        with reopen_after_reset(args) as port:
            run_client_get_app_ver(port, args)
        print("PASS: device reconnected after client FW update")
    else:
        print("PASS: client FW update completed; device is resetting")


def run_flash_aux_rc_command(port, args: argparse.Namespace, label: str, opcode: int, payload: bytes = b"") -> int:
    request = build_request(SERVICE_FLASH_AUX, opcode, payload)
    header, resp_payload = exchange(port, request)
    print_exchange(label, request, header, resp_payload, verbose=args.verbose)
    expect_header(header, SERVICE_FLASH_AUX, opcode, 4)
    rc = int.from_bytes(resp_payload[:4], "little")
    if rc != 0:
        raise ValueError(f"{label}: flash aux RC is 0x{rc:08x}")
    return rc


def run_read_flash(args: argparse.Namespace) -> None:
    address = args.read_flash
    length = args.read_length
    out_path = Path(args.read_output) if args.read_output else None

    total_pages = (length + FLASH_AUX_PAGE_SIZE - 1) // FLASH_AUX_PAGE_SIZE
    print(f"Reading {length} bytes ({total_pages} pages) from flash @ 0x{address:08x}")

    with open_port(args) as port:
        run_flash_aux_rc_command(port, args, "FLASH_AUX_START", FLASH_AUX_OPCODE_START)

        data = bytearray()
        for page_idx in range(total_pages):
            page_addr = address + page_idx * FLASH_AUX_PAGE_SIZE
            request = build_request(
                SERVICE_FLASH_AUX,
                FLASH_AUX_OPCODE_READ_PAGE,
                page_addr.to_bytes(4, "little"),
            )
            header, payload = exchange(port, request)
            print_exchange(
                f"READ_PAGE[{page_idx + 1}]", request, header, payload, verbose=args.verbose,
            )
            expect_header(header, SERVICE_FLASH_AUX, FLASH_AUX_OPCODE_READ_PAGE, FLASH_AUX_PAGE_SIZE)
            data.extend(payload[:FLASH_AUX_PAGE_SIZE])

            if page_idx == 0 or (page_idx + 1) == total_pages or (page_idx % 16 == 0):
                percent = ((page_idx + 1) * 100.0) / total_pages
                print(f"[{percent:3.0f}%] page {page_idx + 1}/{total_pages} @ 0x{page_addr:08x}")

        data = bytes(data[:length])

    if out_path:
        out_path.write_bytes(data)
        print(f"Saved {len(data)} bytes to {out_path}")
    else:
        for off in range(0, len(data), 16):
            hex_str = " ".join(f"{b:02x}" for b in data[off:off + 16])
            ascii_str = "".join(chr(b) if 0x20 <= b < 0x7F else "." for b in data[off:off + 16])
            print(f"  {address + off:08x}  {hex_str:<48s}  |{ascii_str}|")

    print(f"PASS: read {len(data)} bytes from flash @ 0x{address:08x}")


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description="Host API FW update tool using the client (streamed) method"
    )
    add_serial_args(parser, timeout_default=30.0, include_reconnect_timeout=True)

    group = parser.add_mutually_exclusive_group()
    group.add_argument(
        "--bin-file",
        help="Path to a pre-built client blob (header + image data already assembled)",
    )
    group.add_argument("--query", action="store_true", help="Query the app version and exit")

    parser.add_argument(
        "--image",
        action="append",
        metavar="TYPE_ID:PATH",
        help="Build the blob from individual images: TYPE_ID:PATH (e.g. 2:sdk.bin). "
             "Can be repeated. TYPE_ID: 0=SPK, 1=APBL, 2=SDK, 3=MODEL. "
             "Mutually exclusive with --bin-file.",
    )
    parser.add_argument(
        "--clean",
        action="store_true",
        help="Accept (if TRIAL) and clean all components back to READY",
    )
    parser.add_argument(
        "--read-flash",
        type=parse_u32,
        metavar="ADDRESS",
        help="Read flash data starting at ADDRESS (hex or decimal) via flash aux service",
    )
    parser.add_argument(
        "--read-length",
        type=parse_u32,
        default=256,
        help="Number of bytes to read (default 256)",
    )
    parser.add_argument(
        "--read-output",
        metavar="FILE",
        help="Save read data to FILE instead of hex-dumping to stdout",
    )
    parser.add_argument(
        "--no-reconnect",
        dest="reconnect",
        action="store_false",
        help="Do not wait for the device to come back after reset",
    )
    parser.add_argument("--verbose", action="store_true", help="Show packet TX/header/payload dumps")
    parser.set_defaults(reconnect=True)
    return parser


def main() -> int:
    parser = build_parser()
    args = parser.parse_args()

    try:
        if args.query:
            run_query(args)
        elif args.clean:
            run_clean(args)
        elif args.read_flash is not None:
            run_read_flash(args)
        elif args.bin_file:
            if args.image:
                raise ValueError("--bin-file and --image are mutually exclusive")
            run_flash(args)
        elif args.image:
            run_flash(args)
        else:
            raise ValueError(
                "choose an action: --query, --clean, --read-flash, --bin-file, or --image"
            )
        return 0
    except Exception as exc:  # pylint: disable=broad-except
        print(f"ERROR: {exc}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
