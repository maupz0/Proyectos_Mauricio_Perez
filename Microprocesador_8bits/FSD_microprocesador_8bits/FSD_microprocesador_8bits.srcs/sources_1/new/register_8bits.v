`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 19.11.2024 14:48:04
// Design Name: 
// Module Name: register_8bits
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


module register_8bits(

    input clk,
    input reset,
    input we_acc,
    input [7:0] acc_in,
    output reg [7:0] acc_out
    );
    
    always @(posedge clk) begin
        if (reset == 1)
            acc_out = 0;
        else if (we_acc)
            acc_out <= acc_in;
    end 
    
endmodule