`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 19.11.2024 14:03:45
// Design Name: 
// Module Name: rom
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


module rom(

    input [7:0] pc_address,
    output reg [12:0] rom_out

    );
    
    always @* begin
    
        case (pc_address)
            'b00000000 : rom_out = 'b0100100000000;
            'b00000001 : rom_out = 'b0000000001010;
            'b00000010 : rom_out = 'b0000000000011;
            'b00000011 : rom_out = 'b1011100000001;
            'b00000100 : rom_out = 'b0000000000101;
            'b00000101 : rom_out = 'b1000100000001;
            'b00000110 : rom_out = 'b0001000000100;
            'b00000111 : rom_out = 'b0001100000101;
            'b00001000 : rom_out = 'b0010100000101;
            'b00001001 : rom_out = 'b1011100000010;
            'b00001010 : rom_out = 'b1010000000010;
            'b00001011 : rom_out = 'b0011000001010;
            'b00001100 : rom_out = 'b1011000000001;
            'b00001101 : rom_out = 'b0100000000000;
            default rom_out = 13'b0000000000000;
        endcase
     end
    
endmodule
