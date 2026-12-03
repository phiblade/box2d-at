#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
for profile in --debug --release; do
    set -- tests/main.at "$profile" --package tests tests --package box2d src --dep tests box2d box2d -o "$out/main"
    for flag in $(pkg-config --cflags box2d); do set -- "$@" --cc-arg "$flag"; done
    for flag in $(pkg-config --libs box2d); do set -- "$@" --link-arg "$flag"; done
    "${AT:-at}" "$@"
    "$out/main"
done
