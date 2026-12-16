# syntax=docker/dockerfile:1
#
# makesdr build / development image.
#
# Stages (pick one with --target):
#   base   Ubuntu 24.04 + CMake + Ninja + ccache + nanopb code generation tools
#   linux  base + Qt6 and the Linux libraries for the Qt/PC targets and tests
#   arm    base + Arm GNU toolchain for the STM32H745I (CM7/CM4) targets
#   ci     linux + Arm toolchain + OpenOCD + gdb-multiarch: builds every
#          known-good target. Used by CI and the VS Code dev container.
#   dev    ci + sshd + host gdb, for development over SSH (e.g. CLion
#          remote toolchain). Local use only. Don't publish it.
#
# The source tree is never copied into the image. Mount it at run time, at
# the same absolute path as on the host so compile_commands.json and debug
# paths stay valid. Because nothing from the repo is needed, the build
# context is just this directory:
#
#   docker build -f docker/Dockerfile --target ci  -t makesdr-ci  docker
#   docker build -f docker/Dockerfile --target dev -t makesdr-dev \
#       --build-arg USER_UID=$(id -u) --build-arg USER_GID=$(id -g) \
#       --build-arg USER_NAME=$(id -un) docker

ARG UBUNTU_VERSION=24.04

###############################################################################
FROM ubuntu:${UBUNTU_VERSION} AS base

ARG CMAKE_VERSION=4.4.0
ARG CMAKE_SHA256=3864eb649b4466ae126a64bbde1657adad78efbbaa068bf38201de5cf1b5349f

ENV DEBIAN_FRONTEND=noninteractive \
    LANG=C.UTF-8 \
    LC_ALL=C.UTF-8

