// SPDX-License-Identifier: (GPL-2.0+ OR MIT)
/*
 * Copyright (c) 2017 Amlogic, Inc. All rights reserved.
 */

#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/of.h>
#include <linux/io.h>
#include <linux/err.h>
#include <linux/pm_runtime.h>
#include <linux/delay.h>
#include <linux/reset.h>
#include <linux/usb/phy.h>
#include <linux/amlogic/usb-gxl.h>

#define	phy_to_amlusb(x)	container_of((x), struct amlogic_usb, phy)

static void amlogic_new_usb2_get_regs(struct amlogic_usb *phy, int port,
				      struct u2p_aml_regs_t *regs)
{
	int j;

	for (j = 0; j < 3; j++)
		regs->u2p_r[j] = phy->regs + port * PHY_REGISTER_SIZE + 4 * j;
}

static int amlogic_new_usb2_init(struct usb_phy *x)
{
	struct amlogic_usb *phy = phy_to_amlusb(x);
	struct u2p_aml_regs_t u2p_aml_regs;
	union u2p_r0_t reg0;
	static bool reset_done;
	int i;

	if (phy->suspend_flag) {
		phy->suspend_flag = 0;
		for (i = 0; i < phy->portnum; i++) {
			amlogic_new_usb2_get_regs(phy, i, &u2p_aml_regs);
			reg0.d32 = readl(u2p_aml_regs.u2p_r[0]);
			reg0.b.por = 0;
			writel(reg0.d32, u2p_aml_regs.u2p_r[0]);
		}
		return 0;
	}

	if (!reset_done) {
		reset_done = true;
		reset_control_reset(phy->reset);
	}

	for (i = 0; i < phy->portnum; i++) {
		amlogic_new_usb2_get_regs(phy, i, &u2p_aml_regs);

		reg0.d32 = readl(u2p_aml_regs.u2p_r[0]);
		reg0.b.por = 1;
		reg0.b.dmpulldown = 1;
		reg0.b.dppulldown = 1;
		if (i == 1)
			reg0.b.idpullup = 1;
		writel(reg0.d32, u2p_aml_regs.u2p_r[0]);

		udelay(500);

		reg0.d32 = readl(u2p_aml_regs.u2p_r[0]);
		reg0.b.por = 0;
		writel(reg0.d32, u2p_aml_regs.u2p_r[0]);
	}

	return 0;
}

static int amlogic_new_usb2_suspend(struct usb_phy *x, int suspend)
{
	return 0;
}

static void amlogic_new_usb2phy_shutdown(struct usb_phy *x)
{
	struct amlogic_usb *phy = phy_to_amlusb(x);
	struct u2p_aml_regs_t u2p_aml_regs;
	union u2p_r0_t reg0;
	int i;

	phy->suspend_flag = 1;
	for (i = phy->portnum - 1; i >= 0; i--) {
		amlogic_new_usb2_get_regs(phy, i, &u2p_aml_regs);
		reg0.d32 = readl(u2p_aml_regs.u2p_r[0]);
		reg0.b.por = 1;
		writel(reg0.d32, u2p_aml_regs.u2p_r[0]);
	}
}

static int amlogic_new_usb2_probe(struct platform_device *pdev)
{
	struct amlogic_usb *phy;
	struct device *dev = &pdev->dev;
	struct resource *phy_mem;
	void __iomem *phy_base;
	u32 portnum = 0;

	of_property_read_u32(dev->of_node, "portnum", &portnum);
	if (!portnum) {
		dev_err(dev, "This phy has no usb port\n");
		return -ENODEV;
	}

	phy_mem = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	phy_base = devm_ioremap_resource(dev, phy_mem);
	if (IS_ERR(phy_base))
		return PTR_ERR(phy_base);

	phy = devm_kzalloc(dev, sizeof(*phy), GFP_KERNEL);
	if (!phy)
		return -ENOMEM;

	phy->reset = devm_reset_control_get_optional_exclusive(dev, NULL);
	if (IS_ERR(phy->reset))
		return dev_err_probe(dev, PTR_ERR(phy->reset),
				     "failed to get reset\n");

	dev_info(dev, "USB2 phy probe:phy_mem:0x%lx, iomap phy_base:0x%lx\n",
		 (unsigned long)phy_mem->start, (unsigned long)phy_base);

	phy->dev		= dev;
	phy->regs		= phy_base;
	phy->portnum		= portnum;
	phy->suspend_flag	= 0;
	phy->phy.dev		= phy->dev;
	phy->phy.label		= "amlogic-usbphy2";
	phy->phy.init		= amlogic_new_usb2_init;
	phy->phy.set_suspend	= amlogic_new_usb2_suspend;
	phy->phy.shutdown	= amlogic_new_usb2phy_shutdown;
	phy->phy.type		= USB_PHY_TYPE_USB2;

	usb_add_phy_dev(&phy->phy);

	platform_set_drvdata(pdev, phy);

	pm_runtime_enable(phy->dev);

	return 0;
}

static int amlogic_new_usb2_remove(struct platform_device *pdev)
{
	struct amlogic_usb *phy = platform_get_drvdata(pdev);

	pm_runtime_disable(phy->dev);
	usb_remove_phy(&phy->phy);

	return 0;
}

static const struct of_device_id amlogic_gxl_usb2_id_table[] = {
	{ .compatible = "amlogic, amlogic-new-usb2" },
	{ .compatible = "amlogic,amlogic-new-usb2" },
	{}
};
MODULE_DEVICE_TABLE(of, amlogic_gxl_usb2_id_table);

static struct platform_driver amlogic_new_usb2_driver = {
	.probe		= amlogic_new_usb2_probe,
	.remove		= amlogic_new_usb2_remove,
	.driver		= {
		.name	= "amlogic-new-usb2",
		.owner	= THIS_MODULE,
		.of_match_table = amlogic_gxl_usb2_id_table,
	},
};

int __init amlogic_new_usb2_driver_init(void)
{
	return platform_driver_register(&amlogic_new_usb2_driver);
}
