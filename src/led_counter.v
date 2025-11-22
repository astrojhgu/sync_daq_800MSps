`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 10/29/2025 02:13:55 PM
// Design Name: 
// Module Name: led_counter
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


module led_counter(
    output wire led,
    input wire clk
    );
    
    reg led_stat=0;
    assign led=led_stat;
    reg[31:0] cnt=0;
    
    always @(posedge clk) begin
        if(cnt<'d120_000_000) cnt<=cnt+1;
        else begin
            cnt<=0;
            led_stat<=~led_stat;
        end
    end
endmodule

