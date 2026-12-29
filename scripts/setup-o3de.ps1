# XENO Engine: clone the O3DE fork and print build steps (Windows PC).
# O3DE is by the Open 3D Foundation, Apache 2.0 (see docs/O3DE-BASE.md).
# This script does NOT build the engine: source build needs 100+ GB
# disk, 16 GB+ RAM, Visual Studio 2022 and hours. Clone only.
$ErrorActionPreference = "Stop"
$Dest = if ($args[0]) { $args[0] } else { "$HOME\o3de-xeno" }
$Fork = "https://github.com/mrxman9495-ctrl/o3de.git"

if (Test-Path "$Dest\.git") { Write-Host "Already cloned: $Dest" }
else { git clone $Fork $Dest }

Set-Location $Dest
git remote add upstream https://github.com/o3de/o3de.git 2>$null
git lfs install

Write-Host @"

Clone ready: $Dest
Next steps on this PC (https://docs.o3de.org/docs/welcome-guide/requirements/):
  1. Visual Studio 2022 (Game development with C++), CMake 3.30+, Python.
  2. Register:  scripts\o3de.bat register --this-engine
  3. Project:   scripts\o3de.bat create-project --project-path $HOME\XenoCity
  4. Build (hours, 100+ GB):
     cmake -B build -S . -G "Visual Studio 17 2022"
     cmake --build build --config profile --target Editor
Keep LICENSE.txt / LICENSE_APACHE2.TXT / NOTICE with any distribution.
"@
