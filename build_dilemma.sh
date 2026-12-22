#!/bin/sh
# Builds the Dilemma v3 firmware in Docker and puts the .uf2 in the repository root.
set -eu

KEYBOARD=bastardkb/dilemma/4x6_4_procyon
KEYMAP=alexandr

REPO=$(cd "$(dirname "$0")" && pwd -P)
cd "$REPO"

# The tag follows the Dockerfile contents, so the image is rebuilt only when it changes.
IMAGE=dilemma-qmk:$(sha256sum Dockerfile | cut -c1-12)
if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
    docker build -t "$IMAGE" - < Dockerfile
fi

TTY=
if [ -t 0 ] && [ -t 1 ]; then TTY=-t; fi

docker run --rm --init -i $TTY \
    --user "$(id -u):$(id -g)" \
    -v "$REPO:$REPO" -w "$REPO" \
    "$IMAGE" \
    qmk compile -c -j "$(nproc)" -kb "$KEYBOARD" -km "$KEYMAP"

echo
echo "Firmware: $REPO/$(echo "$KEYBOARD" | tr / _)_$KEYMAP.uf2"
