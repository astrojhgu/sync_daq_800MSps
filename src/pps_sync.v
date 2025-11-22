`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 11/19/2025 10:21:00 PM
// Design Name: 
// Module Name: pps_sync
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


module pps_sync(
    input wire clk,
    input wire pps_in,
    output wire pps_out
    );
    
    reg d1=0;
    reg d2=0;
    assign pps_out=d2;
    always@(posedge clk)begin
        d1<=pps_in;
        d2<=d1;
    end    
endmodule
