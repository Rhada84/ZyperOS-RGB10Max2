/* SPDX-License-Identifier: GPL-3.0-only */
/* The RGB10 Max 2's core options (src/device/profile.h, coreopts): the
 * R36S's, which are the Pixel 2's without rumble (src/device/r36s_coreopts.c
 * says why). Its chip, GPU and panel class are theirs, and nothing is
 * measured on a Max 2 yet. Linked in this build alone (mk/cross.mk takes
 * src/device/<backend>_coreopts.c). */
/* The R36S's table under this handheld's name, as the host build links
 * every handheld's file at once */
#define dev_coreopts_r36s dev_coreopts_rgb10max2
#include "r36s_coreopts.c"
#undef dev_coreopts_r36s
