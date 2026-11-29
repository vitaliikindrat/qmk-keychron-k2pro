# Keychron K2 Pro (ANSI) — QMK keymap

Linux and Mac base layers (the side switch picks one), and the helix NAV layer from the
Keyball44 / Cornix maps on Caps Lock: tap = Esc, hold = NAV.

![keymap](keymap-drawer/k2pro.svg)

Mainline QMK has no K2 Pro. This builds against Keychron's fork, which also keeps
Bluetooth working:

    git clone --depth 1 -b wireless_playground --recurse-submodules --shallow-submodules \
        https://github.com/Keychron/qmk_firmware ~/qmk_keychron
    ./build.sh rgb      # or: white   → firmware/keychron_k2_pro_ansi_<variant>_vitalii.bin

## Flash

Bootloader: unplug, hold Esc, plug the cable in (switch on Cable). It shows up as
`0483:df11` (STM32 DFU).

    # once, before the first flash: keep the factory firmware
    nix shell nixpkgs#dfu-util -c dfu-util -a 0 -d 0483:df11 -s 0x08000000:262144 -U stock-backup/stock.bin
    nix shell nixpkgs#dfu-util -c dfu-util -a 0 -d 0483:df11 -s 0x08000000:leave -D firmware/keychron_k2_pro_ansi_rgb_vitalii.bin

Drawing: `nix shell nixpkgs#keymap-drawer -c keymap draw keymap-drawer/k2pro.yaml > keymap-drawer/k2pro.svg`
(hand-written yaml, change it together with `keymap/keymap.c`).
