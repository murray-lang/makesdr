#!/usr/bin/env bash
# Start the makesdr 'dev' container (docker/Dockerfile, target dev) for
# development over SSH, e.g. VS Code Remote-SSH or a CLion Remote Host
# toolchain. Works from a normal clone or a git worktree.
#
#   scripts/docker/run.sh [--build] [--recreate] [--code]
#     --build     (re)build the image first (always done if it's missing)
#     --recreate  remove an existing container first (needed after changing
#                 mounts, the SSH key or the image)
#     --code      then open this checkout in VS Code over Remote-SSH
#
# Environment overrides:
#   MAKESDR_SSH_PUBKEY  public key allowed to log in (default ~/.ssh/id_ed25519.pub)
#   MAKESDR_SSH_PORT    host port for SSH, bound to 127.0.0.1 only (default 2222)
#   DOCKER              docker command (default: docker, or "sudo docker" if
#                       you can't reach the daemon without it)
#
# Needs this in ~/.ssh/config (run.sh prints it if it's missing):
#   Host makesdr-dev
#       HostName localhost
#       Port 2222
# Then:  ssh makesdr-dev   or open VS Code with --code
set -euo pipefail

build=0
recreate=0
open_code=0
for arg in "$@"; do
    case "$arg" in
        --build) build=1 ;;
        --recreate) recreate=1 ;;
        --code) open_code=1 ;;
        -h|--help) sed -n '2,22p' "$0"; exit 0 ;;
        *) echo "run.sh: unknown option '$arg'" >&2; exit 2 ;;
    esac
done

repo=$(git -C "$(dirname "$0")" rev-parse --show-toplevel)
common=$(git -C "$repo" rev-parse --path-format=absolute --git-common-dir)
user=$(id -un)
pubkey=${MAKESDR_SSH_PUBKEY:-$HOME/.ssh/id_ed25519.pub}
port=${MAKESDR_SSH_PORT:-2222}
image=makesdr-dev
name="makesdr-dev-$(basename "$repo")"
ssh_host=makesdr-dev

# Print how to connect, and open VS Code if --code was given.
finish() {
    echo "  Project folder (same path inside the container): $repo"
    if [ "$(ssh -G "$ssh_host" 2>/dev/null | awk '$1=="port"{print $2}')" != "$port" ]; then
        echo
        echo "Add this to ~/.ssh/config so ssh and VS Code can find the container:"
        echo "  Host $ssh_host"
        echo "      HostName localhost"
        echo "      Port $port"
        echo
    fi
    local uri="vscode-remote://ssh-remote+$ssh_host$repo"
    echo "  Shell:   ssh $ssh_host"
    echo "  VS Code: code --folder-uri $uri"
    if [ "$open_code" = 1 ]; then
        if command -v code >/dev/null 2>&1; then
            code --folder-uri "$uri"
        else
            echo "run.sh: 'code' not on PATH; open VS Code and use the command above." >&2
        fi
    fi
}

# If the key file is missing, docker would silently create an empty directory
# in its place and every login would be refused.
if [ ! -f "$pubkey" ]; then
    echo "run.sh: public key '$pubkey' not found." >&2
    echo "  Create one with 'ssh-keygen -t ed25519', or set MAKESDR_SSH_PUBKEY." >&2
    exit 1
fi

if [ -z "${DOCKER:-}" ]; then
    if docker info >/dev/null 2>&1; then
        DOCKER=docker
    else
        echo "run.sh: can't reach the Docker daemon as $user; using sudo." >&2
        echo "  (Join the 'docker' group and log in again to avoid this.)" >&2
        # Authenticate once, visibly: later docker calls hide their stderr,
        # which would also hide sudo's "incorrect password" message.
        echo "  sudo needs YOUR LOGIN PASSWORD (not an SSH key passphrase)." >&2
        if ! sudo -v; then
            echo "run.sh: sudo authentication failed." >&2
            exit 1
        fi
        DOCKER="sudo docker"
    fi
fi

if [ "$build" = 1 ] || ! $DOCKER image inspect "$image" >/dev/null 2>&1; then
    $DOCKER build -f "$repo/docker/Dockerfile" --target dev -t "$image" \
        --build-arg USER_NAME="$user" \
        --build-arg USER_UID="$(id -u)" \
        --build-arg USER_GID="$(id -g)" \
        "$repo/docker"
fi

if $DOCKER container inspect "$name" >/dev/null 2>&1; then
    if [ "$recreate" = 1 ]; then
        $DOCKER rm -f "$name" >/dev/null
    else
        $DOCKER start "$name" >/dev/null
        echo "Container $name started (already existed; use --recreate to rebuild it)."
        finish
        exit 0
    fi
fi

# The container gets its own build trees: host <repo>/build-container is seen
# as <repo>/build inside. CMake caches record absolute tool paths, so the host
# and the container must never share a build tree. Create both dirs first so
# docker doesn't create them owned by root.
mkdir -p "$repo/build" "$repo/build-container"
mounts=(
    -v "$repo:$repo"
    -v "$repo/build-container:$repo/build"
    -v "$pubkey:/home/$user/.ssh/authorized_keys:ro"
    -v makesdr-dev-hostkeys:/etc/ssh/hostkeys
    -v makesdr-ccache:/ccache
)
# A worktree's git directory lives in the main checkout; mount it too.
case "$common" in
    "$repo"/*) ;;
    *) mounts+=(-v "$common:$common") ;;
esac

# USB debug probes (ST-LINK) for the FLASH_<target> targets; see compose.yaml.
$DOCKER run -d --name "$name" --hostname makesdr-dev \
    -p "127.0.0.1:$port:22" \
    -v /dev/bus/usb:/dev/bus/usb --device-cgroup-rule "c 189:* rmw" \
    "${mounts[@]}" \
    "$image" >/dev/null

echo "Container $name running."
finish
