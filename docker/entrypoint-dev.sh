#!/bin/sh
# Entrypoint for the 'dev' image stage: generate SSH host keys if the
# hostkeys volume is empty, then run sshd in the foreground.
#
# Authorised keys: mount your public key read-only, e.g.
#   -v ~/.ssh/id_ed25519.pub:/home/<user>/.ssh/authorized_keys:ro
# Any other command line is run instead of sshd, e.g. `docker run ... bash`.
set -e

# This writes to /etc/ssh, so refuse to run anywhere but inside a container.
if [ ! -f /.dockerenv ] && [ ! -f /run/.containerenv ]; then
    echo "entrypoint-dev.sh: only for use inside the makesdr dev container; see docker/Dockerfile" >&2
    exit 1
fi

if [ "$#" -gt 0 ]; then
    exec "$@"
fi

keydir=/etc/ssh/hostkeys
# Created in the image too, but may be hidden by a volume mounted over /etc/ssh.
mkdir -p "$keydir"
chmod 0755 "$keydir"
[ -f "$keydir/ssh_host_ed25519_key" ] || ssh-keygen -q -t ed25519 -N '' -f "$keydir/ssh_host_ed25519_key"
[ -f "$keydir/ssh_host_rsa_key" ]     || ssh-keygen -q -t rsa -b 3072 -N '' -f "$keydir/ssh_host_rsa_key"

mkdir -p /run/sshd
exec /usr/sbin/sshd -D -e
