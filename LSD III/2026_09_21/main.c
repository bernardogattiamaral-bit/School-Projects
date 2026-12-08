/*Um ciclista deseja ser informado, por um sinal luminoso, toda vez que percorre a
distância de 1 km. Ele tem um sensor acoplado à roda de sua bike que gera um pulso a
cada metro. Elabore um programa que desempenhe esta função. Lembre-se que uma
bike pode atingir velocidades de até 60 km/h. Isto equivale a um 16.67 pulsos por
segundo.
• Para facilitar a depuração, vamos exibir a contagem dos pulsos do TAR na primeira linha do
display.
• Vamos utilizar o pino P1.0 como entrada TACLK, que é uma função especial.
• Nesta aplicação podemos considerar que os pulsos são “rápidos”, sendo assim, não será seguro
detectar 1000 pulsos por polling.
• Uma boa sugestão é limitar a contagem do TAR a 1000. Desta forma uma interrupção será gerada
a cada grupo de 1000 pulsos. A RTI fará o acendimento do LED.
• O apagamento pode ser feito por polling, como uma das tarefas do loop principal.
25
*/
#include "io430.h"
#include "Lib_MLCD_v1.h"

#define _1s (long int)(Fclk *   1)

void main( void )
{
  // Stop watchdog timer to prevent time out reset
  WDTCTL = WDTPW + WDTHOLD;
  
    //Inicializa as funções do display 
  ConfigIO_MLCD();
  Init_MLCD();
  
  P1SEL |= BIT0;                      //Coloca P1.0 como função especial do TAR
  P1DIR |= BIT1;                      //Coloca P1.1 como saída para ligar o LED
  //Configuração do Timer A0
  TACTL = TASSEL_0 + ID_0 + MC_1 + TACLR;
  TACCR0 = 10;                          //Define 1000 pulsos como o valor a ser contabilizado
  TACCTL0 |= CCIE;                        //Liga a interrupção do capture/compare do Timer A0
  
  EnviaString("Distancia:");
  PosiCursor(2,1);
  EnviaDado(0000);
  
  __enable_interrupt();
  
while(1){
  if(P1OUT == BIT1){
    __delay_cycles(_1s);
    P1OUT &= ~BIT1;
  }
  }
}

#pragma vector = TIMERA0_VECTOR
__interrupt void PiscaKM(){
  P1OUT |= BIT1;
  TACCTL0 &= CCIFG;
}