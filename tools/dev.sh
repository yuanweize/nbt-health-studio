#!/usr/bin/env bash
# SPDX-License-Identifier: MPL-2.0
# Health Studio's developer entry point: the same commands on Linux, and on
# macOS or Windows (WSL) through Docker for the Linux desktop build.
#
#   tools/dev.sh bootstrap     upstream checkouts at release/*.ref in .deps/, the NBT toolchain
#   tools/dev.sh image         the Docker image for the desktop build (tools/docker)
#   tools/dev.sh test          desktop build, unit tests, launch/policy/package tests
#   tools/dev.sh asan          the same under AddressSanitizer/UBSan, and check-static-init
#   tools/dev.sh shots         docs/screens/{en,zh}/*.png from the application's own drawing
#   tools/dev.sh preview       the real desktop app under Xvfb, captured (build/preview/*.png)
#   tools/dev.sh run [source]  the desktop app in a window (Linux X11, or XQuartz on macOS)
#   tools/dev.sh modules       NBT EVO (ARMv7) and NBT (x86) modules with the NBT toolchain
#   tools/dev.sh package KEY   both signed packages into dist/ (KEY: your RSA-3072 PEM key)
#   tools/dev.sh verify        nbt-verify both packages against release/developer-public.pem
#   tools/dev.sh demo          demo videos of the real desktop app (simulated data), en and zh, into dist/
#
# Nothing here talks to a car. Private keys stay outside the repository.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"
IMAGE=nbt-health-studio-dev
VERSION="${APP_VERSION:-0.3.0}"
SEQ="${APP_SEQ:-3}"

gmake() {
  if command -v gmake >/dev/null 2>&1; then command gmake "$@";
  elif make --version | head -1 | grep -q 'GNU Make 4'; then make "$@";
  else echo "GNU make 4.3 or newer is needed (macOS: brew install make)" >&2; exit 1; fi
}

in_linux() {
  if [ "$(uname -s)" = Linux ] && [ -z "${HS_FORCE_DOCKER:-}" ]; then bash -c "$*";
  else docker run --rm -v "$ROOT":/work -w /work "$IMAGE" bash -c "$*"; fi
}

