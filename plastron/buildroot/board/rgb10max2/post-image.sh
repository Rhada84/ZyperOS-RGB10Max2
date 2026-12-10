#!/bin/sh
# Assemble out/rgb10max2-sdcard.img: the R36S's way (board/r36s/post-image.sh),
# with the RGB10 Max 2's boot script, device tree, overlay and settings file.
# Its bootloader is the Pixel 2's, made by make bootloader; the Max 2's own
# firmware boots from the same RK3326 U-Boot family (docs/devices/
# rgb10max2.md, "The bootloader").
set -eu
BOARD_DIR=$(dirname "$0")

cp "$BOARD_DIR/../px2/bootloader/u-boot-px2.bin" "$BINARIES_DIR/"
cp "$BOARD_DIR/rgb10max2-boot.txt" "$BINARIES_DIR/"
cp "$BOARD_DIR"/overlays/panel-*.dtbo "$BINARIES_DIR/"
# boot.scr (with its own tail, board/rgb10max2/boot-slots.cmd), bootstate.txt,
# genimage, and root B as partition 4
sh "$BR2_EXTERNAL_PX2_PATH/board/zyperos/post-image-slots.sh" "$BOARD_DIR" "$BOARD_DIR/boot-slots.cmd"
