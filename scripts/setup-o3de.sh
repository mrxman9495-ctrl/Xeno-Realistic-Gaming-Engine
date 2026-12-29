#!/usr/bin/env bash
# XENO Engine: clone the O3DE fork and print build steps.
# O3DE is by the Open 3D Foundation, Apache 2.0 (see docs/O3DE-BASE.md).
# This script does NOT build the engine: source build needs 100+ GB
# disk, 16 GB+ RAM and hours on a PC. It only prepares the clone.
set -euo pipefail

DEST="${1:-$HOME/o3de-xeno}"
FORK="https://github.com/mrxman9495-ctrl/o3de.git"

echo "Disk free (need 100+ GB for source build):"
df -h "$(dirname "$DEST")" | tail -1

if [ -d "$DEST/.git" ]; then
  echo "Already cloned: $DEST"
else
  git clone "$FORK" "$DEST"
fi

cd "$DEST"
git remote add upstream https://github.com/o3de/o3de.git 2>/dev/null || true
git lfs install || echo "WARNING: git-lfs missing, install it before building"

cat <<EOF

Clone ready: $DEST
Next steps on this PC (see https://docs.o3de.org/docs/welcome-guide/requirements/):
  1. Install CMake 3.30+, Python, a C++ compiler (VS 2022 on Windows).
  2. Register engine:  $DEST/scripts/o3de.sh register --this-engine
  3. Create project:   $DEST/scripts/o3de.sh create-project --project-path ~/XenoCity
  4. Build (hours, 100+ GB): cmake -B build -S . -G "Ninja Multi-Config"
     then cmake --build build --config profile --target Editor
Keep LICENSE.txt / LICENSE_APACHE2.TXT / NOTICE with any distribution.
EOF
