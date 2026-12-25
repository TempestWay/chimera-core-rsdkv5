"""Create independent Chimera projects from local Steam manifest folders."""
from argparse import ArgumentParser
from pathlib import Path
import json
import subprocess
import zlib

PACKS = {
    "20170829": ("8730961330600092468", 0xC8CBB1B0),
    "20170830": ("4586700242215819845", 0xA960FAFB),
    "20170906": ("2423105704892348622", 0xB13234C2),
    "20170925": ("3856100003260477365", 0xD6392383),
    "20180717": ("1422308210609141148", 0x060CECC3),
    "20180718": ("5356543651121673626", 0x060CECC3),
    "20190312": ("8440811224789314446", 0x2287228D),
}


def main():
    parser = ArgumentParser(description=__doc__)
    for name in ("runner", "core", "steam", "output"):
        parser.add_argument(name, type=Path)
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    for date, (manifest, expected) in PACKS.items():
        firmware = args.steam / manifest / "Data.rsdk"
        project = args.output / f"Sonic Mania {date[:4]}-{date[4:6]}-{date[6:]}.chimeraProject"
        if not firmware.is_file() or project.exists():
            print("Skipped", project)
            continue
        crc = 0
        with firmware.open("rb") as stream:
            for chunk in iter(lambda: stream.read(1024 * 1024), b""):
                crc = zlib.crc32(chunk, crc)
        if crc != expected:
            raise ValueError(f"Unexpected Data.rsdk in {manifest}")
        subprocess.run([args.runner.resolve(), "--new-project", project.resolve(),
                        args.core.resolve(), "--firmware", f"Data.rsdk={firmware.resolve()}",
                        "--settings", json.dumps({"gameVersion": date})],
                       cwd=args.output, check=True)


if __name__ == "__main__":
    main()
