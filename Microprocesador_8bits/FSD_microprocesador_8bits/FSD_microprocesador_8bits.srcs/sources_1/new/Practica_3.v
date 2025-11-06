`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 04.10.2024 14:25:33
// Design Name: 
// Module Name: Practica_3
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


module Practica_3(
   
    input [3:0] D,
    input DPin,
    output reg a,b,c,d,e,f,g,
    output DPout,
    output [3:0]enable
    );
    
    always @ * begin
        case (D)
            'b0000: {a,b,c,d,e,f,g} = 'b0000001;
            'b0001: {a,b,c,d,e,f,g} = 'b1001111;
            'b0010: {a,b,c,d,e,f,g} = 'b0010010;
            'b0011: {a,b,c,d,e,f,g} = 'b0000110;
            'b0100: {a,b,c,d,e,f,g} = 'b1001100;
            'b0101: {a,b,c,d,e,f,g} = 'b0100100;
            'b0110: {a,b,c,d,e,f,g} = 'b0100000;
            'b0111: {a,b,c,d,e,f,g} = 'b0001111;
            'b1000: {a,b,c,d,e,f,g} = 'b0000000;
            'b1001: {a,b,c,d,e,f,g} = 'b0000100;
            'b1010: {a,b,c,d,e,f,g} = 'b0001000;
            'b1011: {a,b,c,d,e,f,g} = 'b1100000;
            'b1100: {a,b,c,d,e,f,g} = 'b0110001;
            'b1101: {a,b,c,d,e,f,g} = 'b1000010;
            'b1110: {a,b,c,d,e,f,g} = 'b0110000;
            default {a,b,c,d,e,f,g} = 'b0111000;
                  
        endcase  
           
     end
     
    assign DPout = ~DPin;
    assign enable = 'b1110;
    
endmodule