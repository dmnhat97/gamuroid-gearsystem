# Gearsystem for Gamuroid (Android)

The Master System and Game Gear core shipped in the **Gamuroid** Android app. This repository holds the complete source
of that core, including the script that builds it.

It is a modified copy of [drhelius/Gearsystem](https://github.com/drhelius/Gearsystem) by Ignacio Sanchez. All credit for
the emulator goes to him and the Gearsystem contributors. The one change to the emulator is the FM sound chip, see below.

This project is not affiliated with the Gearsystem project or Sega. Please report problems found in Gamuroid to this
repository, not to the Gearsystem project. No game and no BIOS is included, and none can be provided.

## Which source is in which app version

Every binary we ship is built from a tag of this repository.

| Tag | Upstream commit it is based on | Used in |
| --- | --- | --- |
| `gamuroid-sega-1` | [`21141fc`](https://github.com/drhelius/Gearsystem/commit/21141fc4090efe932a2dcd51c53f473c0bcb6e64) | Gamuroid for Android, the first version with Gearsystem |

The core's version text is the tag it was built from.

## What is different from upstream

Changed on 2026-12-14. To see the exact changes: `git diff 21141fc gamuroid-sega-1`.

| File | Change |
| --- | --- |
| `src/audio/emu2413/emu2413.c`, `emu2413.h`, `LICENSE` | Replaced by [emu2413](https://github.com/digital-sound-antiques/emu2413) v1.7.1 (commit `cfcf038`), unmodified, MIT |
| `src/audio/emu2413/ym2413_adapter.c`, `.h` | New. Connects emu2413 to Gearsystem: ports, volume, save states |
| `src/YM2413.h`, `platforms/libretro/Makefile.common` | Use the adapter |
| `gamuroid/build_android.sh` | New. Builds the binary we ship |
| `README.md` | New. The original is in [README.upstream.md](README.upstream.md) |

**Why the FM chip was replaced.** The YM2413 file upstream uses since April 2025 is the one of Genesis Plus GX, with its
author's changes. Genesis Plus GX is licensed for non-commercial use only, which does not fit the GPL or an app that is
sold. emu2413 is what Gearsystem itself used before. On a test program that plays all 15 built-in tones, a user tone and
the drums, pitch is the same and the volume of each tone is within 2 dB.

Only the libretro core is built here. The desktop version does not compile with this change, because its debugger reads
the old chip's internals.

## Build

Needs the Android NDK r27 (27.0.12077973) on macOS or Linux.

```bash
git clone https://github.com/dmnhat97/gamuroid-gearsystem.git
cd gamuroid-gearsystem
git checkout gamuroid-sega-1
ANDROID_NDK_HOME=/path/to/ndk/27.0.12077973 bash gamuroid/build_android.sh
```

The result is `out/libgearsystem_libretro_android.so`: arm64-v8a, Android 7.0 (API 24) or newer, with 16 KB page
alignment, which the script checks.

## Good to know

- Files: `.sms`, `.gg`, `.sg`, `.mv`, `.bin`, `.rom`. Gamuroid uses the core for Master System and Game Gear.
- Gamuroid sets `gearsystem_aspect_ratio` to `4:3 DAR`. With the core's default it reports an aspect ratio of 0, which
  in the libretro API means "width / height of the picture"; a frontend has to handle that.
- Save states of other cores, and of an unmodified Gearsystem, cannot be loaded.

## License

Gearsystem is free software: you can redistribute it and/or modify it under the terms of the **GNU General Public
License, version 3**, or any later version. The files added here are under the same terms. The full text is in
[LICENSE](LICENSE), and each source file keeps its original copyright notice. Some bundled parts have their own notices,
among them Blip_Buffer and Sms_Snd_Emu by Shay Green (LGPL), emu2413 by Mitsutaka Okazaki (MIT) and miniz (MIT).

It is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

Copyright (C) 2013 Ignacio Sanchez. Added files: copyright (C) 2026 dmnhat97.
