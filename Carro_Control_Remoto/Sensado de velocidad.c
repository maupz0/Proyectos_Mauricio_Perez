#include <msp430.h>

volatile unsigned int pulsos = 0;
char rpm_str[10] = "V:0000\n\r"; // Prefijo "V:" agregado
volatile unsigned char indice_tx = 0;

void configurarReloj();
void configurarUART();
void configurarSensor();
void configurarTimer();

int main(void) {
    WDTCTL = WDTPW | WDTHOLD; // Detener Watchdog
    configurarReloj();
    configurarUART();
    configurarSensor();
    configurarTimer();
    
    __bis_SR_register(GIE); // Habilitar interrupciones globales
    while(1);
}

#pragma vector=PORT2_VECTOR
__interrupt void P2_ISR(void) {
    if(P2IFG & BIT5) { // Verificar interrupción en P2.5
        pulsos++;
        P2IFG &= ~BIT5; // Incrementar contador de pulsos y limpiar flag
    }
}

#pragma vector=TIMER0_A0_VECTOR
__interrupt void TA0_ISR(void) {
    static unsigned int contador = 0;
    contador++;
    
    if(contador >= 20) { // 20 * 50ms = 1 segundo
        unsigned int rpm;
        unsigned int pulsos_local;
        
        __disable_interrupt(); // Sección crítica
        pulsos_local = pulsos;
        pulsos = 0;
        __enable_interrupt();
        
        rpm = (pulsos_local / 2) * 120; // Calcular RPM (1 pulso/rev)
        
        // Convertir RPM a cadena ASCII
        rpm_str[3] = (rpm / 10000) % 10 + '0';
        rpm_str[4] = (rpm / 1000) % 10 + '0';
        rpm_str[5] = (rpm / 100) % 10 + '0';
        rpm_str[6] = rpm % 10 + '0';
        
        // Iniciar transmisión
        indice_tx = 0;
        UCA0TXBUF = rpm_str[indice_tx++]; // Enviar primer byte (V:)
        IE2 |= UCA0TXIE; // Habilitar interrupción de TX
        contador = 0;
    }
}

#pragma vector=USCIAB0TX_VECTOR
__interrupt void UART_ISR(void) {
    if(rpm_str[indice_tx] != '\0') {
        UCA0TXBUF = rpm_str[indice_tx++]; // Enviar siguiente byte de rpm_str
    } else {
        IE2 &= ~UCA0TXIE; // Deshabilitar interrupción de TX
    }
}

void configurarReloj() {
    BCSCTL1 = CALBC1_1MHZ; // Ajustar reloj a 1 MHz
    DCOCTL = CALDCO_1MHZ;
}

void configurarUART() {
    P1SEL |= BIT1 + BIT2; // Configurar P1.1(TXD) y P1.2(RXD)
    P1SEL2 |= BIT1 + BIT2;
    
    UCA0CTL1 |= UCSWRST;  // Reiniciar UART
    UCA0CTL1 |= UCSSEL_2; // SMCLK (1 MHz)
    UCA0BR0 = 104;        // 9600 bps
    UCA0BR1 = 0;
    UCA0MCTL = UCBRS_2;   // Ajuste de modulación
    UCA0CTL1 &= ~UCSWRST; // Liberar UART
}

void configurarSensor() {
    P2DIR &= ~BIT5;       // P2.5 como entrada
    P2REN |= BIT5;        // Habilitar resistencia
    P2OUT |= BIT5;        // Pull-up
    P2IES |= BIT5;        // Flanco de bajada
    P2IFG &= ~BIT5;       // Limpiar flag
    P2IE |= BIT5;         // Habilitar interrupción
}

void configurarTimer() {
    TA0CTL = TASSEL_2 | ID_3 | MC_1; // SMCLK, divisor 8, modo up
    TA0CCR0 = 6250 - 1;              // 50ms (1MHz/8/6250)
    TA0CCTL0 |= CCIE;                // Habilitar interrupción
}