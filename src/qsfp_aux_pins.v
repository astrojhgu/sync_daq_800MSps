`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 11/08/2025 09:46:41 PM
// Design Name: 
// Module Name: qsfp_aux_pins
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


module qsfp_aux_pins(
    output wire lpmode,
    output wire modsell,
    output wire restl
    );
    
    assign lpmode=1'b0;
    assign modsell=1'b0;
    assign restl=1'b1;

endmodule
    
