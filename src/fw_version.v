`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 11/05/2025 12:55:11 AM
// Design Name: 
// Module Name: timestamp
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


`timescale 1 ns / 1 ps
module fw_version #
(
    parameter integer C_S_AXI_ADDR_WIDTH = 4,
    parameter integer C_S_AXI_DATA_WIDTH = 32
)
(
    input  wire                             s_axi_aclk,
    input  wire                             s_axi_aresetn,
    // AXI4-Lite write address channel
    input  wire [C_S_AXI_ADDR_WIDTH-1:0]    s_axi_awaddr,
    input  wire                             s_axi_awvalid,
    output reg                              s_axi_awready,
    // AXI4-Lite write data channel
    input  wire [C_S_AXI_DATA_WIDTH-1:0]    s_axi_wdata,
    input  wire [C_S_AXI_DATA_WIDTH/8-1:0]  s_axi_wstrb,
    input  wire                             s_axi_wvalid,
    output reg                              s_axi_wready,
    // AXI4-Lite write response channel
    output reg  [1:0]                       s_axi_bresp,
    output reg                              s_axi_bvalid,
    input  wire                             s_axi_bready,
    // AXI4-Lite read address channel
    input  wire [C_S_AXI_ADDR_WIDTH-1:0]    s_axi_araddr,
    input  wire                             s_axi_arvalid,
    output reg                              s_axi_arready,
    // AXI4-Lite read data channel
    output reg  [C_S_AXI_DATA_WIDTH-1:0]    s_axi_rdata,
    output reg  [1:0]                       s_axi_rresp,
    output reg                              s_axi_rvalid,
    input  wire                             s_axi_rready
);

    // 取出 Bitstream 中的 USR_ACCESS 值
    wire [31:0] usr_access_value;
    USR_ACCESSE2 usr_access_inst (
        .DATA(usr_access_value)
    );

    //-----------------------------------------
    // Write channel (dummy, just accept and ack)
    //-----------------------------------------
    always @(posedge s_axi_aclk or negedge s_axi_aresetn) begin
        if (!s_axi_aresetn) begin
            s_axi_awready <= 0;
            s_axi_wready  <= 0;
            s_axi_bvalid  <= 0;
            s_axi_bresp   <= 2'b00;
        end else begin
            // 接收写地址
            if (!s_axi_awready && s_axi_awvalid)
                s_axi_awready <= 1;
            else
                s_axi_awready <= 0;

            // 接收写数据
            if (!s_axi_wready && s_axi_wvalid)
                s_axi_wready <= 1;
            else
                s_axi_wready <= 0;

            // 写应答
            if (!s_axi_bvalid && s_axi_awready && s_axi_awvalid && s_axi_wready && s_axi_wvalid) begin
                s_axi_bvalid <= 1;
                s_axi_bresp  <= 2'b00; // OKAY
            end else if (s_axi_bvalid && s_axi_bready)
                s_axi_bvalid <= 0;
        end
    end

    //-----------------------------------------
    // Read channel (read usr_access_value)
    //-----------------------------------------
    reg [C_S_AXI_ADDR_WIDTH-1:0]  araddr_reg;
    reg                           arvalid_d;

    always @(posedge s_axi_aclk or negedge s_axi_aresetn) begin
        if (!s_axi_aresetn) begin
            s_axi_arready <= 0;
            s_axi_rvalid  <= 0;
            s_axi_rresp   <= 2'b00;
            s_axi_rdata   <= 0;
            araddr_reg    <= 0;
            arvalid_d     <= 0;
        end else begin
            // Address handshake
            if (!s_axi_arready && s_axi_arvalid) begin
                s_axi_arready <= 1;
                araddr_reg    <= s_axi_araddr;
                arvalid_d     <= 1;
            end else begin
                s_axi_arready <= 0;
                arvalid_d     <= 0;
            end

            // Data phase
            if (!s_axi_rvalid && arvalid_d) begin
                s_axi_rvalid <= 1;
                s_axi_rresp  <= 2'b00; // OKAY
                case (araddr_reg[3:2])
                    2'b00: s_axi_rdata <= usr_access_value;
                    default: s_axi_rdata <= 32'hDEADBEEF;
                endcase
            end else if (s_axi_rvalid && s_axi_rready)
                s_axi_rvalid <= 0;
        end
    end

endmodule
