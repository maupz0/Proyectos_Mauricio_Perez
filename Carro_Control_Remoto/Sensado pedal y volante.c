#include <msp430.h>

int main(void) {
    // Configurar el reloj a 1MHz
    if (CALBC1_1MHZ == 0xFF) { // Si la constante de calibración está borrada
        while (1); // Detener CPU en caso de error
    }
    DCOCTL = 0;                    // Configuración inicial de DCO
    BCSCTL1 = CALBC1_1MHZ;         // Ajustar frecuencia a 1MHz
    DCOCTL = CALDCO_1MHZ;
    
    WDTCTL = WDTPW | WDTHOLD;      // Detener el watchdog
    
    // UART
    P1SEL |= BIT1 + BIT2;
    P1SEL2 |= BIT1 + BIT2;         // Configurar P1.1 y P1.2 para UART
    
    UCA0CTL1 = UCSSEL_2;           // Seleccionar fuente de reloj SMCLK
    UCA0BR0 = 104;                 // Baud rate 9600 (1000000 / 9600)
    UCA0CTL1 &= ~UCSWRST;          // Activar UART
    
    // ADC
    // P1.3 (canal A3) para motor DC, P1.4 (canal A4) para servo
    ADC10CTL0 = SREF_0 + ADC10SHT_3 + ADC10ON; // Referencia Vcc, 64 ciclos de muestreo
    ADC10AE0 |= BIT3 + BIT4;       // Habilitar A3 y A4
    
    _enable_interrupt();           // Habilitar interrupciones globales
    
    while (1) { // Bucle infinito para enviar datos
        // Lectura del potenciómetro para el Motor DC (canal A3)
        ADC10CTL0 &= ~ENC;         // Deshabilitar conversiones
        ADC10CTL1 = INCH_3;        // Seleccionar canal A3
        ADC10CTL0 |= ENC + ADC10SC; // Iniciar conversión
        while (ADC10CTL1 & ADC10BUSY);
        int adc_motor = ADC10MEM;
        
        while (!(IFG2 & UCA0TXIFG)); // Esperar a que el buffer TX esté listo
        UCA0TXBUF = ((adc_motor * 99L) / 1023); // Transmitir
        
        // Lectura del potenciómetro para el Servo (canal A4)
        ADC10CTL0 &= ~ENC;         // Deshabilitar conversiones
        ADC10CTL1 = INCH_4;        // Seleccionar canal A4
        ADC10CTL0 |= ENC + ADC10SC; // Iniciar conversión
        while (ADC10CTL1 & ADC10BUSY); // Esperar a que termine
        int adc_servo = ADC10MEM;
        
        while (!(IFG2 & UCA0TXIFG)); // Esperar a que el buffer TX esté listo
        UCA0TXBUF = ((adc_servo * 100L) / 1023) + 100; // Transmitir
    }
}