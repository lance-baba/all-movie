"""Build a two-shot phone proof from hash-checked 9:16 review stills."""
import argparse
from hashlib import sha256
from pathlib import Path
import subprocess
import sys

from PIL import Image, ImageOps


def pair(root, names, output):
    gate = Path(__file__).resolve().parents[1] / "cinematic/gate.py"
    subprocess.run([sys.executable, str(gate), str(root), "stills"], check=True)
    outputs = {}
    for row in (root / "SHA256SUMS").read_text().splitlines():
        checksum, name = row.split("  ", 1)
        outputs[name] = checksum
    proof = Image.new("RGB", (728, 640), "#161311")
    for i, name in enumerate(names):
        frame = root / name
        if outputs.get(name) != sha256(frame.read_bytes()).hexdigest():
            raise ValueError("Frame missing from manifest or modified: " + name)
        with Image.open(frame) as image:
            image = ImageOps.exif_transpose(image)
            if image.width * 16 != image.height * 9 or image.width < 360:
                raise ValueError("Expect 9:16 with width >= 360: " + name)
            proof.paste(image.resize((360, 640), Image.Resampling.LANCZOS), (368 * i, 0))
    if output.resolve() in [(root / name).resolve() for name in outputs]:
        raise ValueError("Keep the originals")
    proof.save(output, quality=95, subsampling=0, optimize=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("root", type=Path)
    parser.add_argument("images", nargs=2)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    pair(args.root, args.images, args.output)