case "${1:-help}" in
  bootstrap)
    mkdir -p .deps
    for repo in sdk manager; do
      ref="$(cat "release/$repo.ref")"
      if [ ! -d ".deps/$repo/.git" ]; then
        git clone -q --filter=blob:none "https://github.com/NBTFoundry/$repo.git" ".deps/$repo"
      fi
      git -C ".deps/$repo" fetch -q origin "$ref" || true
      git -C ".deps/$repo" checkout -q "$ref"
    done
    git -C .deps/sdk -c url."https://github.com/".insteadOf="git@github.com:" submodule update --init --depth 1
    git -C .deps/manager -c url."https://github.com/".insteadOf="git@github.com:" submodule update --init --depth 1 third_party/zstd
    gmake -C .deps/sdk toolchain
    ;;
  image) docker build -t "$IMAGE" tools/docker ;;
  test)
    in_linux "make -C .deps/manager -j8 \$PWD/.deps/manager/build/nbt-verify BUILD_DIR=\$PWD/.deps/manager/build NBT_SDK_DIR=\$PWD/.deps/sdk >/dev/null && make -j8 host test BUILD_DIR=build/linux NBT_MGR_DIR=\$PWD/.deps/manager"
    ;;
  asan) in_linux "make -j8 test-asan check-static-init BUILD_DIR=build/linux" ;;
  shots) in_linux "make -j8 shots BUILD_DIR=build/linux" ;;
  preview)
    in_linux 'set -e; make -j8 host BUILD_DIR=build/linux >/dev/null; mkdir -p build/preview
      Xvfb :7 -screen 0 1280x480x24 -nolisten tcp & X=$!; sleep 1
      for mode in gl cpu; do
        d=$(mktemp -d)
        env DISPLAY=:7 LIBGL_ALWAYS_SOFTWARE=1 NBT_NO_AUDIO=1 NBT_LAUNCH=user NBT_DATA_DIR=$d \
          NBT_SETTING_SOURCE=demo-parked $( [ $mode = cpu ] && echo NBT_VIDEO_CPU=1 ) \
          build/linux/nbt-healthstudio-host 2> build/preview/$mode.log & A=$!
        sleep 4; xwd -root -display :7 -silent | convert xwd:- build/preview/desktop-$mode.png
        kill $A; wait $A || true
      done
      kill $X'
    ls -la build/preview
    ;;
  run)
    src="${2:-demo-parked}"
    if [ "$(uname -s)" = Linux ]; then
      make -j8 host >/dev/null && NBT_LAUNCH=user NBT_DATA_DIR="$ROOT/build/run" NBT_SETTING_SOURCE="$src" build/nbt-healthstudio-host
    else
      echo "macOS: start XQuartz with 'Allow connections from network clients', then xhost +localhost" >&2
      docker run --rm -it -e DISPLAY=host.docker.internal:0 -v "$ROOT":/work -w /work "$IMAGE" bash -c \
        "make -j8 host BUILD_DIR=build/linux >/dev/null && mkdir -p build/run && NBT_LAUNCH=user NBT_DATA_DIR=/work/build/run NBT_SETTING_SOURCE=$src LIBGL_ALWAYS_SOFTWARE=1 NBT_NO_AUDIO=1 build/linux/nbt-healthstudio-host"
    fi
    ;;
  modules)
    gmake -j8 module
    gmake -j8 module QNX_CPU=x86 BUILD_DIR=build/x86
    ;;
  package)
    key="${2:?usage: tools/dev.sh package /path/to/key.pem}"
    mkdir -p dist
    rm -f "build/healthstudio-$VERSION.nbt" "build/x86/healthstudio-$VERSION-x86.nbt"
    gmake package APP_KEY="$key" APP_VERSION="$VERSION" APP_SEQ="$SEQ"
    gmake package QNX_CPU=x86 BUILD_DIR=build/x86 APP_KEY="$key" APP_VERSION="$VERSION" APP_SEQ="$SEQ"
    cp "build/healthstudio-$VERSION.nbt" "build/x86/healthstudio-$VERSION-x86.nbt" dist/
    (cd dist && shasum -a 256 healthstudio-*.nbt > SHA256SUMS)  # every version kept: older ones are the rollback
    cat dist/SHA256SUMS
    ;;
  verify)
    in_linux "set -e; v=.deps/manager/build/nbt-verify
      \$v dist/healthstudio-$VERSION.nbt release/developer-public.pem healthstudio nbt_6.5_armv7
      \$v --platform qnx6.5-x86 dist/healthstudio-$VERSION-x86.nbt release/developer-public.pem healthstudio nbt_6.5_armv7"
    ;;
  demo)
    # The app under Xvfb, driven through the controller socket; pictures by xwd
    # in the image, encoded by the host's ffmpeg (or the image's, on Linux).
    in_linux "set -e; make -j8 host BUILD_DIR=build/linux >/dev/null
      for lang in en zh; do NBT_HEALTHSTUDIO_APP=build/linux/nbt-healthstudio-host python3 tools/record_demo.py --lang \$lang --frames build/demo/\$lang; done"
    mkdir -p dist
    for lang in en zh; do
      out="dist/healthstudio-$VERSION-demo-$lang.mp4"
      (cd "build/demo/$lang" && ffmpeg -loglevel error -y -f concat -safe 0 -i frames.txt -vf "fps=25,format=yuv420p" \
        -c:v libx264 -crf 23 -preset slow -movflags +faststart "$ROOT/$out")
      echo "$out: $(du -h "$out" | cut -f1)"
    done
    ;;
  *) sed -n '3,20p' "$0" ;;
esac
