"""Blender entry point. Run Build.ps1 from this directory."""

import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
# Blender needs the local path until the artist modules are available as packages.
from Village import joinery  # noqa: E402
from Village import valley  # noqa: E402

joinery.cottage(False)
joinery.cottage(True)
joinery.market()
joinery.well()
valley.fir()
valley.turf()
valley.uplands()
valley.ground()
valley.meadow_sound()
