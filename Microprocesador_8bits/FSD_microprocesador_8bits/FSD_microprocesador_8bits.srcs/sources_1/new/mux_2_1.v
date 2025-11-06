`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 19.11.2024 14:17:59
// Design Name: 
// Module Name: mux_2_1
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


module mux_2_1(
    input [7:0] R,
    input [7:0] K_mux,
    input sel_mux,
    output [7:0] num_mux
    );
    
    assign num_mux =
        (sel_mux == 1) ? K_mux:
        R;
    
endmodule
