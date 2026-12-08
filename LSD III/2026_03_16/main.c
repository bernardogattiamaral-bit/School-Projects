
#include "io430.h"
#include "intrinsics.h"

/*
Prog02: Sistema de segurança

1. Um sistema de segurança é constituído de 3 LEDs ligados nos pinos P1.0 a P1.2 
   e de três chaves on/off ligadas nos pinos P2.0 a P2.2. Os leds representam níveis
   de alarme conforme a Tabela 2.

CH2 CH1 CH0   LED0 LED1 LED2 Nível de alarme
0   0   0     0    0    0    0
0   0   1     1    0    0    1
0   1   0     1    0    0    1
0   1   1     1    1    0    2
1   0   0     1    0    0    1
1   0   1     1    1    0    2
1   1   0     1    1    0    2
1   1   1     1    1    1    3
Tabela 2 – Sensores e respetivos níveis de alarme.

2. Faça a codificação em C de um sistema que monitore o estado das chaves e indique
   nos leds o nível de alarme do sistema. Caso o sistema entre no nível 3 os 
   leds deverão piscar, nos demais casos os leds deverão ser acionados segundo
   condição descrita na tabela.
*/

//Configura o I/O do programa
void ConfigIO() {
  /*
    P1.0: S
    P1.1: S
    P1.2: S
    P2.0: E
    P2.1: E
    P2.2: E
  */
  
  P1DIR &= ~(BIT0 + BIT1 + BIT2);
  P1SEL &= ~(BIT0 + BIT1 + BIT2);
  P1DIR |= (BIT0 + BIT1 + BIT2);
  
  P2DIR &= ~(BIT0 + BIT1 + BIT2);
  P2SEL &= ~(BIT0 + BIT1 + BIT2);
  P2DIR |= ~(BIT0 + BIT1 + BIT2);
}

void main( void )
{
  // Stop watchdog timer to prevent time out reset
  WDTCTL = WDTPW + WDTHOLD;
  //Chama função I/O
  ConfigIO();
  
  while(1) {
    switch(P2IN & (BIT0 + BIT1 + BIT2)) {
    case 0:
      //Apaga todos os leds
      P1OUT &= ~(BIT0 + BIT1 + BIT2);
    break;
    
    case BIT0:
    case BIT1:
    case BIT2:
      //Acende 1 led
      P1OUT |= BIT0;
    break;
    
    case (BIT0 + BIT1):
    case (BIT0 + BIT2):
    case (BIT1 + BIT2):
      //Acende 2 leds
      P1OUT |= (BIT0 + BIT1);
    break;
    
    case (BIT0 + BIT1 + BIT2):
      //Acende todos os leds
      while(P2IN & (BIT0 + BIT1 + BIT2) == (BIT0 + BIT1 + BIT2)){
        P1OUT |= (BIT0 + BIT1 + BIT2);
        __delay_cycles(100000);
        P1OUT &= ~(BIT0 + BIT1 + BIT2);
        __delay_cycles(100000);
      }
    break;
    }
    P1OUT &= ~(BIT0 + BIT1 + BIT2);
  }
}
