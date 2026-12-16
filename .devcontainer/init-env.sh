#!/bin/sh
# Runs on the HOST (devcontainer.json initializeCommand). Writes .env next to
# compose.yaml with the absolute paths it mounts into the container.
#   $1: the workspace folder (VS Code's ${localWorkspaceFolder})
set -e

ws=${1:?usage: init-env.sh <workspace-folder>}

# Git's common directory: <ws>/.git for a clone, or the main checkout's .git
# for a worktree. Without git (e.g. a source zip) mount something harmless.
common=$(git -C "$ws" rev-parse --path-format=absolute --git-common-dir 2>/dev/null) \
    || common="$ws/.devcontainer"

# Create the build dirs compose.yaml mounts, so docker doesn't create them
# owned by root.
mkdir -p "$ws/build" "$ws/build-container"

printf 'MAKESDR_WORKSPACE=%s\nMAKESDR_GIT_COMMON_DIR=%s\n' "$ws" "$common" \
    > "$ws/.devcontainer/.env"
