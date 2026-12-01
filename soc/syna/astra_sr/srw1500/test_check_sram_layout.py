# SPDX-License-Identifier: Apache-2.0

import contextlib
import io
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import check_sram_layout as layout


class LayoutTests(unittest.TestCase):
    def check(self, boot_segments, image_size=598356, secure=None, nonsecure=None):
        segments = {
            "boot": boot_segments,
            "secure": secure or [(0x32010400, 0x32010400, 0x100, 0x100)],
            "nonsecure": nonsecure or [(0x22060400, 0x22060400, 0x100, 0x100)],
        }
        with tempfile.TemporaryDirectory() as directory:
            image = Path(directory) / "signed.bin"
            with image.open("wb") as stream:
                stream.truncate(image_size)
            args = ["check", "--readelf", "readelf", "--bl2", "boot",
                    "--tfm", "secure", "--zephyr", "nonsecure", "--image", str(image)]
            with patch("sys.argv", args), \
                 patch.object(layout, "segments", side_effect=lambda _, elf: segments[elf]), \
                 contextlib.redirect_stdout(io.StringIO()), \
                 contextlib.redirect_stderr(io.StringIO()):
                return layout.main()

    def test_exact_noload_slot_reservation(self):
        self.assertEqual(self.check([
            (0x320f2000, 0x320f2000, 0xa000, 0xa000),
            (0x30000000, 0x320fc000, 0x100, 0x100),
            (0x32010000, 0x32010000, 0, 0xa0000),
        ]), 0)

    def test_initialised_slot_is_not_bootloader_memory(self):
        self.assertEqual(self.check([(0x32010000, 0x32010000, 1, 0xa0000)]), 1)

    def test_different_noload_reservation_rejected(self):
        self.assertEqual(self.check([(0x32010000, 0x32010000, 0, 0xb0000)]), 1)

    def test_dtcm_load_image_must_be_inside_boot_region(self):
        self.assertEqual(self.check([(0x30000000, 0x32010000, 0x100, 0x100)]), 1)

    def test_oversized_signed_image(self):
        self.assertEqual(self.check([], image_size=0xa0001), 1)

    def test_secure_nonsecure_alias_overlap(self):
        self.assertEqual(self.check([], nonsecure=[
            (0x22010400, 0x22010400, 0x100, 0x100),
        ]), 1)

    def test_segment_crossing_sram_end(self):
        self.assertEqual(self.check([], secure=[
            (0x320fff00, 0x320fff00, 0x200, 0x200),
        ]), 1)

    def test_application_cannot_use_dtcm(self):
        self.assertEqual(self.check([], nonsecure=[
            (0x30000000, 0x30000000, 0x100, 0x100),
        ]), 1)

    def test_application_can_use_nonsecure_dtcm_half(self):
        self.assertEqual(self.check([], nonsecure=[
            (0x20010000, 0x20010000, 0x100, 0x100),
        ]), 0)

    def test_application_can_use_nonsecure_itcm_half(self):
        self.assertEqual(self.check([], nonsecure=[
            (0x00010000, 0x00010000, 0x100, 0x100),
        ]), 0)

    def test_application_cannot_use_secure_itcm_alias(self):
        self.assertEqual(self.check([], nonsecure=[
            (0x10010000, 0x10010000, 0x100, 0x100),
        ]), 1)

    def test_application_cannot_use_secure_itcm_half(self):
        self.assertEqual(self.check([], nonsecure=[
            (0x00000000, 0x00000000, 0x100, 0x100),
        ]), 1)

    def test_application_cannot_use_secure_dtcm_half(self):
        self.assertEqual(self.check([], nonsecure=[
            (0x20000000, 0x20000000, 0x100, 0x100),
        ]), 1)

    def test_tfm_code_can_use_secure_itcm_window(self):
        self.assertEqual(self.check([], secure=[
            (0x10000000, 0x10000000, 0x100, 0x100),
        ]), 0)

    def test_tfm_code_cannot_exceed_secure_itcm_window(self):
        self.assertEqual(self.check([], secure=[
            (0x10000000, 0x10000000, 0x10000, 0x10001),
        ]), 1)


if __name__ == "__main__":
    unittest.main()
