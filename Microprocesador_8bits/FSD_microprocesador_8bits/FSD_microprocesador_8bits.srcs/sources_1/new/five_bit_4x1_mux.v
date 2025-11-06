`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 01.11.2024 14:41:58
// Design Name: 
// Module Name: five_bit_4x1_mux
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

module five_bit_4x1_mux(
    input [4:0] A,
    input [4:0] B,
    input [4:0] C,
    input [4:0] D,
    input [1:0] sel,
    output [4:0] Y
    );
    
    assign Y = 
            (sel == 0) ? A:
            (sel == 1) ? B:
            (sel == 2) ? C:
                         D; 
endmodule