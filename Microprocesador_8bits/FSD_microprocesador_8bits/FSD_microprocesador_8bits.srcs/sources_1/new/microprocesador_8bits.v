`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 29.11.2024 12:37:13
// Design Name: 
// Module Name: microprocesador_8bits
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

module microprocesador_8bits(
    
    input clk,
    input reset,
    output [7:0]pc_out,
    output a,b,c,d,e,f,g,
    output [3:0] enable,
    output [8:0] wCU_out,
    output [7:0] wacc_out,
    output [7:0] wdata_out
    );
    
    wire [7:0] wpc_out;
    wire [7:0] wrom_out;
    wire [7:0] wnum_pc;
    wire [7:0] wsum;
    wire [7:0] wnum_br;
    wire [7:0] wnum_mux;
    wire [7:0] waddress;
    wire [7:0] wdata_out;
    wire [7:0] wX;
    wire [7:0] wK;
    wire [7:0] wacc_out;
    wire [8:0] wCU_out;
    wire wZ;
    wire wC;
    
    rom M0(
        .pc_address(wpc_out),
        .rom_out(wrom_out)
    );
    
    PC M1(
        .clk(clk),
        .reset(reset),
        .pc_in(wnum_pc),
        .pc_out(wpc_out)
    );
    
    mux_pc M2(
        .K_pc(wK),
        .res_sum(wsum),
        .sel_pc(wCU_out[0]),
        .num_pc(wnum_pc)
    );
    
    sumador M3(
        .op1(wnum_br),
        .op2(wpc_out),
        .sum(wsum)
    );
    
    mux_br M4(
        .sel_br(wCU_out[1]),
        .num_br(wnum_br)
    );
    
    CU M5(
        .CU_in(wrom_out),
        .CU_Z(wZ),
        .CU_C(wC),
        .K(wK),
        .address(waddress),
        .CU_out(wCU_out)
    );
    
    mux_2_1 M6(
        .R(wdata_out),
        .K_mux(wK),
        .sel_mux(wCU_out[2]),
        .num_mux(wnum_mux)
    );
    
    ALU M7(
        .Ai(wacc_out),
        .Bi(wnum_mux),
        .sel_alu(wCU_out[6:3]),
        .X(wX),
        .Z(wZ),
        .C(wC)
    );
    
    register_8bits M8(
        .clk(clk),
        .reset(reset),
        .we_acc(wCU_out[7]),
        .acc_in(wX),
        .acc_out(wacc_out)
    ); 
    
    ram M9(
        .clk(clk),
        .write_enable(wCU_out[8]),
        .address_final(waddress),
        .data_in(wacc_out),
        .data_out(wdata_out)
    );     
    
    //Display
    
    wire w1a2; 
    wire [4:0] w0a3; 
    wire [1:0] w2a0y4;
    
    five_bit_4x1_mux M10(
        .A(wacc_out[3:0]),
        .B(wacc_out[7:3]),
        .C(wpc_out[3:0]),
        .D(wpc_out[7:3]),
        .sel(w2a0y4),
        .Y(w0a3)
    );
    
    prescaler M11(
        .scale_factor(5_000_000),
        .clk(clk),
        .clk_out(w1a2)
    );

    two_bit_counter M12(
        .clk(w1a2),
        .reset(reset),
        .count(w2a0y4)
    );

    Practica_3 M13(
        .D(w0a3[3:0]),
        .a(a),
        .b(b),
        .c(c),
        .d(d),
        .e(e),
        .f(f),
        .g(g)
    );
    
    one_cold_decoder M14(
        .Input(w2a0y4),
        .Output(enable)
    );         
    
endmodule