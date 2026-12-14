#!/bin/bash
# Builds libgearsystem_libretro_android.so for Android arm64-v8a, the way the Gamuroid app ships it.
#
# Usage: bash gamuroid/build_android.sh [OUT_DIR]        (OUT_DIR defaults to ./out)
# Env:   ANDROID_NDK_HOME  Android NDK, r27 (27.0.12077973) is what the released binaries are built with
#
# Writes OUT_DIR/libgearsystem_libretro_android.so (stripped) and the same name + .<BuildId>.unstripped.
set -euo pipefail

SRC="$(cd "$(dirname "$0")/.." && pwd)"
OUT="${1:-$SRC/out}"
mkdir -p "$OUT"; OUT="$(cd "$OUT" && pwd)"
NDK="${ANDROID_NDK_HOME:-$HOME/Library/Android/sdk/ndk/27.0.12077973}"
NAME=libgearsystem_libretro_android.so
[ -x "$NDK/ndk-build" ] || { echo "ERROR: NDK not found at $NDK (set ANDROID_NDK_HOME)" >&2; exit 1; }
BIN="$(ls -d "$NDK"/toolchains/llvm/prebuilt/*/bin | head -1)"
JNI="$SRC/platforms/libretro/jni"

# android-24 is the app's minSdk; max-page-size gives the 16 KB alignment Google Play requires.
"$NDK/ndk-build" -C "$JNI" NDK_PROJECT_PATH="$JNI" APP_BUILD_SCRIPT="$JNI/Android.mk" \
  NDK_APPLICATION_MK="$JNI/Application.mk" NDK_OUT="$OUT/obj" NDK_LIBS_OUT="$OUT/libs" \
  APP_ABI=arm64-v8a APP_PLATFORM=android-24 NDK_DEBUG=0 \
  APP_LDFLAGS="-Wl,-z,max-page-size=16384 -Wl,--build-id=sha1" \
  -j"$(sysctl -n hw.ncpu 2>/dev/null || nproc)"

UNSTRIPPED="$OUT/obj/local/arm64-v8a/libretro.so"
"$BIN/llvm-strip" --strip-all -o "$OUT/$NAME" "$UNSTRIPPED"

# Check the artifact, not the build log.
NOTES="$("$BIN/llvm-readelf" -n "$UNSTRIPPED")"
ID="$(sed -n 's/.*Build ID: //p' <<<"$NOTES" | head -1)"
[ -n "$ID" ] || { echo "ERROR: no BuildId" >&2; exit 1; }
LOADS="$("$BIN/llvm-readelf" -lW "$OUT/$NAME" | grep ' LOAD ')"
if grep -qv '0x4000$' <<<"$LOADS"; then echo "ERROR: a LOAD segment is not 16 KB aligned" >&2; exit 1; fi
SYMS="$("$BIN/llvm-readelf" --dyn-syms "$OUT/$NAME")"
grep -q ' retro_load_game$' <<<"$SYMS" || { echo "ERROR: the libretro API is not exported" >&2; exit 1; }
FM="$("$BIN/llvm-nm" "$UNSTRIPPED")"
grep -q ' OPLL_new$' <<<"$FM" || { echo "ERROR: the FM chip is not emu2413" >&2; exit 1; }
cp "$UNSTRIPPED" "$OUT/$NAME.$ID.unstripped"
echo "BuildId $ID"
echo "Built   $OUT/$NAME"
