/* SPDX-License-Identifier: (GPL-2.0+ OR MIT) */
/*
 * GXBB/GXL clock IDs: the mainline DT binding plus the internal muxes
 * and dividers, which the vendor drivers reference from DT.
 */

#ifndef __AMLOGIC_GXL_CLKC_H
#define __AMLOGIC_GXL_CLKC_H

#include <dt-bindings/clock/gxbb-clkc.h>

/* ID 1 is unused (it was used by the non-existing CLKID_CPUCLK before) */
#define CLKID_MPEG_SEL		  10
#define CLKID_MPEG_DIV		  11
#define CLKID_SAR_ADC_DIV	  99
#define CLKID_MALI_0_DIV	  101
#define CLKID_MALI_1_DIV	  104
#define CLKID_CTS_AMCLK_SEL	  108
#define CLKID_CTS_AMCLK_DIV	  109
#define CLKID_CTS_MCLK_I958_SEL	  111
#define CLKID_CTS_MCLK_I958_DIV	  112
#define CLKID_32K_CLK_SEL	  115
#define CLKID_32K_CLK_DIV	  116
#define CLKID_SD_EMMC_A_CLK0_SEL  117
#define CLKID_SD_EMMC_A_CLK0_DIV  118
#define CLKID_SD_EMMC_B_CLK0_SEL  120
#define CLKID_SD_EMMC_B_CLK0_DIV  121
#define CLKID_SD_EMMC_C_CLK0_SEL  123
#define CLKID_SD_EMMC_C_CLK0_DIV  124
#define CLKID_VPU_0_DIV		  127
#define CLKID_VPU_1_DIV		  130
#define CLKID_VAPB_0_DIV	  134
#define CLKID_VAPB_1_DIV	  137
#define CLKID_HDMI_PLL_PRE_MULT	  141
#define CLKID_MPLL0_DIV		  142
#define CLKID_MPLL1_DIV		  143
#define CLKID_MPLL2_DIV		  144
#define CLKID_MPLL_PREDIV	  145
#define CLKID_FCLK_DIV2_DIV	  146
#define CLKID_FCLK_DIV3_DIV	  147
#define CLKID_FCLK_DIV4_DIV	  148
#define CLKID_FCLK_DIV5_DIV	  149
#define CLKID_FCLK_DIV7_DIV	  150
#define CLKID_VDEC_1_SEL	  151
#define CLKID_VDEC_1_DIV	  152
#define CLKID_VDEC_HEVC_SEL	  154
#define CLKID_VDEC_HEVC_DIV	  155
#define CLKID_GEN_CLK_SEL	  157
#define CLKID_GEN_CLK_DIV	  158
#define CLKID_FIXED_PLL_DCO	  160
#define CLKID_HDMI_PLL_DCO	  161
#define CLKID_HDMI_PLL_OD	  162
#define CLKID_HDMI_PLL_OD2	  163
#define CLKID_SYS_PLL_DCO	  164
#define CLKID_GP0_PLL_DCO	  165
#define CLKID_VID_PLL_SEL	  167
#define CLKID_VID_PLL_DIV	  168
#define CLKID_VCLK_SEL		  169
#define CLKID_VCLK2_SEL		  170
#define CLKID_VCLK_INPUT	  171
#define CLKID_VCLK2_INPUT	  172
#define CLKID_VCLK_DIV		  173
#define CLKID_VCLK2_DIV		  174
#define CLKID_VCLK_DIV2_EN	  177
#define CLKID_VCLK_DIV4_EN	  178
#define CLKID_VCLK_DIV6_EN	  179
#define CLKID_VCLK_DIV12_EN	  180
#define CLKID_VCLK2_DIV2_EN	  181
#define CLKID_VCLK2_DIV4_EN	  182
#define CLKID_VCLK2_DIV6_EN	  183
#define CLKID_VCLK2_DIV12_EN	  184
#define CLKID_CTS_ENCI_SEL	  195
#define CLKID_CTS_ENCP_SEL	  196
#define CLKID_CTS_VDAC_SEL	  197
#define CLKID_HDMI_TX_SEL	  198
#define CLKID_HDMI_SEL		  203
#define CLKID_HDMI_DIV		  204

#endif /* __AMLOGIC_GXL_CLKC_H */
