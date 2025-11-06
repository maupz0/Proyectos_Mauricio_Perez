#include <msp430.h>

unsigned char Bateria;
unsigned char i;
unsigned char arreglo[] = {"B:###\n\r"}; // Formato compatible con Python
volatile unsigned char arreglo_ready = 0; // Se activa cuando el arreglo está listo

// UART virtual (software)
#define UART_TXD  0x01  // TXD on P2.0 (TA1.0)
#define UART_RXD  0x02  // RXD on P2.1 (optional)
#define vUART_clk 1000000
#define UART_TBIT_DIV_2 (vUART_clk / (9600 * 2))
#define UART_TBIT    (vUART_clk / 9600)

unsigned int txData;
unsigned char rxBuffer;
unsigned char vUART_Rx_data_ready_flag = 0;

// UART virtual - TX
void T1_UART_TX_init(void) {
    P2OUT |= UART_TXD;
    P2DIR |= UART_TXD;
    TA1CTL |= TASSEL_2 + MC_2; // SMCLK, modo continuo
}

// UART virtual - RX
void T1_UART_RX_init(void) {
    P2SEL |= UART_RXD;
    P2DIR &= ~UART_RXD;
    TA1CCTL1 = SCS + CM1 + CAP + CCIE;
    TA1CTL |= TASSEL_2 + MC_2;
}

// UART virtual - Transmitir 1 byte
void T1_UART_tx(unsigned char byte) {
    while (TA1CCTL0 & CCIE);
    TA1CCR0 = TAR;
    TA1CCR0 += UART_TBIT;
    TA1CCTL0 = CCIE;
    txData = byte;
    txData |= 0x100;
    txData <<= 1;
}

// UART virtual - TX ISR
#pragma vector = TIMER1_A0_VECTOR
__interrupt void Timer1_A0_ISR(void) {
    static unsigned char txBitCnt = 10;
    TA1CCR0 += UART_TBIT;
    
    if (txBitCnt == 0) {
        TA1CCTL0 &= ~CCIE;
        txBitCnt = 10;
    } else {
        if (txData & 0x01) 
            P2OUT |= UART_TXD;
        else 
            P2OUT &= ~UART_TXD;
        txData >>= 1;
        txBitCnt--;
    }
}

// UART virtual - RX ISR
#pragma vector = TIMER1_A1_VECTOR
__interrupt void Timer1_A1_ISR(void) {
    static unsigned char rxBitCnt = 8;
    static unsigned char rxData = 0;
    
    if (vUART_Rx_data_ready_flag == 0) {
        switch (TA1IV) {
            case TA1IV_TACCR1:
                TA1CCR1 += UART_TBIT;
                if (TA1CCTL1 & CAP) {
                    TA1CCTL1 &= ~CAP;
                    TA1CCR1 += UART_TBIT_DIV_2;
                } else {
                    rxData >>= 1;
                    if (TA1CCTL1 & SCCI)
                        rxData |= 0x80;
                    rxBitCnt--;
                    if (rxBitCnt == 0) {
                        rxBuffer = rxData;
                        rxBitCnt = 8;
                        TA1CCTL1 |= CAP;
                        vUART_Rx_data_ready_flag = 1;
                    }
                }
                break;
        }
    }
}

// UART hardware RX ISR: recibe el valor de batería
#pragma vector=USCIAB0RX_VECTOR
__interrupt void UART_RX_ISR(void) {
    Bateria = UCA0RXBUF;
    
    arreglo[2] = (Bateria / 100) + '0';        // Centena
    arreglo[3] = ((Bateria / 10) % 10) + '0';  // Decena
    arreglo[4] = (Bateria % 10) + '0';         // Unidad
    
    arreglo_ready = 1; // Marcar arreglo listo para enviar por UART virtual
}

// Calibrar reloj a 1 MHz
void Clk_calib(void) {
    if (CALBC1_1MHZ == 0xFF) while (1);
    DCOCTL = 0;
    BCSCTL1 = CALBC1_1MHZ;
    DCOCTL = CALDCO_1MHZ;
}

// MAIN
int main(void) {
    WDTCTL = WDTPW | WDTHOLD;
    
    Clk_calib();
    _enable_interrupt();
    
    // UART virtual
    T1_UART_TX_init();
    T1_UART_RX_init();
    
    // UART hardware (HC-05)
    P1SEL |= BIT1 + BIT2;
    P1SEL2 |= BIT1 + BIT2;
    
    UCA0CTL1 = UCSSEL_2;
    UCA0BR0 = 104;
    UCA0CTL1 &= ~UCSWRST;
    
    IE2 |= UCA0RXIE;
    
    // ADC init
    ADC10CTL0 = SREF_0 + ADC10SHT_3 + ADC10ON;
    ADC10AE0 |= BIT3 + BIT4;
    
    while (1) {
        // Leer potenciómetro A3 (motor)
        ADC10CTL0 &= ~ENC;
        ADC10CTL1 = INCH_3;
        ADC10CTL0 |= ENC + ADC10SC;
        while (ADC10CTL1 & ADC10BUSY);
        
        int adc_motor = ADC10MEM;
        
        while (!(IFG2 & UCA0TXIFG));
        UCA0TXBUF = ((adc_motor * 99L) / 1023);
        
        // Leer potenciómetro A4 (servo)
        ADC10CTL0 &= ~ENC;
        ADC10CTL1 = INCH_4;
        ADC10CTL0 |= ENC + ADC10SC;
        while (ADC10CTL1 & ADC10BUSY);
        
        int adc_servo = ADC10MEM;
        
        while (!(IFG2 & UCA0TXIFG));
        UCA0TXBUF = ((adc_servo * 100L) / 1023) + 100;
        
        // Enviar el arreglo por UART virtual si está listo
        if (arreglo_ready) {
            for (i = 0; arreglo[i] != '\0'; i++) {
                T1_UART_tx(arreglo[i]);
            }
            arreglo_ready = 0;
        }
        _delay_cycles(1000); // 1 ms de delay entre iteraciones
    }
}