#!/usr/bin/python3
"""Deterministic original Plain Store icon exports; Debian python3-cairosvg."""
from pathlib import Path
import cairosvg
root = Path(__file__).resolve().parents[1]
source = root / "apps/plain-store/assets/plain-store.svg"
for size in (16, 24, 32, 48, 64, 128, 256, 512):
    out = root / f"apps/plain-store/assets/icons/{size}.png"
    out.parent.mkdir(parents=True, exist_ok=True)
    cairosvg.svg2png(url=str(source), write_to=str(out), output_width=size, output_height=size)
print("Exported eight transparent PNG sizes from the original SVG.")
