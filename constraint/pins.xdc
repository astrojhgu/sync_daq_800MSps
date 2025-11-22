set_property PACKAGE_PIN H10 [get_ports {packer_stat_led[0]}]
set_property PACKAGE_PIN G10 [get_ports {gate_on_led[0]}]
set_property PACKAGE_PIN A9 [get_ports {pps_led[0]}]
set_property PACKAGE_PIN A10 [get_ports {data_flow_led[0]}]
set_property IOSTANDARD LVCMOS33 [get_ports {packer_stat_led[0]}]
set_property IOSTANDARD LVCMOS33 [get_ports {gate_on_led[0]}]
set_property IOSTANDARD LVCMOS33 [get_ports {pps_led[0]}]
set_property IOSTANDARD LVCMOS33 [get_ports {data_flow_led[0]}]


set_property PACKAGE_PIN AG17 [get_ports {pl_clk_clk_p[0]}]
set_property IOSTANDARD LVDS [get_ports {pl_clk_clk_p[0]}]
create_clock -period 12.5 -name pl_refclk [get_ports pl_clk_clk_p]


set_property PACKAGE_PIN K12 [get_ports lpmode]
set_property IOSTANDARD LVCMOS33 [get_ports lpmode]

set_property PACKAGE_PIN J12 [get_ports modsell]
set_property IOSTANDARD LVCMOS33 [get_ports modsell]

set_property PACKAGE_PIN J11 [get_ports restl]
set_property IOSTANDARD LVCMOS33 [get_ports restl]



#set_property PACKAGE_PIN AJ16 [get_ports {clk_200_clk_p[0]}]
#set_property IOSTANDARD LVDS [get_ports {clk_200_clk_p[0]}]
#set_property IOSTANDARD LVDS [get_ports {clk_200_clk_n[0]}]
#create_clock -period 5.000 -name clk_200 [get_ports clk_200_clk_p]


set_property PACKAGE_PIN AG15 [get_ports {pl_sysref_clk_p[0]}]
set_property PACKAGE_PIN AH15 [get_ports {pl_sysref_clk_n[0]}]
set_property IOSTANDARD LVDS [get_ports {pl_sysref_clk_p[0]}]
create_clock -period 100.000 -name pl_sysref [get_ports pl_sysref_clk_p]



set_property PACKAGE_PIN M28 [get_ports gt_ref_clk_156_25_clk_p]

