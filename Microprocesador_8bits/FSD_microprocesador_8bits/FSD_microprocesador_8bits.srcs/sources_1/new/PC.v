`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 01.12.2024 22:03:30
// Design Name: 
// Module Name: PC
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


module PC(
    input clk,
    input reset,
    input [7:0] pc_in,
    output reg [7:0] pc_out
    );
    
    always @(posedge clk) begin
        if (reset == 1)
            pc_out = 0;
        else 
            pc_out <= pc_in;
    end 
    
endmodule
