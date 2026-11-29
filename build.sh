#!/usr/bin/env bash
# Build the keymap in QMK's build container, against Keychron's QMK fork
# (branch wireless_playground, cloned to ~/qmk_keychron). Usage: ./build.sh [rgb|white]...
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
qmk=${QMK_KEYCHRON:-$HOME/qmk_keychron}
deps=$HOME/.cache/qmk-keychron-py   # python module the old tree wants and the image lacks
mkdir -p "$deps" "$here/firmware"
run() {
    docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp -e QMK_USERSPACE= -e PYTHONPATH=/pydeps -w /qmk_firmware \
        -v "$deps":/pydeps -v "$qmk":/qmk_firmware -v "$here":"$here":ro \
        ghcr.io/qmk/qmk_cli:latest "$@"
}
[ -f "$deps/appdirs.py" ] || curl -fsSL https://raw.githubusercontent.com/ActiveState/appdirs/1.4.4/appdirs.py -o "$deps/appdirs.py"
for v in "${@:-rgb white}"; do
    for variant in $v; do
        ln -sfn "$here/keymap" "$qmk/keyboards/keychron/k2_pro/ansi/$variant/keymaps/vitalii"
        run make "keychron/k2_pro/ansi/$variant:vitalii" SKIP_GIT=yes
        cp "$qmk/keychron_k2_pro_ansi_${variant}_vitalii.bin" "$here/firmware/"
    done
done
