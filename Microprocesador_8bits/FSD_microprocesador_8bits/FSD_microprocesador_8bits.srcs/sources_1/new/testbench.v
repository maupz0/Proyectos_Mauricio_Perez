`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 02.12.2024 07:58:53
// Design Name: 
// Module Name: testbench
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

module testbench();
    reg clk;
    reg reset;
    wire [7:0] pc_out;
    wire a,b,c,d,e,f,g;
    wire [3:0] enable;

    // Señales internas para monitorear
    wire [8:0] wCU_out;
    wire [7:0] wacc_out;
    wire [7:0] wdata_out;

    // Instanciar tu diseño
    microprocesador_8bits uut (
        .clk(clk),
        .reset(reset),
        .pc_out(pc_out),
        .a(a),
        .b(b),
        .c(c),
        .d(d),
        .e(e),
        .f(f),
        .g(g),
        .enable(enable),
        // Conectar las señales internas
        .wCU_out(wCU_out),
        .wacc_out(wacc_out),
        .wdata_out(wdata_out)
    );
    
    // Generar el reloj
    initial begin
        clk = 0;
        forever #5 clk = ~clk; // Genera un reloj con un periodo de 10 unidades de tiempo
    end
    
    // Generar la señal de reset
    initial begin
        reset = 1; // Activar reset
        #10;
        reset = 0; // Desactivar reset después de 10 unidades de tiempo
    end
    
    // Verificar el comportamiento
    initial begin
        #100; // Esperar un tiempo suficiente para observar el comportamiento
        $stop; // Detener la simulación
    end
    
    // Monitorizar las señales clave en el simulador
    initial begin
        $monitor("clk=%b, reset=%b, pc_out=%h, CU_out=%b, acc_out=%h, data_out=%h", 
                  clk, reset, pc_out, wCU_out, wacc_out, wdata_out);
    end
endmodule