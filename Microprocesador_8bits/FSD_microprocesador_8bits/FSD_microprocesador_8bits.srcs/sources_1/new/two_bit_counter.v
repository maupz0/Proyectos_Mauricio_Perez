`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 01.11.2024 14:15:54
// Design Name: 
// Module Name: two_bit_counter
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

module two_bit_counter(
    input clk,
    input reset,
    output reg [1:0] count
    );
    
    always @ (posedge clk) begin
        if(reset == 1)
            count <= 0;
        else
            count <= count + 1;    
    end 
endmodule