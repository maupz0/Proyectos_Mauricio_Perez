`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 01.12.2024 23:05:02
// Design Name: 
// Module Name: CU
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


module CU(
    input [12:0] CU_in,
    input CU_Z,
    input CU_C,
    output [7:0] K,
    output [7:0] address,
    output reg [8:0] CU_out
    );
    
    assign fopcode = CU_in[12:8];
    assign K = CU_in[7:0];       
    assign address = CU_in[7:0];
    
    always @* begin
    
        case (fopcode)
        
            //ORDEN CU_out
            //WE   WE_ACC   SEL_ALU(4bits)   SEL_MUX2_1   SEL_BR   SEL_PC
            
            'b00000 : CU_out = 'b010000100;  //ADD K
            'b10000 : CU_out = 'b010000000;  //ADD R
            'b00001 : CU_out = 'b010001100;  //SUB K
            'b10001 : CU_out = 'b010001000;  //SUB R
            'b00010 : CU_out = 'b010010100;  //AND K
            'b10010 : CU_out = 'b010010000;  //AND R
            'b00011 : CU_out = 'b010011100;  //OR K
            'b10011 : CU_out = 'b010011000;  //OR R
            'b10100 : CU_out = 'b010100100;  //NOT R
            'b00101 : CU_out = 'b010101000;  //XOR K
            'b10101 : CU_out = 'b010101100;  //XOR R
            'b00110 : CU_out = 'b010110000;  //MOV K
            'b10110 : CU_out = 'b010110100;  //MOV R
            'b10111 : CU_out = 'b100111000;  //SAVE R
            'b01000 : CU_out = 'b000000001;  //JMP K 
            default CU_out = 'b000000000;
        endcase
        
        if (fopcode == 'b01001 && CU_Z == 1) CU_out = 'b000000010;  //BZ
        else if (fopcode == 'b01001) CU_out = 'b000000000;
        
        if (fopcode == 'b01010 && CU_C == 1) CU_out = 'b000000010;  //BC
        else if (fopcode == 'b01010) CU_out = 'b000000000;
        
     end
        
endmodule