# protobuf-compiler + python3-protobuf: nanopb's generator (FindNanopb.cmake)
# runs from the third-party/nanopb submodule and needs both.
RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential \
        ca-certificates \
        ccache \
        curl \
        git \
        ninja-build \
        pkg-config \
        protobuf-compiler \
        python3 \
        python3-protobuf \
        xz-utils \
    && rm -rf /var/lib/apt/lists/*

# CMakeLists require CMake >= 4.1; Ubuntu 24.04 only ships 3.28.
RUN curl -fsSL -o /tmp/cmake.tar.gz \
        "https://github.com/Kitware/CMake/releases/download/v${CMAKE_VERSION}/cmake-${CMAKE_VERSION}-linux-x86_64.tar.gz" \
    && echo "${CMAKE_SHA256}  /tmp/cmake.tar.gz" | sha256sum -c - \
    && mkdir -p /opt/cmake \
    && tar -xzf /tmp/cmake.tar.gz -C /opt/cmake --strip-components=1 \
    && rm /tmp/cmake.tar.gz \
    && rm -rf /opt/cmake/doc /opt/cmake/man

ENV PATH=/opt/cmake/bin:${PATH} \
    CCACHE_DIR=/ccache

# Submodules are mounted with the source tree, whose owner differs from the
# container user in CI; stop git refusing to work in it.
# /ccache is world-writable (sticky) because a named volume mounted there
# takes these permissions, and the container user's UID varies (CI runner,
# dev container user remapped to the host UID).
RUN git config --system --add safe.directory '*' \
    && mkdir -p /ccache && chmod 1777 /ccache

###############################################################################
FROM base AS linux

# Matches the find_package / pkg_check_modules / find_library calls under
# src/core/platform/linux, src/ui/qt and src/settings/control/websocket.
# GoogleTest, liquid-dsp and libwebsockets come from submodules.
RUN apt-get update && apt-get install -y --no-install-recommends \
        qt6-base-dev \
        qt6-charts-dev \
        libgl-dev \
        libgnutls28-dev \
        libusb-1.0-0-dev \
        libhidapi-dev \
        libasound2-dev \
        libpulse-dev \
        libjack-jackd2-dev \
    && rm -rf /var/lib/apt/lists/*

# The audio code uses the RtAudio 6 API; Ubuntu 24.04 only ships 5.2
# (librtaudio-dev). ALSA only, like the reference host build. Installs
# <rtaudio/RtAudio.h> and librtaudio.so into /usr/local.
ARG RTAUDIO_VERSION=6.0.1
ARG RTAUDIO_SHA256=7206c8b6cee43b474f43d64988fefaadfdcfc4264ed38d8de5f5d0e6ddb0a123
RUN curl -fsSL -o /tmp/rtaudio.tar.gz \
        "https://github.com/thestk/rtaudio/archive/refs/tags/${RTAUDIO_VERSION}.tar.gz" \
    && echo "${RTAUDIO_SHA256}  /tmp/rtaudio.tar.gz" | sha256sum -c - \
    && mkdir -p /tmp/rtaudio \
    && tar -xzf /tmp/rtaudio.tar.gz -C /tmp/rtaudio --strip-components=1 \
    && cmake -S /tmp/rtaudio -B /tmp/rtaudio/build -G Ninja \
        -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr/local \
        -DRTAUDIO_API_ALSA=ON -DRTAUDIO_API_PULSE=OFF -DRTAUDIO_API_JACK=OFF \
        -DRTAUDIO_BUILD_TESTING=OFF \
    && cmake --build /tmp/rtaudio/build \
    && cmake --install /tmp/rtaudio/build \
    && ldconfig \
    && rm -rf /tmp/rtaudio /tmp/rtaudio.tar.gz

# The GPIO code uses the libgpiod v2 API; Ubuntu 24.04 only ships v1.6
# (libgpiod-dev), so build v2 from the release tarball into /usr/local.
ARG LIBGPIOD_VERSION=2.2.2
ARG LIBGPIOD_SHA256=7e3bff0209d75fbca2e9fcff1fd5f07cc58b543e129e08b6d4bb1e4a56cfec0d
RUN curl -fsSL -o /tmp/libgpiod.tar.xz \
        "https://cdn.kernel.org/pub/software/libs/libgpiod/libgpiod-${LIBGPIOD_VERSION}.tar.xz" \
    && echo "${LIBGPIOD_SHA256}  /tmp/libgpiod.tar.xz" | sha256sum -c - \
    && mkdir -p /tmp/libgpiod \
    && tar -xJf /tmp/libgpiod.tar.xz -C /tmp/libgpiod --strip-components=1 \
    && cd /tmp/libgpiod \
    && ./configure --prefix=/usr/local --enable-tools=no --enable-bindings-cxx=no \
    && make -j"$(nproc)" \
    && make install \
    && ldconfig \
    && cd / && rm -rf /tmp/libgpiod /tmp/libgpiod.tar.xz

# Qt tests run without a display.
ENV QT_QPA_PLATFORM=offscreen

###############################################################################
FROM base AS arm-toolchain

ARG ARM_GNU_VERSION=13.3.rel1
ARG ARM_GNU_SHA256=95c011cee430e64dd6087c75c800f04b9c49832cc1000127a92a97f9c8d83af4

RUN curl -fsSL -o /tmp/arm-gnu.tar.xz \
        "https://developer.arm.com/-/media/Files/downloads/gnu/${ARM_GNU_VERSION}/binrel/arm-gnu-toolchain-${ARM_GNU_VERSION}-x86_64-arm-none-eabi.tar.xz" \
    && echo "${ARM_GNU_SHA256}  /tmp/arm-gnu.tar.xz" | sha256sum -c - \
    && mkdir -p /opt/arm-gnu-toolchain \
    && tar -xJf /tmp/arm-gnu.tar.xz -C /opt/arm-gnu-toolchain --strip-components=1 \
    && rm /tmp/arm-gnu.tar.xz \
    && rm -rf /opt/arm-gnu-toolchain/share/doc /opt/arm-gnu-toolchain/share/info \
              /opt/arm-gnu-toolchain/share/man

###############################################################################
FROM base AS arm

COPY --from=arm-toolchain /opt/arm-gnu-toolchain /opt/arm-gnu-toolchain
# Read by arm-none-eabi-toolchain.cmake.
ENV ARM_TOOLCHAIN_DIR=/opt/arm-gnu-toolchain

###############################################################################
FROM linux AS ci

COPY --from=arm-toolchain /opt/arm-gnu-toolchain /opt/arm-gnu-toolchain
ENV ARM_TOOLCHAIN_DIR=/opt/arm-gnu-toolchain

# OpenOCD and gdb for flashing (cmake/flash.cmake) and debugging
# (.vscode/launch.json) in the dev container. The Arm toolchain's own gdb
# needs libncursesw.so.5, which Ubuntu 24.04 no longer ships, so use Ubuntu's
# gdb-multiarch. Needs the host's USB devices passed through (see
# .devcontainer/compose.yaml).
RUN apt-get update && apt-get install -y --no-install-recommends openocd gdb-multiarch \
    && rm -rf /var/lib/apt/lists/*

###############################################################################
FROM ci AS dev

ARG USER_NAME=dev
ARG USER_UID=1000
ARG USER_GID=1000

RUN apt-get update && apt-get install -y --no-install-recommends \
        gdb \
        openssh-server \
        rsync \
        sudo \
    && rm -rf /var/lib/apt/lists/*

# The ubuntu image ships a user 'ubuntu' with UID/GID 1000, which usually
# collides with the host user. Remove it, then create a user matching the host
# so files written to the mounted source/build dirs keep the right owner.
RUN if id ubuntu >/dev/null 2>&1; then userdel -r ubuntu; fi \
    && if ! getent group "${USER_GID}" >/dev/null; then groupadd -g "${USER_GID}" "${USER_NAME}"; fi \
    && useradd -m -s /bin/bash -u "${USER_UID}" -g "${USER_GID}" "${USER_NAME}" \
    && echo "${USER_NAME} ALL=(ALL) NOPASSWD:ALL" > /etc/sudoers.d/dev \
    && chmod 0440 /etc/sudoers.d/dev \
    && mkdir -p /ccache && chown "${USER_UID}:${USER_GID}" /ccache

# sshd: key-only login. Host keys are generated on first start (see
# entrypoint) into /etc/ssh/hostkeys, so none are baked into the image. Mount a
# volume there to keep them across container re-creation.
# Environment from ENV lines isn't passed to SSH sessions, so write the
# variables the build needs to /etc/environment (read by pam_env).
RUN rm -f /etc/ssh/ssh_host_* \
    && mkdir -p /run/sshd /etc/ssh/hostkeys \
    && printf '%s\n' \
        'HostKey /etc/ssh/hostkeys/ssh_host_ed25519_key' \
        'HostKey /etc/ssh/hostkeys/ssh_host_rsa_key' \
        'PasswordAuthentication no' \
        'KbdInteractiveAuthentication no' \
        'PermitRootLogin no' \
        > /etc/ssh/sshd_config.d/makesdr.conf \
    && printf '%s\n' \
        "PATH=\"${PATH}\"" \
        "ARM_TOOLCHAIN_DIR=\"${ARM_TOOLCHAIN_DIR}\"" \
        "CCACHE_DIR=\"${CCACHE_DIR}\"" \
        "QT_QPA_PLATFORM=\"${QT_QPA_PLATFORM}\"" \
        "LANG=\"${LANG}\"" \
        > /etc/environment

COPY entrypoint-dev.sh /usr/local/bin/entrypoint-dev.sh
RUN chmod 0755 /usr/local/bin/entrypoint-dev.sh

EXPOSE 22
ENTRYPOINT ["/usr/local/bin/entrypoint-dev.sh"]
