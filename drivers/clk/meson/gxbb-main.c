// SPDX-License-Identifier: (GPL-2.0+ OR MIT)

#include <linux/module.h>
#include <linux/amlogic/module_merge.h>
#include "gxbb-main.h"

static int __init gxbb_main_init(void)
{
	call_sub_init(gxbb_init);
	call_sub_init(gxbb_aoclk_init);
	return 0;
}

static void __exit gxbb_main_exit(void)
{
	gxbb_exit();
	gxbb_aoclk_exit();
}

module_init(gxbb_main_init);
module_exit(gxbb_main_exit);

MODULE_LICENSE("GPL v2");
