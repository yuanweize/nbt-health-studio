# SPDX-License-Identifier: MPL-2.0
# Desktop (Linux/X11) build and test environment for Health Studio.
# Used by tools/dev.sh on macOS and Windows hosts; Linux hosts can install the
# same packages directly. No BMW, QNX or private files are part of the image.
FROM debian:trixie-slim
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
      build-essential make python3 python3-pil python3-fonttools python3-freetype git ca-certificates binutils \
      libx11-dev libegl-dev libgles-dev libegl-mesa0 libgl1-mesa-dri libgles2 \
      xvfb x11-apps imagemagick fonts-noto-cjk openssl libssl-dev zlib1g-dev zstd \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /work
