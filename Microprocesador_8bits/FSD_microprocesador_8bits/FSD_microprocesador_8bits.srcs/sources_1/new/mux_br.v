`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 01.12.2024 22:19:18
// Design Name: 
// Module Name: mux_br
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


module mux_br(
    input sel_br,
    output [1:0] num_br
    );
    
    assign num_br = (sel_br == 1) ? 2 : 1;
    
endmodule
