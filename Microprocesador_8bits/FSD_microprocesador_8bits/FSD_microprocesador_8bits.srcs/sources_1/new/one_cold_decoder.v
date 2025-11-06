`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 01.11.2024 15:02:25
// Design Name: 
// Module Name: one_cold_decoder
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

module one_cold_decoder(

    input [1:0] Input,
    output reg [3:0] Output         
    );
 
    always @ * begin
        case (Input)
            'b00: {Output} = 'b1110;
            'b01: {Output} = 'b1101;
            'b10: {Output} = 'b1011;
            default {Output} = 'b0111;
                  
        endcase        
     end
    
endmodule
