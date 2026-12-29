#!/usr/bin/env bash
# Builds the app for one firmware into release/.
# Usage: scripts/build.sh official|momentum [launch]
# "launch" also installs and starts the app on a Flipper connected over USB.
set -euo pipefail

case "${1:-}" in
    official)
        index=https://update.flipperzero.one/firmware/directory.json
        out=release/kindle_click.fap
        ;;
    momentum)
        index=https://up.momentum-fw.dev/firmware/directory.json
        out=release/kindle_click_momentum.fap
        ;;
    *)
        echo "usage: $0 official|momentum [launch]" >&2
        exit 2
        ;;
esac

# Each firmware has its own SDK, so keep them apart.
export UFBT_HOME="${UFBT_ROOT:-${RUNNER_TEMP:-/tmp}}/ufbt-$1"
ufbt update --index-url="$index"
# Launching leaves no .fap in dist/, so there is nothing to copy.
if [[ "${2:-}" == launch ]]; then
    exec ufbt launch
fi
ufbt
mkdir -p release
cp dist/kindle_click.fap "$out"
