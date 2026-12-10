#!/bin/sh
# The RGB10 Max 2's Wi-Fi: its RTL8723BU (USB 0bda:b720, behind the hub on the
# OTG port; docs/devices/rgb10max2.md, "Wi-Fi") loads rtlwifi/rtl8723bu_nic.bin
# through rtl8xxxu, and Buildroot's RTL_81XX list does not install it (the
# first test card: "Direct firmware load for rtlwifi/rtl8723bu_nic.bin failed
# with error -2"). It is in the linux-firmware tarball Buildroot has already
# unpacked, so it is taken from there instead of being put in this repository.
set -eu
SRC=$(ls -d "$BUILD_DIR"/linux-firmware-*/rtlwifi/rtl8723bu_nic.bin 2> /dev/null | head -n 1 || true)
if [ -z "$SRC" ]; then
	echo "post-build-firmware: rtl8723bu_nic.bin not found under $BUILD_DIR/linux-firmware-*" >&2
	exit 1
fi
install -D -m 644 "$SRC" "$TARGET_DIR/lib/firmware/rtlwifi/rtl8723bu_nic.bin"
echo "post-build-firmware: installed $(basename "$SRC") for the RGB10 Max 2's Wi-Fi"

# Its Bluetooth is the same chip: btrtl loads rtl_bt/rtl8723b_fw.bin (the
# config file beside it is optional, as the first dArkOS4clone log shows)
BT=$(ls -d "$BUILD_DIR"/linux-firmware-*/rtl_bt/rtl8723b_fw.bin 2> /dev/null | head -n 1 || true)
if [ -z "$BT" ]; then
	echo "post-build-firmware: rtl8723b_fw.bin not found under $BUILD_DIR/linux-firmware-*" >&2
	exit 1
fi
install -D -m 644 "$BT" "$TARGET_DIR/lib/firmware/rtl_bt/rtl8723b_fw.bin"
echo "post-build-firmware: installed $(basename "$BT") for the RGB10 Max 2's Bluetooth"
