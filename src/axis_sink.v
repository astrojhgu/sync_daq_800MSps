`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 11/06/2025 10:27:11 AM
// Design Name: 
// Module Name: axis_sink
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


// axis64_sink_null.v
// Simple AXI4-Stream sink ("data null") for 64-bit stream.
// It accepts and discards all incoming data. No buffering.
// Author: ChatGPT (example)

module axis_sink #(
    parameter DATA_WIDTH = 512,
    parameter KEEP_WIDTH = DATA_WIDTH / 8
)(
    input  wire                     clk,
    input  wire                     rst_n,

    // AXI4-Stream slave interface
    input  wire [DATA_WIDTH-1:0]    s_axis_tdata,
    input  wire [KEEP_WIDTH-1:0]    s_axis_tkeep,
    input  wire                     s_axis_tvalid,
    output wire                     s_axis_tready,
    input  wire                     s_axis_tlast
);

    // Always ready to accept data
    assign s_axis_tready = 1'b1;

    // Optionally consume inputs to avoid synthesis warnings
    // (not strictly necessary, but helps keep simulation clean)
    // This ensures the simulator "uses" the signals.
    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            // nothing
        end else if (s_axis_tvalid && s_axis_tready) begin
            // Data accepted and discarded
            // synthesis translate_off
            $display("AXIS sink accepted data: %h (keep=%h, last=%b)", 
                     s_axis_tdata, s_axis_tkeep, s_axis_tlast);
            // synthesis translate_on
        end
    end

endmodule
