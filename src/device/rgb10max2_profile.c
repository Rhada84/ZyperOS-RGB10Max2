/* SPDX-License-Identifier: GPL-3.0-only */
/* The Powkiddy RGB10 Max 2 as a profile (src/device/profile.h): a start,
 * from one unit's first test cards (docs/devices/rgb10max2.md says what is
 * tried and what is not). The R36S's chip and board family, the RK3326 with
 * its Mali-G31 and the RK817 for power and sound, and its joypad (the
 * device tree names it r36s_Gamepad), so its keys, levels and core options
 * are the R36S's; what is its own is the panel: 5 in 16:9, 480x854 as it
 * scans (an ST7701S on two DSI lanes, mounted turned like the Pixel 2's),
 * seen 854x480.
 *
 * The buttons are the R36S's table, FN included: whether the Max 2 prints
 * MENU or FN on its menu key, and which keys it has, was not read from a
 * unit's case yet, so each is what the keys it sends are named in that
 * table. No 3D drawing (.model NULL) until someone measures one. */
#include "profile.h"
#include "rgb10max2_input.h"
#include "r36s_levels.h"     /* R36S_BOOST_VOL_CELLS: the R36S's levels */

/* Its core options (src/device/rgb10max2_coreopts.c, the R36S's), linked in its build alone */
extern const dev_default dev_coreopts_rgb10max2[];

static const dev_button rgb10max2_buttons[] = {
	{ IN_UP,     "UP",     DEV_CAP_DPAD,     DEV_ICON_NONE, 0 },
	{ IN_DOWN,   "DOWN",   DEV_CAP_DPAD,     DEV_ICON_NONE, 0 },
	{ IN_LEFT,   "LEFT",   DEV_CAP_DPAD,     DEV_ICON_NONE, 0 },
	{ IN_RIGHT,  "RIGHT",  DEV_CAP_DPAD,     DEV_ICON_NONE, 0 },
	{ IN_ACCEPT, "A",      DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_BACK,   "B",      DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_X,      "X",      DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_Y,      "Y",      DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_L1,     "L1",     DEV_CAP_SHOULDER, DEV_ICON_NONE, 0 },
	{ IN_R1,     "R1",     DEV_CAP_SHOULDER, DEV_ICON_NONE, 0 },
	{ IN_L2,     "L2",     DEV_CAP_SHOULDER, DEV_ICON_NONE, 0 },
	{ IN_R2,     "R2",     DEV_CAP_SHOULDER, DEV_ICON_NONE, 0 },
	/* The sticks, pressed: drawn as the stick, its name on it */
	{ IN_L3,     "L3",     DEV_CAP_STICK,    DEV_ICON_NONE, 0 },
	{ IN_R3,     "R3",     DEV_CAP_STICK,    DEV_ICON_NONE, 0 },
	/* Round blank keys, the words printed on the body under them: the
	 * glyph is the word */
	{ IN_SELECT, "SELECT", DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_START,  "START",  DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	/* FN, printed over a round blank key */
	{ IN_MENU,   "FN",     DEV_CAP_ROUND,    DEV_ICON_NONE, 0 },
	{ IN_VOLUP,  "VOL+",   DEV_CAP_ROCKER,   DEV_ICON_NONE, 0 },
	{ IN_VOLDN,  "VOL-",   DEV_CAP_ROCKER,   DEV_ICON_NONE, 0 },
	{ IN_POWER,  "POWER",  DEV_CAP_PILL,     DEV_ICON_NONE, 0 },
};

/* The RK3326's two sensors as px30.dtsi names their zones, as on the
 * Pixel 2 */
static const char *const rgb10max2_zones[] = { "soc-thermal", "gpu-thermal", NULL };

const device_profile device_profile_rgb10max2 = {
	.id = "rgb10max2",
	.name = "RGB10 Max 2",
	.short_name = "Max 2",
	/* ROCKNIX's RK3326 patches; its device tree is the Max 2's own, made from
	 * a Zenith card's mainline-style one and the maker's vendor tree */
	.kernel = { "ROCKNIX", "Zenith" },
	.userdata = "rgb10max2",
	.boot_label = "MAX2BOOT",
	.screen = {
		/* 480x854 as it scans (the vendor tree's panel-timings, 480 by 854;
		 * its mode as the kernel reports it), mounted turned: the picture
		 * is turned 270 as the Pixel 2's, whose portrait panel it is the
		 * shape of (the launcher turns the picture by the mode). Its glass:
		 * 5 in at 16:9, 110.7 x 62.3 mm computed from the diagonal, not
		 * measured. */
		.panel_w = 480, .panel_h = 854, .turn = 270,
		.active_w_mm = 110.7f, .active_h_mm = 62.3f,
		.aspect_w = 427, .aspect_h = 240,   /* 854:480, 16:9 to the pixel */
		.still = true,
	},
	.chords = {
		.bright = DEV_BRIGHT_MENU_VOL,
		.menu_on_release = true,
		.lr2_taps = false,
		.home_chord = true,
		.battery_chord = false,
		.stick_dpad = true,
	},
	.input = RGB10MAX2_INPUT,
	.sdl_pad = RGB10MAX2_SDL_PAD,
	.buttons = rgb10max2_buttons,
	.n_buttons = (int)(sizeof rgb10max2_buttons / sizeof rgb10max2_buttons[0]),
	.model = NULL,   /* no drawing yet (docs/porting.md, step 5) */
	/* What the Max 2 has is listed here as tried on one: a feature is on
	 * when it was tried on the handheld, not before. Bluetooth is on for the
	 * test card that has it (its RTL8723BU, a USB adapter: plastron's
	 * board/rgb10max2/rootfs-overlay/etc/init.d/bluetooth); not tried yet */
	.bluetooth = true,
	/* The Pixel 2's GPU and driver (Panfrost on the Mali-G31): the old
	 * screens' pass and the GPU consoles as there; not yet tried on a Max 2 */
	.gpu_shaders = true,
	.gpu_frames = true,
	.coreopts = dev_coreopts_rgb10max2,
	/* Not read from a unit: the R36S's one speaker */
	.speaker_mono = true,
	.boost_vol_cells = R36S_BOOST_VOL_CELLS,
	/* None: its tree has no pwm-vibrator */
	.rumble = false,
	/* rocknix-singleadc-joypad, the Pixel 2's driver, with its sticks'
	 * gains in sysfs (src/stickcal.h) */
	.stick_gains = true,
	/* Off until tried: NES Player 2 and the Link Cable need the OTG port and
	 * a Wi-Fi adapter or a cable that were not tried on a Max 2 */
	.player2 = false,
	.link_wifi = false,
	.link_cable = false,
	.usb_shared_port = true,
	/* The PX30 VOP's gamma table, as the Pixel 2's (the same display block);
	 * its tree has the table's register (rgb10max2's dts, &vopb), the colours
	 * are not tried */
	.screen_colors = true,
	/* No side lights until its light is tried (its tree keeps the red
	 * "status" LED of the stock tree) */
	.side_lights = 0,
	/* None built in that works: its own Wi-Fi has no driver; a USB adapter
	 * on the OTG port (a Realtek RTL8188FTV worked on the XF35H port, the
	 * same system), not tried on a Max 2 */
	.wifi = DEV_WIFI_ADAPTER,
	.thermal_zones = rgb10max2_zones,
	/* None until a Max 2's cutoff is measured: the level's rule alone */
	.batt_empty_mv = 0,
};
