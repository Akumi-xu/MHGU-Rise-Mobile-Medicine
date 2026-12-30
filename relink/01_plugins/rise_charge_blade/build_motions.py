"""Shared motion reader used by the standalone item driver."""
from pathlib import Path
import sys

PROJECT = Path(__file__).resolve().parent
ROOT = PROJECT.parents[1]
sys.path[:0] = [
    str(ROOT / "06_tools"),
    str(ROOT / "01_plugins/hbg_mobile_repair/hbg_mobile_shot"),
]
from build_animation_bank import convert
from mhrs_pak import Pak
from rise_motion import MotionList


RISE_PAK = ROOT / "04_assets/MHRS_dump/0100559011740000/romfs/re_chunk_000.pak.patch_001.pak"


MEDICINE_POSE_SLOT = 310
