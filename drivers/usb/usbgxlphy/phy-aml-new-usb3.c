// SPDX-License-Identifier: (GPL-2.0+ OR MIT)
/*
 * Copyright (c) 2017 Amlogic, Inc. All rights reserved.
 */

#include <linux/module.h>
#include <linux/io.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/of.h>
#include <linux/err.h>
#include <linux/pm_runtime.h>
#include <linux/usb/phy.h>
#include <linux/amlogic/usb-gxl.h>

#define	phy_to_amlusb(x)	container_of((x), struct amlogic_usb, phy)

static int amlogic_new_usb3_suspend(struct usb_phy *x, int suspend)
{
	return 0;
}

static void amlogic_new_usb3phy_shutdown(struct usb_phy *x)
{
	struct amlogic_usb *phy = phy_to_amlusb(x);

	phy->suspend_flag = 1;
}

static int amlogic_new_usb3_init(struct usb_phy *x)
{
	struct amlogic_usb *phy = phy_to_amlusb(x);
	struct usb_aml_regs_t usb_aml_regs;
	union usb_r1_t r1 = {.d32 = 0};
	union usb_r5_t r5 = {.d32 = 0};
	int i;

	if (phy->suspend_flag) {
		phy->suspend_flag = 0;
		return 0;
	}

	for (i = 0; i < 7; i++)
		usb_aml_regs.usb_r[i] = phy->regs + 4 * i;

	r1.d32 = readl(usb_aml_regs.usb_r[1]);
	r1.b.u3h_fladj_30mhz_reg = 0x20;
	writel(r1.d32, usb_aml_regs.usb_r[1]);

	r5.d32 = readl(usb_aml_regs.usb_r[5]);
	r5.b.iddig_en0 = 1;
	r5.b.iddig_en1 = 1;
	r5.b.iddig_th = 255;
	writel(r5.d32, usb_aml_regs.usb_r[5]);

	return 0;
}

static int amlogic_new_usb3_probe(struct platform_device *pdev)
{
	struct amlogic_usb *phy;
	struct device *dev = &pdev->dev;
	struct resource *phy_mem;
	void __iomem *phy_base;
	u32 portnum = 0;

	of_property_read_u32(dev->of_node, "portnum", &portnum);

	phy_mem = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	phy_base = devm_ioremap_resource(dev, phy_mem);
	if (IS_ERR(phy_base))
		return PTR_ERR(phy_base);

	phy = devm_kzalloc(dev, sizeof(*phy), GFP_KERNEL);
	if (!phy)
		return -ENOMEM;

	dev_info(dev, "USB3 phy probe:phy_mem:0x%lx, iomap phy_base:0x%lx\n",
		 (unsigned long)phy_mem->start, (unsigned long)phy_base);

	phy->dev		= dev;
	phy->regs		= phy_base;
	phy->portnum		= portnum;
	phy->suspend_flag	= 0;
	phy->phy.dev		= phy->dev;
	phy->phy.label		= "amlogic-usbphy3";
	phy->phy.init		= amlogic_new_usb3_init;
	phy->phy.set_suspend	= amlogic_new_usb3_suspend;
	phy->phy.shutdown	= amlogic_new_usb3phy_shutdown;
	phy->phy.type		= USB_PHY_TYPE_USB3;

	usb_add_phy_dev(&phy->phy);

	platform_set_drvdata(pdev, phy);

	pm_runtime_enable(phy->dev);

	return 0;
}

static int amlogic_new_usb3_remove(struct platform_device *pdev)
{
	struct amlogic_usb *phy = platform_get_drvdata(pdev);

	pm_runtime_disable(phy->dev);
	usb_remove_phy(&phy->phy);

	return 0;
}

static const struct of_device_id amlogic_gxl_usb3_id_table[] = {
	{ .compatible = "amlogic, amlogic-new-usb3" },
	{ .compatible = "amlogic,amlogic-new-usb3" },
	{}
};
MODULE_DEVICE_TABLE(of, amlogic_gxl_usb3_id_table);

static struct platform_driver amlogic_new_usb3_driver = {
	.probe		= amlogic_new_usb3_probe,
	.remove		= amlogic_new_usb3_remove,
	.driver		= {
		.name	= "amlogic-new-usb3",
		.owner	= THIS_MODULE,
		.of_match_table = amlogic_gxl_usb3_id_table,
	},
};

int __init amlogic_new_usb3_driver_init(void)
{
	return platform_driver_register(&amlogic_new_usb3_driver);
}
