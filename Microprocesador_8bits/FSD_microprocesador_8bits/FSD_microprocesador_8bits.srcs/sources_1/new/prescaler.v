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

module prescaler(
    input clk,
    input [27:0] scale_factor,
    output reg clk_out
    );
    
    reg [27:0] count;
    
    always @ (posedge clk) begin 
        
        if (count == scale_factor)
            begin 
                clk_out <= ~clk_out;
                count <= 0;
            end
        else
            count <= count + 1;
            
     end 
endmodule