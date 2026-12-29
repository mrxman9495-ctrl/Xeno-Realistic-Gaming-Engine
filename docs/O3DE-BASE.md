# XENO Engine on O3DE base

Decision (2026-12-29): instead of writing a realistic renderer from
scratch for years, XENO Realistic Gaming Engine will be built **on top
of Open 3D Engine (O3DE)** as its realistic base, with XENO's own
tools, templates, branding and game code on top.

## Attribution — read this first

- O3DE is **not** XENO's original code. It is developed by the
  Open 3D Foundation (Linux Foundation) and contributors.
- Upstream: https://github.com/o3de/o3de
- XENO's fork (all upstream copyright and license notices kept
  untouched there): https://github.com/mrxman9495-ctrl/o3de
- "O3DE" and "Open 3D Engine" are trademarks of their owners.
  XENO does not claim them. XENO branding applies only to XENO's
  own additions (this repo's tools, templates, docs and game code).

## License (verified 2026-12-29)

From upstream `LICENSE.txt`
(https://github.com/o3de/o3de/blob/development/LICENSE.txt):

> The default license for Open 3D Engine is the Apache License,
> Version 2.0 (see LICENSE_APACHE2.TXT); you may elect at your
> option to use the Open 3D Engine under the MIT License
> (see LICENSE_MIT.TXT). Contributions must be made under both
> licenses.

- **XENO elects Apache License 2.0** for its use of O3DE.
- Apache 2.0 allows commercial use, modification and redistribution,
  including keeping XENO's own game code private, **provided**:
  1. Copyright, patent, trademark and attribution notices are kept.
  2. A copy of the Apache 2.0 license ships with any distribution.
  3. Modified files carry a prominent notice that they were changed.
  4. Any upstream `NOTICE` file contents are reproduced in
     distributions (see `THIRD_PARTY_NOTICES.md` in this repo).
  5. No trademark rights are granted — do not brand the engine
     itself as O3DE, and do not imply O3DE endorsement.
- Third-party components bundled/downloaded by O3DE keep their own
  licenses (logged upstream in https://github.com/o3de/3p-package-source).
  Complying with those is XENO's job when shipping a game.
- No royalties, no seat fees, no license key.

## Why this repo does not contain O3DE source

O3DE is huge (source build needs 100+ GB disk). Copying it into this
repo would break this repo and duplicate upstream. Correct layout:

| Repo | Contents |
| --- | --- |
| `mrxman9495-ctrl/o3de` (fork) | Full O3DE source, upstream notices intact, XENO engine patches on a `xeno` branch later |
| `mrxman9495-ctrl/Xeno-Realistic-Gaming-Engine` (this repo) | XENO layer: docs, setup scripts, project template plan, Java tools, earlier v0.1/v0.2 prototype kept for reference |

## Honest limits

- **Needs a PC.** O3DE Editor minimum (docs.o3de.org requirements):
  quad-core 2.5 GHz x86-64, 16 GB RAM, DirectX 12/Vulkan GPU with
  2 GB VRAM, 40 GB disk (prebuilt installer) or 100+ GB (source
  build). Recommended: 32 GB RAM, 1 TB SSD.
- Windows 10 20H2+ with Visual Studio 2019 16.11.x / 2022 17.3.x /
  2026 18.0.x, or Linux. **It does not build or run the editor on a
  phone.** Android is a game export target, not an editor platform.
- Realistic (GTA-like) graphics still need real models, PBR
  textures, lighting setup and optimisation. O3DE gives the
  renderer (Atom), physics and editor — not finished art.
- First playable XENO scene is a PC task: install O3DE, create a
  project from the standard template, enable Atom/PBR, import one
  test level, screenshot it. Until that screenshot exists, nothing
  here is "realistic" yet.

## Plan

1. [x] Verify license, elect Apache 2.0, keep notices (this file,
   `NOTICE`, `THIRD_PARTY_NOTICES.md`).
2. [x] Fork upstream to `mrxman9495-ctrl/o3de`.
3. [ ] On a PC: run `scripts/setup-o3de.ps1` (Windows) or
   `scripts/setup-o3de.sh` (Linux) — clones the fork, registers
   the engine, prints next build commands. Building is NOT done
   by the script automatically; it is a multi-hour, 100+ GB step.
4. [ ] Create `XenoCity` O3DE project (template), first grey-box
   street scene, screenshot vs target.
5. [ ] XENO Gems: Cumilla assets pack, traffic/pedestrian systems,
   Java tooling bridge — original XENO code, separate from O3DE.
6. [ ] Android export test on Galaxy A07 / Infinix NOTE 50S 5G
   only after PC scene runs.
