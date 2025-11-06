`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 01.12.2024 22:14:46
// Design Name: 
// Module Name: mux_pc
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


module mux_pc(
    input [7:0] K_pc,
    input [7:0] res_sum,
    input sel_pc,
    output [7:0] num_pc
    );
    
    assign num_pc =
        (sel_pc == 1) ? K_pc:
        res_sum;

endmodule