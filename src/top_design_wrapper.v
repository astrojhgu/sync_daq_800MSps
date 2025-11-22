//Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
//Copyright 2022-2025 Advanced Micro Devices, Inc. All Rights Reserved.
//--------------------------------------------------------------------------------
//Tool Version: Vivado v.2025.1.1 (lin64) Build 6233196 Thu Sep 11 21:27:11 MDT 2025
//Date        : Sat Nov 22 21:53:22 2025
//Host        : rfi-monitor running 64-bit Ubuntu 24.04.3 LTS
//Command     : generate_target top_design_wrapper.bd
//Design      : top_design_wrapper
//Purpose     : IP block netlist
//--------------------------------------------------------------------------------
`timescale 1 ps / 1 ps

module top_design_wrapper
   (adc1_clk_0_clk_n,
    adc1_clk_0_clk_p,
    clk_buf_en,
    data_flow_led,
    gate_on_led,
    gt_ref_clk_156_25_clk_n,
    gt_ref_clk_156_25_clk_p,
    gt_serial_port_0_grx_n,
    gt_serial_port_0_grx_p,
    gt_serial_port_0_gtx_n,
    gt_serial_port_0_gtx_p,
    lpmode,
    modsell,
    packer_stat_led,
    pl_clk_clk_n,
    pl_clk_clk_p,
    pl_sysref_clk_n,
    pl_sysref_clk_p,
    pps_in0,
    pps_in1,
    pps_led,
    restl,
    sfp_tx_dis,
    sysref_diff_n,
    sysref_diff_p,
    vin0_01_0_v_n,
    vin0_01_0_v_p,
    vin0_23_0_v_n,
    vin0_23_0_v_p,
    vin1_01_0_v_n,
    vin1_01_0_v_p,
    vin1_23_0_v_n,
    vin1_23_0_v_p,
    vin2_01_0_v_n,
    vin2_01_0_v_p,
    vin2_23_0_v_n,
    vin2_23_0_v_p,
    vin3_01_0_v_n,
    vin3_01_0_v_p,
    vin3_23_0_v_n,
    vin3_23_0_v_p);
  input adc1_clk_0_clk_n;
  input adc1_clk_0_clk_p;
  output [0:0]clk_buf_en;
  output [0:0]data_flow_led;
  output [0:0]gate_on_led;
  input gt_ref_clk_156_25_clk_n;
  input gt_ref_clk_156_25_clk_p;
  input [3:0]gt_serial_port_0_grx_n;
  input [3:0]gt_serial_port_0_grx_p;
  output [3:0]gt_serial_port_0_gtx_n;
  output [3:0]gt_serial_port_0_gtx_p;
  output lpmode;
  output modsell;
  output [0:0]packer_stat_led;
  input [0:0]pl_clk_clk_n;
  input [0:0]pl_clk_clk_p;
  input [0:0]pl_sysref_clk_n;
  input [0:0]pl_sysref_clk_p;
  input pps_in0;
  input pps_in1;
  output [0:0]pps_led;
  output restl;
  output [0:0]sfp_tx_dis;
  input sysref_diff_n;
  input sysref_diff_p;
  input vin0_01_0_v_n;
  input vin0_01_0_v_p;
  input vin0_23_0_v_n;
  input vin0_23_0_v_p;
  input vin1_01_0_v_n;
  input vin1_01_0_v_p;
  input vin1_23_0_v_n;
  input vin1_23_0_v_p;
  input vin2_01_0_v_n;
  input vin2_01_0_v_p;
  input vin2_23_0_v_n;
  input vin2_23_0_v_p;
  input vin3_01_0_v_n;
  input vin3_01_0_v_p;
  input vin3_23_0_v_n;
  input vin3_23_0_v_p;

  wire adc1_clk_0_clk_n;
  wire adc1_clk_0_clk_p;
  wire [0:0]clk_buf_en;
  wire [0:0]data_flow_led;
  wire [0:0]gate_on_led;
  wire gt_ref_clk_156_25_clk_n;
  wire gt_ref_clk_156_25_clk_p;
  wire [3:0]gt_serial_port_0_grx_n;
  wire [3:0]gt_serial_port_0_grx_p;
  wire [3:0]gt_serial_port_0_gtx_n;
  wire [3:0]gt_serial_port_0_gtx_p;
  wire lpmode;
  wire modsell;
  wire [0:0]packer_stat_led;
  wire [0:0]pl_clk_clk_n;
  wire [0:0]pl_clk_clk_p;
  wire [0:0]pl_sysref_clk_n;
  wire [0:0]pl_sysref_clk_p;
  wire pps_in0;
  wire pps_in1;
  wire [0:0]pps_led;
  wire restl;
  wire [0:0]sfp_tx_dis;
  wire sysref_diff_n;
  wire sysref_diff_p;
  wire vin0_01_0_v_n;
  wire vin0_01_0_v_p;
  wire vin0_23_0_v_n;
  wire vin0_23_0_v_p;
  wire vin1_01_0_v_n;
  wire vin1_01_0_v_p;
  wire vin1_23_0_v_n;
  wire vin1_23_0_v_p;
  wire vin2_01_0_v_n;
  wire vin2_01_0_v_p;
  wire vin2_23_0_v_n;
  wire vin2_23_0_v_p;
  wire vin3_01_0_v_n;
  wire vin3_01_0_v_p;
  wire vin3_23_0_v_n;
  wire vin3_23_0_v_p;

  top_design top_design_i
       (.adc1_clk_0_clk_n(adc1_clk_0_clk_n),
        .adc1_clk_0_clk_p(adc1_clk_0_clk_p),
        .clk_buf_en(clk_buf_en),
        .data_flow_led(data_flow_led),
        .gate_on_led(gate_on_led),
        .gt_ref_clk_156_25_clk_n(gt_ref_clk_156_25_clk_n),
        .gt_ref_clk_156_25_clk_p(gt_ref_clk_156_25_clk_p),
        .gt_serial_port_0_grx_n(gt_serial_port_0_grx_n),
        .gt_serial_port_0_grx_p(gt_serial_port_0_grx_p),
        .gt_serial_port_0_gtx_n(gt_serial_port_0_gtx_n),
        .gt_serial_port_0_gtx_p(gt_serial_port_0_gtx_p),
        .lpmode(lpmode),
        .modsell(modsell),
        .packer_stat_led(packer_stat_led),
        .pl_clk_clk_n(pl_clk_clk_n),
        .pl_clk_clk_p(pl_clk_clk_p),
        .pl_sysref_clk_n(pl_sysref_clk_n),
        .pl_sysref_clk_p(pl_sysref_clk_p),
        .pps_in0(pps_in0),
        .pps_in1(pps_in1),
        .pps_led(pps_led),
        .restl(restl),
        .sfp_tx_dis(sfp_tx_dis),
        .sysref_diff_n(sysref_diff_n),
        .sysref_diff_p(sysref_diff_p),
        .vin0_01_0_v_n(vin0_01_0_v_n),
        .vin0_01_0_v_p(vin0_01_0_v_p),
        .vin0_23_0_v_n(vin0_23_0_v_n),
        .vin0_23_0_v_p(vin0_23_0_v_p),
        .vin1_01_0_v_n(vin1_01_0_v_n),
        .vin1_01_0_v_p(vin1_01_0_v_p),
        .vin1_23_0_v_n(vin1_23_0_v_n),
        .vin1_23_0_v_p(vin1_23_0_v_p),
        .vin2_01_0_v_n(vin2_01_0_v_n),
        .vin2_01_0_v_p(vin2_01_0_v_p),
        .vin2_23_0_v_n(vin2_23_0_v_n),
        .vin2_23_0_v_p(vin2_23_0_v_p),
        .vin3_01_0_v_n(vin3_01_0_v_n),
        .vin3_01_0_v_p(vin3_01_0_v_p),
        .vin3_23_0_v_n(vin3_23_0_v_n),
        .vin3_23_0_v_p(vin3_23_0_v_p));
endmodule
