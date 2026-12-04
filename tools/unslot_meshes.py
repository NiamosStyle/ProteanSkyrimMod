"""Take the body-slot partition out of the 3rd-person arm pieces (2026-12-03).

  python -I tools/unslot_meshes.py      -> data/meshes/Protean/{Blade,Claws,Hammerfist,Shield,Tendril}/<3rd-person sleeves>

Protean wears each arm piece in its own body slot only when the player's gear leaves it free, and otherwise moves it to
a spare one (src/Wear.cpp; a bug report: a mod outfit in slot 60 came off with both Hammerfists drawn). A model whose
partition names another slot than the one it is worn in is not drawn (measured in game 2026-12-03, 1.7.104: slot 60
partition worn in slot 52, invisible), while one with a plain skin instance (no partitions) shows in any slot (52 and
44, moving normally). So every 3rd-person piece keeps its skin and bones and loses only the partition: its
BSDismemberSkinInstance becomes a NiSkinInstance.

The arm build scripts (build_blade, build_claw_arms, build_hammerfist, build_shield, build_tendril_sleeve) call this at
the end, so a rebuild cannot bring the partitions back. Safe to run again: a model already plain is left alone.
"""
import glob
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GAME = os.environ.get("SKYRIM_GAME", r"C:\Games\steamapps\common\Skyrim Special Edition")
sys.path.insert(0, os.path.join(GAME, "tools", "pynifly", "io_scene_nifly"))
from pyn.pynifly import NifFile  # noqa: E402

MESHES = os.path.join(ROOT, "data", "meshes", "Protean")
# the 3rd-person pieces worn as hidden armor (the 1st-person ones hang on the body without a slot)
PIECES = (
    "Blade/Sleeve_?.nif",
    "Claws/Claws_?_?.nif",
    "Claws/*/Claws_?_?.nif",  # the dev styles (dev 'clawstyle')
    "Hammerfist/Arm_?_?.nif",
    "Shield/Sleeve_?.nif",
    "Tendril/Sleeve_Drawn_?_?.nif",
    "Tendril/Sleeve_Rest_?_?.nif",
)


def unslot(path):
    """True if the model had a partition and now has none."""
    nif = NifFile(path)
    marked = [s for s in nif.shapes if s.skin_instance_name == "BSDismemberSkinInstance"]
    if not marked:
        return False
    for shape in marked:
        shape.demote_skin_instance()
    nif.save()
    check = NifFile(path)
    left = [s.name for s in check.shapes if s.skin_instance_name != "NiSkinInstance"]
    if left:
        raise SystemExit("%s: still marked: %s" % (path, left))
    return True


def main():
    NifFile.Load(os.path.join(GAME, "tools", "pynifly", "io_scene_nifly", "pyn", "NiflyDLL.dll"))
    paths = sorted({p for pattern in PIECES for p in glob.glob(os.path.join(MESHES, pattern))})
    if not paths:
        raise SystemExit("no arm meshes under " + MESHES)
    changed = 0
    for path in paths:
        if unslot(path):
            changed += 1
            print("unslotted", os.path.relpath(path, ROOT))
    print("%d of %d arm meshes unslotted (the rest were already plain)" % (changed, len(paths)))


if __name__ == "__main__":
    main()