#set_property LOC GTYE4_CHANNEL_X0Y4 [get_cells {top_design_i/cmac_usplus_0/inst/top_design_cmac_usplus_0_0_gt_i/inst/gen_gtwizard_gtye4_top.top_design_cmac_usplus_0_0_gt_gtwizard_gtye4_inst/gen_gtwizard_gtye4.gen_channel_container[2].gen_enabled_channel.gtye4_channel_wrapper_inst/channel_inst/gtye4_channel_gen.gen_gtye4_channel_inst[0].GTYE4_CHANNEL_PRIM_INST}]
set_property LOC GTYE4_CHANNEL_X0Y4 [get_cells {top_design_i/cmac_usplus_0/inst/top_design_cmac_usplus_0_0_gt_i/inst/gen_gtwizard_gtye4_top.top_design_cmac_usplus_0_0_gt_gtwizard_gtye4_inst/gen_gtwizard_gtye4.gen_channel_container[1].gen_enabled_channel.gtye4_channel_wrapper_inst/channel_inst/gtye4_channel_gen.gen_gtye4_channel_inst[0].GTYE4_CHANNEL_PRIM_INST}]
set_property PACKAGE_PIN P33 [get_ports {gt_serial_port_0_grx_p[0]}]
set_property PACKAGE_PIN P34 [get_ports {gt_serial_port_0_grx_n[0]}]
set_property PACKAGE_PIN N30 [get_ports {gt_serial_port_0_gtx_p[0]}]
set_property PACKAGE_PIN N31 [get_ports {gt_serial_port_0_gtx_n[0]}]
#set_property LOC GTYE4_CHANNEL_X0Y5 [get_cells {top_design_i/cmac_usplus_0/inst/top_design_cmac_usplus_0_0_gt_i/inst/gen_gtwizard_gtye4_top.top_design_cmac_usplus_0_0_gt_gtwizard_gtye4_inst/gen_gtwizard_gtye4.gen_channel_container[2].gen_enabled_channel.gtye4_channel_wrapper_inst/channel_inst/gtye4_channel_gen.gen_gtye4_channel_inst[1].GTYE4_CHANNEL_PRIM_INST}]
set_property LOC GTYE4_CHANNEL_X0Y5 [get_cells {top_design_i/cmac_usplus_0/inst/top_design_cmac_usplus_0_0_gt_i/inst/gen_gtwizard_gtye4_top.top_design_cmac_usplus_0_0_gt_gtwizard_gtye4_inst/gen_gtwizard_gtye4.gen_channel_container[1].gen_enabled_channel.gtye4_channel_wrapper_inst/channel_inst/gtye4_channel_gen.gen_gtye4_channel_inst[1].GTYE4_CHANNEL_PRIM_INST}]
set_property PACKAGE_PIN M33 [get_ports {gt_serial_port_0_grx_p[1]}]
set_property PACKAGE_PIN M34 [get_ports {gt_serial_port_0_grx_n[1]}]
set_property PACKAGE_PIN L30 [get_ports {gt_serial_port_0_gtx_p[1]}]
set_property PACKAGE_PIN L31 [get_ports {gt_serial_port_0_gtx_n[1]}]
#set_property LOC GTYE4_CHANNEL_X0Y6 [get_cells {top_design_i/cmac_usplus_0/inst/top_design_cmac_usplus_0_0_gt_i/inst/gen_gtwizard_gtye4_top.top_design_cmac_usplus_0_0_gt_gtwizard_gtye4_inst/gen_gtwizard_gtye4.gen_channel_container[2].gen_enabled_channel.gtye4_channel_wrapper_inst/channel_inst/gtye4_channel_gen.gen_gtye4_channel_inst[2].GTYE4_CHANNEL_PRIM_INST}]
set_property LOC GTYE4_CHANNEL_X0Y6 [get_cells {top_design_i/cmac_usplus_0/inst/top_design_cmac_usplus_0_0_gt_i/inst/gen_gtwizard_gtye4_top.top_design_cmac_usplus_0_0_gt_gtwizard_gtye4_inst/gen_gtwizard_gtye4.gen_channel_container[1].gen_enabled_channel.gtye4_channel_wrapper_inst/channel_inst/gtye4_channel_gen.gen_gtye4_channel_inst[2].GTYE4_CHANNEL_PRIM_INST}]
set_property PACKAGE_PIN K33 [get_ports {gt_serial_port_0_grx_p[2]}]
set_property PACKAGE_PIN K34 [get_ports {gt_serial_port_0_grx_n[2]}]
set_property PACKAGE_PIN J30 [get_ports {gt_serial_port_0_gtx_p[2]}]
set_property PACKAGE_PIN J31 [get_ports {gt_serial_port_0_gtx_n[2]}]
#set_property LOC GTYE4_CHANNEL_X0Y7 [get_cells {top_design_i/cmac_usplus_0/inst/top_design_cmac_usplus_0_0_gt_i/inst/gen_gtwizard_gtye4_top.top_design_cmac_usplus_0_0_gt_gtwizard_gtye4_inst/gen_gtwizard_gtye4.gen_channel_container[2].gen_enabled_channel.gtye4_channel_wrapper_inst/channel_inst/gtye4_channel_gen.gen_gtye4_channel_inst[3].GTYE4_CHANNEL_PRIM_INST}]
set_property LOC GTYE4_CHANNEL_X0Y7 [get_cells {top_design_i/cmac_usplus_0/inst/top_design_cmac_usplus_0_0_gt_i/inst/gen_gtwizard_gtye4_top.top_design_cmac_usplus_0_0_gt_gtwizard_gtye4_inst/gen_gtwizard_gtye4.gen_channel_container[1].gen_enabled_channel.gtye4_channel_wrapper_inst/channel_inst/gtye4_channel_gen.gen_gtye4_channel_inst[3].GTYE4_CHANNEL_PRIM_INST}]
set_property PACKAGE_PIN H33 [get_ports {gt_serial_port_0_grx_p[3]}]
set_property PACKAGE_PIN H34 [get_ports {gt_serial_port_0_grx_n[3]}]
set_property PACKAGE_PIN G30 [get_ports {gt_serial_port_0_gtx_p[3]}]
set_property PACKAGE_PIN G31 [get_ports {gt_serial_port_0_gtx_n[3]}]


#sfp
set_property PACKAGE_PIN F28 [get_ports gbe_gt_refclk_clk_p_0_clk_p]

set_property LOC GTYE4_CHANNEL_X0Y8 [get_cells {top_design_i/gig_ethernet_pcs_pma_0/inst/pcs_pma_block_i/transceiver_inst/top_design_gig_ethernet_pcs_pma_0_0_gt_i/inst/gen_gtwizard_gtye4_top.top_design_gig_ethernet_pcs_pma_0_0_gt_gtwizard_gtye4_inst/gen_gtwizard_gtye4.gen_channel_container[2].gen_enabled_channel.gtye4_channel_wrapper_inst/channel_inst/gtye4_channel_gen.gen_gtye4_channel_inst[0].GTYE4_CHANNEL_PRIM_INST}]
set_property PACKAGE_PIN F33 [get_ports sfp_0_rxp]
set_property PACKAGE_PIN E30 [get_ports sfp_0_txp]


set_property PACKAGE_PIN B13 [get_ports {sfp_tx_dis[0]}]
set_property IOSTANDARD LVCMOS33 [get_ports {sfp_tx_dis[0]}]

create_clock -period 6.400 -name gbe_clk [get_ports gbe_gt_refclk_clk_p_0_clk_p]


set_property PACKAGE_PIN K11 [get_ports {clk_buf_en}]
set_property IOSTANDARD LVCMOS33 [get_ports {clk_buf_en}]

set_property PACKAGE_PIN G11 [get_ports {pps_in0}]
set_property IOSTANDARD LVCMOS33 [get_ports {pps_in0}]
set_false_path -from [get_ports {pps_in0}]

set_property PACKAGE_PIN F10 [get_ports {pps_in1}]
set_property IOSTANDARD LVCMOS33 [get_ports {pps_in1}]
set_false_path -from [get_ports {pps_in1}]


