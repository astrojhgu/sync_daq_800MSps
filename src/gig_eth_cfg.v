`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 11/16/2025 02:18:07 PM
// Design Name: 
// Module Name: gig_eth_cfg
// Project Name: 
// Target Devices: 
// Tool Versions: 
// Description: 
// 
// Dependencies: 
// 
// Revision:
// Revision 0.01 - File Created
// Additional Comments:
// 
//////////////////////////////////////////////////////////////////////////////////


module gig_eth_cfg(
    input wire clk,
    input wire rstn,
    output reg cfg_valid,
    output wire [4:0] cfg_vec,
    output wire [15:0] an_adv_cfg_vec,
    output wire signal_detected,
    output wire[4:0] phy_addr,
    output wire tx_disable
    );
    
    reg[4:0] cnt=0;
    
    assign cfg_vec=5'b00000;
    assign an_adv_cfg_vec=16'b0000_0000_0010_0000;
    assign signal_detected=1;
    assign phy_addr=9;
    assign tx_disable=0;
    always@(posedge clk)begin
        if(rstn)begin
            cfg_valid<=0;
            cnt<=0;
        end
        else if(cnt==8) begin
            cfg_valid<=1;
        end
        else cnt<=cnt+1;
    end
    
endmodule
