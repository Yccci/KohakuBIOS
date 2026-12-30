/* SPDX-License-Identifier: GPL-2.0-only */

#include <delay.h>
#include <gpio.h>
#include <baseboard/variants.h>
#include <console/console.h>
#include <device/device.h>
#include <option.h>
#include <soc/pci_devs.h>
#include <soc/soc_chip.h>
#include <static.h>

static bool kohaku_wlan_enabled(void)
{
	return get_uint_option("kohaku_wlan", 1) != 0;
}

static bool kohaku_bt_enabled(void)
{
	return kohaku_wlan_enabled() && get_uint_option("kohaku_bluetooth", 1) != 0;
}

/* The Hatch FSP callback invokes this before USB and CNVi UPDs are populated. */
void variant_devtree_update(void)
{
	config_t *config = config_of_soc();
	struct device *wlan = pcidev_path_on_root(PCH_DEVFN_CNViWIFI);
	struct device *bt = DEV_PTR(usb2_port10);

	if (!kohaku_wlan_enabled() && wlan)
		wlan->enabled = 0;

	if (!kohaku_bt_enabled()) {
		/* Port index 9 is the dedicated internal BT port on KOHAKU. */
		config->usb2_ports[9].enable = 0;
		config->CnviBtCore = 0;
		config->CnviBtAudioOffload = 0;
		if (bt)
			bt->enabled = 0;
	}
	printk(BIOS_INFO, "KOHAKU wireless: WLAN=%u BT=%u\n",
	       kohaku_wlan_enabled(), kohaku_bt_enabled());
}

void variant_final(void)
{
	/*
	 * Enable power to FPMCU, wait for power rail to stabilize,
	 * and then deassert FPMCU reset.
	 * Waiting for the power rail to stabilize can take a while,
	 * a minimum of 400us on Kohaku.
	 */
	gpio_output(GPP_C11, 1);
	mdelay(1);
	gpio_output(GPP_A12, 1);

	/* Keep the existing active-low Bluetooth disable signal asserted. */
	if (!kohaku_bt_enabled())
		gpio_output(GPP_C14, 0);
}
