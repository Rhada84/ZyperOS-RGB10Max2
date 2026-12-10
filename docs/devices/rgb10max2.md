# Powkiddy RGB10 Max 2

A start, from one unit's first test cards. The R36S's system (see
[r36s.md](r36s.md)) with the Max 2's own device tree, boot partition and
panel. Nothing here is released: it is not in `config/devices`.

## What is tried (one unit, a test card)

- Boots, runs first-time setup and the launcher.
- Sound plays on the speaker with `zy_audio=SPK` in `rgb10max2-boot.txt`;
  on `HP` nothing came out of the speaker.
- The launcher fills the 854x480 picture (the panel scans 480x854 and the
  picture is turned 270, as on the Pixel 2).
- PortMaster's own app has the right orientation. Ports are turned by
  `sd/zyperos/launch.sh` when the mode is portrait (`HAS_PORT_TURN=1`); a
  game that still shows turned left on a unit (Super Mario Galaxy, tried with
  an earlier hand-edited launcher) was not confirmed with this build.

## Wi-Fi

Its Wi-Fi is not an RK915 (SDIO) but a Realtek RTL8723BU on USB
(`0bda:b720`, Wi-Fi and Bluetooth in one), behind a USB2.0 hub (`05e3:0608`)
on the OTG port, which runs in host mode on this board. Read from the
dArkOS4clone card's `dmesg` and `lsmod` (kernel 4.4.189) and then from a
ZyperOS test card. ZyperOS's kernel has the driver (`rtl8xxxu`); what was
missing was the firmware `rtlwifi/rtl8723bu_nic.bin`. With it lent from the
card (a script writing `/sys/module/firmware_class/parameters/path`), the
chip came up, `wlan0` joined an access point and the internet worked.
`board/rgb10max2/post-build-firmware.sh` installs it into the image from the
linux-firmware tarball (not tried: no image was built with it yet).

## Bluetooth

The same RTL8723BU, as a USB Bluetooth adapter (dArkOS4clone: `rtk_btusb`,
firmware `rtl_bt/rtl8723b_fw.bin`, its `rtl8723b_config.bin` optional). The
R36S's kernel has no Bluetooth and no rfkill, so a build with it needs a
kernel fragment (`linux-rgb10max2.fragment`: rfkill, BT with BR/EDR, RFCOMM,
HIDP and LE, btusb with the Realtek loader, uhid), BlueZ and bluealsa
(`rgb10max2_defconfig`), the firmware (`post-build-firmware.sh`) and a start
script (`rootfs-overlay/etc/init.d/bluetooth`: dbus, hci0 up, bluetoothd,
bluealsa, the Brick's without the UART attach). **None of it was run on a
unit.** Left out for now: the pairings are kept in memory (no state
partition), so a headset is paired again after each boot; Bluetooth is not
started at boot (the Brick's `device.sh` does that); and the headset's sound
path (`bt-alsa.sh`'s `.asoundrc` against the Pixel 2 audio stack and its
equalizer) was not looked at.

## What is not tried or does not work

- Buttons beyond the R36S's table, the LEDs, battery gauge, volume and
  brightness keys, sleep: not read on a Max 2.
- Charge Limit is offered by what the RK817 driver exposes, not set from here.
- The boot animation: plastron's frames are the R36S's 640x480, so none is
  shown on 854x480 until frames are made for it (`make-splash-frames.py`).
- No tutorial drawing (`.model` is NULL) and no `res/shaderdemo/854x480` set.
- The panel size in millimetres (110.7 x 62.3) is computed from 5 in at 16:9,
  not measured.

## Where the pieces come from

- `plastron/buildroot/board/rgb10max2/dts/rk3326-powkiddy-rgb10max2-zyperos.dts`:
  the compiled tree of a Zenith card's `rk3326-powkiddy-rgb10max2.dtb`, with
  the R36S ZyperOS tree's changes (watchdog, VOP gamma, boot-card tuning, DDR
  528 MHz step, DC charger) and the vendor panel (ST7701S, two DSI lanes,
  `rk3326-rgb10max2-linux.dtb`'s init sequence) converted to the
  `rocknix,generic-dsi` driver, rotated 90. Written back to source from the
  DTB (no `dtc` was available to build it where it was made: **build and boot
  it once and tell if `dtc` complains**).
- Kernel line: `fbcon=rotate:3` turns the text console with the panel.
- `src/device/rgb10max2.c`: the R36S's backend with its folder and
  `RK_OUT_WIDE x RK_OUT_HIGH` of 854x480 (`pixel2.c` used a fixed 640x480).

## Build

On a computer with Docker (the first build takes hours):

    make -C plastron rgb10max2

The card image is `out/rgb10max2-sdcard.img`. The same checks the repository
runs: `make device-files check-devicegen check-devices`.

## Naming

A build you give to others must use another name and art (TRADEMARK.md).
