`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 11/17/2025 08:11:17 PM
// Design Name: 
// Module Name: pps_capturer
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


module pps_capturer #(
    parameter CLK_FREQ = 120_000_000  // Hz，系统时钟，例如 120 MHz
)(
    input  wire clk,

    // 两路 PPS 输入（均为异步）
    input  wire pps_in0,
    input  wire pps_in1,

    // 选择哪一路 PPS
    input  wire sel,

    // 输出：同步化后的方波 PPS（周期 1 秒，占空比 50%）
    output reg  pps_gate,

    // 输出：PPS 上升沿单个 clk 脉冲
    output reg  pps_edge
);

    // ============================================================
    // 1. 异步输入 → 选择 → 两级同步
    // ============================================================

    wire pps_selected = sel ? pps_in1 : pps_in0;

    reg pps_d1 = 0, pps_d2 = 0;
    always @(posedge clk) begin
        pps_d1 <= pps_selected;
        pps_d2 <= pps_d1;
    end

    // ============================================================
    // 2. 检测上升沿（同步域）
    // ============================================================
    wire rising = (pps_d1 & ~pps_d2);

    always @(posedge clk) begin
        pps_edge <= rising;  // 单周期脉冲
    end

    // ============================================================
    // 3. 生成 1 Hz 50% 占空比方波
    // ============================================================

    localparam TOTAL = CLK_FREQ;           // 1 秒
    localparam HALF  = CLK_FREQ / 2;       // 0.5 秒

    reg [31:0] cnt = 0;

    always @(posedge clk) begin
        if (rising) begin
            // PPS 进入：秒起点
            cnt <= 0;
            pps_gate <= 1'b1;  // 高电平开始
        end else begin
            if (cnt < TOTAL - 1) begin
                cnt <= cnt + 1;

                if (cnt == HALF)
                    pps_gate <= 1'b0;  // 0.5 秒后拉低

            end else begin
                // 到 1 秒，不改变 gate，等待下一次 PPS
                cnt <= cnt;
            end
        end
    end

endmodule

