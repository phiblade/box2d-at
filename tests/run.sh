#!/bin/sh
set -eu
cd "$(dirname "$0")"
for profile in --debug --release; do
    ap build "$profile"
    ./bin/main
done
