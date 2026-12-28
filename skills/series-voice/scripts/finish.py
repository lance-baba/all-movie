"""Simple offline dialogue processing. Requires FFmpeg."""
import argparse
import subprocess
from pathlib import Path

p = argparse.ArgumentParser(description=__doc__)
p.add_argument("source", type=Path)
p.add_argument("dest", type=Path)
p.add_argument("--speaker", required=True, choices=["Dylan", "Serena", "Vivian"])
p.add_argument("--rate", type=float, default=1)
p.add_argument("--gain", type=float, default=0)
p.add_argument("--phone", action="store_true")
a = p.parse_args()
if not 0.5 <= a.rate <= 2 or not -20 <= a.gain <= 12:
    p.error("rate 取 0.5 到 2，gain 取 -20 到 12 dB")
low = 77 if a.speaker == "Dylan" else 98
filters = ["aresample=48000", f"atempo={a.rate}", f"highpass=f={low}",
           "lowpass=f=10550", "deesser=i=0.2", "acompressor=threshold=0.15:ratio=2:makeup=1"]
if a.phone:
    filters += ["highpass=f=300", "lowpass=f=3900"]
filters += [f"volume={a.gain}dB", "alimiter=limit=0.9:level=0:latency=1"]
subprocess.run(["ffmpeg", "-nostdin", "-v", "error", "-n", "-i", str(a.source.resolve()),
                "-af", ",".join(filters), "-ar", "48000", "-ac", "1",
                "-c:a", "pcm_s16le", "-f", "wav", str(a.dest.resolve())], check=True)
