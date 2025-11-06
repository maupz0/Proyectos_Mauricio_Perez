`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 19.11.2024 13:18:50
// Design Name: 
// Module Name: ram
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


module ram(

    input clk,
    input write_enable,
    input [7:0]address_final,
    input [7:0]data_in,
    output [7:0]data_out
    );
    
    reg [7:0] ram [0:16];
    
    always @(posedge clk) begin
        if(write_enable)
            ram[address_final] <= data_in;
    end 
    
    assign data_out = ram[address_final];

endmodule
