import shutil
import subprocess
import sys
from pathlib import Path

from helper import copy_path, populate, remove_path, find_cooker

ASSETS_PAK = "Assets.pak"
PAK_CONTENT = ["assets", "scripts", "std", "config", "data"]

if __name__ == "__main__":
    target_name = Path(sys.argv[1])
    build_dir = Path(sys.argv[2])
    root_dir = Path(sys.argv[3])
    cooker_dir = Path(sys.argv[4])

    cooker = find_cooker(cooker_dir)
    local_cooker = build_dir / cooker.name

    remove_path(build_dir / ASSETS_PAK)
    created = populate(root_dir / target_name, root_dir, build_dir, copy_path)

    # the cooker resolves its files from its own folder: run a copy placed in the test folder
    shutil.copy2(cooker, local_cooker)

    try:
        content = [name for name in PAK_CONTENT if (build_dir / name).exists()]
        subprocess.run([str(local_cooker.resolve()), ASSETS_PAK, *content], cwd=build_dir, check=True)
    finally:
        remove_path(local_cooker)
        for path in created:
            remove_path(path)
