/* SPDX-License-Identifier: GPL-3.0-only */
/* The RGB10 Max 2's build and card (src/device/build.h): the R36S's, which is
 * the Pixel 2's with the A35's baseline: aarch64, its Diatom port the R36S's
 * (diatom/port/r36s.c, which takes its picture's size from the panel's
 * mode), and the card MBR with MAX2BOOT at 1, root A at 2, games at 3 and
 * root B at 4 (plastron's board/rgb10max2/genimage.cfg and
 * board/zyperos/post-image-slots.sh).
 *
 * Its helpers are the R36S's. Its platform layer is its own file around the
 * R36S's (src/device/rgb10max2.c) for its folder and its picture's size. */
#include "build.h"

const dev_build device_build_rgb10max2 = {
	.id = "rgb10max2",
	.arch = "aarch64",
	.mcpu = "cortex-a53",
	.cpu = "cortex-a35",
	.backend = "rgb10max2",
	.diatom_port = "r36s",
	.table = "mbr",
	.part_boot = 1,
	.part_root_a = 2,
	.part_root_b = 4,
	.part_games = 3,
	.helpers = DEV_HELPER_PORTKEYS | DEV_HELPER_ZYHOME | DEV_HELPER_UPDATE | DEV_HELPER_P2D |
	           DEV_HELPER_PORTS | DEV_HELPER_P8FX,
	/* Its 480x854 panel turned, seen 854x480: the Shader list's pictures at
	 * that size, which no handheld had before (res/shaderdemo/854x480 is
	 * not made yet: the list shows black until it is, docs/porting.md,
	 * step 2) */
	.shaderdemo = "854x480",
	/* The R36S's joypad driver's gain for each direction */
	.sticks = "rocknix",
};
