/* SPDX-License-Identifier: GPL-2.0-only */

#include <boot/coreboot_tables.h>
#include <drivers/option/cfr_frontend.h>
#include <intelblocks/cfr.h>
#include <soc/cfr.h>
#include <stdbool.h>

static const struct cfr_default_override cfr_overrides[] = {
	CFR_OVERRIDE_BOOL("s0ix_enable", false),
	CFR_OVERRIDE_END,
};

static const struct sm_object touchpad_wake = SM_DECLARE_BOOL({
	.opt_name	= "touchpad_wake",
	.ui_name	= "Touchpad Wake",
	.ui_helptext	= "Enable or disable touchpad wake from sleep.\n"
			  "Disabled by default to prevent random wakeups when\n"
			  "the system is moved while sleeping.",
	.default_value	= false,
});

static struct sm_obj_form system = {
	.ui_name = "System",
	.obj_list = (const struct sm_object *[]) {
		&hyper_threading,
		&igd_dvmt,
		&igd_aperture,
		&legacy_8254_timer,
		&me_state,
		&me_state_counter,
		&disable_heci1_at_pre_boot,
		&pciexp_aspm,
		&pciexp_clk_pm,
		&pciexp_l1ss,
		&pciexp_speed,
		&s0ix_enable,
		&touchpad_wake,
		&vtd,
		&bios_lock,
		NULL
	},
};

/* KOHAKU is fanless. Preserve upstream defaults; expose bounded choices. */
#if CONFIG(BOARD_GOOGLE_KOHAKU)
static const struct sm_object kohaku_pl1 = SM_DECLARE_NUMBER({
	.opt_name = "tdp_pl1_override",
	.ui_name = "PL1 (Watts)",
	.ui_helptext = "Sustained package power. Above 15 W requires caution and adequate cooling; hardware limits apply.",
	.default_value = 12,
	.min = 5,
	.max = 25,
	.step = 1,
});

static const struct sm_object kohaku_pl2 = SM_DECLARE_NUMBER({
	.opt_name = "tdp_pl2_override",
	.ui_name = "PL2 (Watts)",
	.ui_helptext = "Peak package power. PL2 is raised to PL1 if necessary. 51 W is the upstream setting, not a sustained target.",
	.default_value = 51,
	.min = 10,
	.max = 51,
	.step = 1,
});

static const struct sm_object kohaku_tau = SM_DECLARE_ENUM({
	.opt_name = "kohaku_pl1_tau",
	.ui_name = "PL1 Time Window (Tau)",
	.ui_helptext = "Average power time constant, not a fixed turbo duration. Hardware limits apply.",
	.default_value = 0,
	.values = (const struct sm_enum_value[]) {
		{ "Auto (upstream)", 0 },
		{ "4 seconds", 4 },
		{ "8 seconds", 8 },
		{ "16 seconds", 16 },
		{ "28 seconds", 28 },
		SM_ENUM_VALUE_END,
	},
});

static const struct sm_object kohaku_wlan = SM_DECLARE_BOOL({
	.opt_name = "kohaku_wlan",
	.ui_name = "Internal WLAN (CNVi)",
	.ui_helptext = "Disable the internal Intel wireless controller and its Bluetooth interface. Reboot required.",
	.default_value = true,
});

static const struct sm_object kohaku_bt = SM_DECLARE_BOOL({
	.opt_name = "kohaku_bluetooth",
	.ui_name = "Internal Bluetooth",
	.ui_helptext = "Disable internal Bluetooth USB port. Requires WLAN enabled. Reboot required.",
	.default_value = true,
}, WITH_DEP_VALUES(&kohaku_wlan, true));

static struct sm_obj_form kohaku_power = {
	.ui_name = "KOHAKU Power",
	.obj_list = (const struct sm_object *[]) {
		&kohaku_pl1, &kohaku_pl2, &kohaku_tau, NULL,
	},
};

static struct sm_obj_form kohaku_devices = {
	.ui_name = "KOHAKU Devices",
	.obj_list = (const struct sm_object *[]) {
		&kohaku_wlan, &kohaku_bt, NULL,
	},
};
#endif

static struct sm_obj_form *sm_root[] = {
	&system,
#if CONFIG(BOARD_GOOGLE_KOHAKU)
	&kohaku_power,
	&kohaku_devices,
#endif
	NULL
};

void mb_cfr_setup_menu(struct lb_cfr *cfr_root)
{
	cfr_register_overrides(cfr_overrides);
	cfr_write_setup_menu(cfr_root, sm_root);
}
