#include <msp430.h>

unsigned char temp;
unsigned short ADC_result;
unsigned char Bateria;

#pragma vector=ADC10_VECTOR
__interrupt void ADC10_ISR (void) {
    ADC_result = ADC10MEM; // Lee el valor convertido del ADC
    Bateria = ((unsigned long)ADC_result * 100) / 1023; // Ajusta el valor de bateria
    UCA0IE |= UCA0TXIE;
}

#pragma vector=USCIAB0RX_VECTOR
__interrupt void UART_RX_ISR(void) {
    temp = UCA0RXBUF;
    // Lógica para distinguir motor DC de servo
    if (temp < 100) {
        TA1CCR1 = temp * 10;
        TA1CCR2 = temp * 10;
    } else {
        TA0CCR1 = temp * 10;
    }
}

void OC_PWM_init() {
    // Servo (TimerA0)
    P1DIR |= BIT6;
    P1SEL |= BIT6;
    
    TA0CCR0 = 20000 - 1;
    TA0CCTL1 = OUTMOD_7;
    TA0CCR1 = 1500;
    TA0CTL = TASSEL_2 + MC_1;
    
    // Motor DC (TimerA1)
    P2DIR |= BIT1 | BIT2;
    P2SEL |= BIT1 | BIT2;
    
    TA1CCR0 = 1000 - 1;
    TA1CCTL1 = OUTMOD_7;
    TA1CCTL2 = OUTMOD_7;
    TA1CCR1 = 500;
    TA1CCR2 = 500;
    TA1CTL = TASSEL_2 + MC_1;
}

int main(void) {
    // Configurar el reloj a 1MHz
    if (CALBC1_1MHZ == 0xFF) {
        while (1);
    }
    DCOCTL = 0;
    BCSCTL1 = CALBC1_1MHZ;
    DCOCTL = CALDCO_1MHZ;
    
    WDTCTL = WDTPW | WDTHOLD;
    
    // UART HC06
    P1SEL |= BIT1 + BIT2;
    P1SEL2 |= BIT1 + BIT2;
    
    UCA0CTL1 = UCSSEL_2;
    UCA0BR0 = 104;
    UCA0CTL1 &= ~UCSWRST;
    
    IE2 |= UCA0RXIE; // Interrupción RX
    
    OC_PWM_init();
    
    // ADC Bateria
    ADC10AE0 = BIT3;               // P1.3 como entrada analógica
    ADC10CTL1 = INCH_3;            // Canal A3
    ADC10CTL0 = ADC10ON + ADC10IE; // Habilitar ADC + interrupción
    
    _bis_SR_register(GIE);
    
    while (1) {
        // Iniciar conversión ADC manualmente
        ADC10CTL0 |= ENC + ADC10SC;
        __delay_cycles(100000);    // 100 ms entre conversiones (~2 Hz)
        
        while (!(IFG2 & UCA0TXIFG)); // Esperar a que el buffer TX esté listo
        UCA0TXBUF = Bateria;
    }
}