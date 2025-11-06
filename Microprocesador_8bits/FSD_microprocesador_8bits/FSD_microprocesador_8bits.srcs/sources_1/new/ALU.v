`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 19.11.2024 14:53:06
// Design Name: 
// Module Name: ALU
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


module ALU(
    input [7:0] Ai,
    input [7:0] Bi,
    input [3:0] sel_alu,
    output reg [7:0] X,
    output Z,
    output reg C
    );
    
    always @* begin
    
        case (sel_alu)
            3'h0 : {C,X} = Ai + Bi;
            3'h1 : {C,X} = Ai - Bi;
            3'h2 : X = Ai & Bi;
            3'h3 : X = Ai | Bi;
            3'h4 : X = ~Bi;
            3'h5 : X = Ai ^ Bi;
            3'h6 : X = Bi;
            3'h7 : X = Ai;
            default X = 0;
        endcase
     end
     
    assign Z =
        (X == 0) ? 1:
        0;
   
endmodule