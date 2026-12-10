/* SPDX-License-Identifier: GPL-3.0-only */
/* The Powkiddy RGB10 Max 2: the R36S's device file (src/device/r36s.c, which
 * says what the R36S has of its own and what its file takes from the Pixel
 * 2's), with what tells the Max 2 apart (docs/devices/rgb10max2.md):
 *
 * - its folder on the card, .userdata/rgb10max2;
 * - its panel: 480x854 portrait as it scans, mounted turned like the Pixel
 *   2's, and seen 854x480. pixel2.c turns the picture by the panel's mode
 *   (a portrait mode is turned -90), and puts it on the panel at the size
 *   RK_OUT_WIDE x RK_OUT_HIGH, which is the Pixel 2's and the R36S's 640x480 unless
 *   said: here 854x480, the 16:9 canvas (src/canvas.h) scaled to it.
 *
 * Its keys, levels, charger line, jack and OTG port are the R36S's: the same
 * joypad driver, RK817 and charger line in its tree. Nothing in this file
 * was run on more than one unit. */
#define RK_ID            "rgb10max2"
#define RK_OUT_WIDE         854
#define RK_OUT_HIGH         480

#include "r36s.c"
