
"""Build the standalone mobile medicine plugin from the owner's dumps."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

PROJECT = Path(__file__).resolve().parent
ROOT = PROJECT.parents[1]
SHARED = PROJECT.with_name("rise_charge_blade")
NRO_SUPPORT = PROJECT.with_name("native_mod_menu")
sys.path[:0] = [str(SHARED), str(NRO_SUPPORT)]
from nro import convert
from build_motions import MotionList, Pak, RISE_PAK, convert as motion
from build_medicine_pose import write_medicine_pose


def write_sword_arm(output):
    # Only the four sword-side rotations from the normal SnS carry loop.
    pak = Pak(RISE_PAK)
    try:
        clip = motion(MotionList(pak.data(46857)), 4, fps=60)
    finally:
        pak.f.close()
    arm = clip["tracks"][7:11]
    if (not clip["name"].startswith("plw_ShortSword_100_004") or
            [(t["bone"], t["usage"]) for t in arm] != [(i, 0) for i in range(5, 9)]):
        raise ValueError("Unexpected SnS carry layout")
    with output.open("w", encoding="ascii") as f:
        f.write("static const Vec sword_arm[][4] = {\n")
        for row in zip(*(t["values"] for t in arm), strict=True):
            f.write("{" + ",".join("{{" + ",".join(f"{x:.9e}f" for x in q) + "}}" for q in row) + "},\n")
        f.write("};\n")


def build(output):
    compiler = os.environ.get("ARM_CC") or shutil.which("arm-none-eabi-gcc")
    if not compiler:
        compiler = next((ROOT / ".tools/arm-embedded-gcc").glob("*/bin/arm-none-eabi-gcc.exe"), None)
    if not compiler:
        raise FileNotFoundError("Set ARM_CC or load the MHGU development environment")

    output.mkdir(parents=True, exist_ok=True)
    write_medicine_pose(output / "medicine_pose_data.h")
    write_sword_arm(output / "sword_arm.h")
    support = NRO_SUPPORT / "src"
    elf = output / "rise_mobile_medicine.elf"
    subprocess.run([
        str(compiler), "-std=c11", "-mcpu=cortex-a57", "-marm", "-mfpu=neon", "-mfloat-abi=softfp",
        "-O2", "-fPIC", "-ffreestanding", "-fno-builtin", "-fno-stack-protector",
        "-fno-unwind-tables", "-fno-asynchronous-unwind-tables", "-fvisibility=hidden",
        "-nostdlib", "-shared", "-Wall", "-Wextra", "-Werror", "-Wno-unused-function",
        "-I", str(output), "-I", str(SHARED),
        str(PROJECT / "mobile_medicine.c"), str(support / "nro_start.S"),
        "-Wl,-T," + str(support / "nro.ld"), "-Wl,--hash-style=both",
        "-Wl,--version-script=" + str(SHARED / "exports.map"),
        "-Wl,--build-id=none", "-Wl,-z,noexecstack", "-Wl,-init,init,-fini,fini",
        "-o", str(elf),
    ], check=True)
    plugin = output / "romfs/nativeNX/plugins/rise_mobile_medicine.nro"
    plugin.parent.mkdir(parents=True, exist_ok=True)
    plugin.write_bytes(convert(elf.read_bytes()))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=ROOT / "02_build/latest/rise_mobile_medicine")
    build(parser.parse_args().output.resolve())

