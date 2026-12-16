#!/usr/bin/env bash
#
# Runs a command inside the CI image, the way the build jobs in
# .github/workflows/ci.yml do:
#
#   CI_IMAGE=<image> scripts/ci/run-in-image.sh cmake --preset CM7-single-iq-rx-debug
#
# The checkout is mounted at the same absolute path as on the host, and the
# command runs as the calling user so build output isn't owned by root.
# ccache uses $CCACHE_DIR on the host (default: ~/.ccache-makesdr-ci).
#
# Also usable locally to reproduce a CI build, as long as the host's build/
# directory doesn't already hold host-configured trees for the same presets.

set -euo pipefail

: "${CI_IMAGE:?set CI_IMAGE to the CI image to run}"
workspace="${GITHUB_WORKSPACE:-$(git rev-parse --show-toplevel)}"
ccache_dir="${CCACHE_DIR:-$HOME/.ccache-makesdr-ci}"
mkdir -p "$ccache_dir"

exec docker run --rm \
    --user "$(id -u):$(id -g)" \
    --volume "$workspace:$workspace" \
    --workdir "$workspace" \
    --volume "$ccache_dir:/ccache" \
    --env CCACHE_DIR=/ccache \
    --env CCACHE_MAXSIZE=500M \
    --env CMAKE_C_COMPILER_LAUNCHER=ccache \
    --env CMAKE_CXX_COMPILER_LAUNCHER=ccache \
    --env HOME=/tmp \
    "$CI_IMAGE" "$@"
