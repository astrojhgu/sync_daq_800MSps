#set_clock_groups -name pl_clk_vs_clk_200 -asynchronous -group [get_clocks {pl_clk_clk_p[0]}] -group [get_clocks -of_objects [get_pins top_design_i/clk_wiz_1/inst/mmcme4_adv_inst/CLKOUT0]]

#set_clock_groups -name pl_clk_vs_clk_200 -asynchronous -group [get_clocks pl_refclk] -group [get_clocks clk_200] -group [get_clocks pl_sysref]

#set_property CLOCK_DEDICATED_ROUTE FALSE [get_nets top_design_i/clk_wiz_1/inst/clkin1_ibufds/O]
set_property CLOCK_DEDICATED_ROUTE BACKBONE [get_nets {top_design_i/util_ds_buf_1/U0/BUFG_O[0]}]

set_clock_groups -name adc_clocks -asynchronous -group [get_clocks *RFADC?_CLK*] -group [get_clocks pl_refclk] -group [get_clocks pl_sysref] -group [get_clocks -of_objects [get_pins top_design_i/clk_wiz_0/inst/mmcme4_adv_inst/CLKOUT0]] -group [get_clocks -of_objects [get_pins top_design_i/clk_wiz_0/inst/mmcme4_adv_inst/CLKFBOUT]] -group [get_clocks -of_objects [get_pins {top_design_i/gig_ethernet_pcs_pma_0/inst/pcs_pma_block_i/transceiver_inst/top_design_gig_ethernet_pcs_pma_0_0_gt_i/inst/gen_gtwizard_gtye4_top.top_design_gig_ethernet_pcs_pma_0_0_gt_gtwizard_gtye4_inst/gen_gtwizard_gtye4.gen_channel_container[2].gen_enabled_channel.gtye4_channel_wrapper_inst/channel_inst/gtye4_channel_gen.gen_gtye4_channel_inst[0].GTYE4_CHANNEL_PRIM_INST/TXOUTCLK}]]




set_clock_groups -asynchronous -group [get_clocks {txoutclk_out[0]}] -group [get_clocks clk_pl_1]

set_property C_CLK_INPUT_FREQ_HZ 300000000 [get_debug_cores dbg_hub]
set_property C_ENABLE_CLK_DIVIDER false [get_debug_cores dbg_hub]
set_property C_USER_SCAN_CHAIN 1 [get_debug_cores dbg_hub]
connect_debug_port dbg_hub/clk [get_nets clk]
