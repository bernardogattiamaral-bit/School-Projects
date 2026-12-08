
#include "io430.h"
#include "03_kb_lib_joel_cc_ddc.h"
#include "Lib_MLCD_v1.h"
#define stop 0
#define start 1
#define pause 2
#define _100ms (long int) (Fclk * 100e-3)
#define _5ms   (long int)(Fclk *   5e-3)

//Protótipo da função
void contador(int reset);

//Variável global
char Tecla = 0;

void main( void )
{
  // Stop watchdog timer to prevent time out reset
  WDTCTL = WDTPW + WDTHOLD;
  
  //Inicializa as funções do display e teclado
  tec_config();
  ConfigIO_MLCD();
  Init_MLCD();
  
  //Configura o texto inicial no display
  EnviaString("Cronometro JK");
  int estado = 0;
  
  //Inicializa a interrupção
  __enable_interrupt();

  while(1){
    if(Tecla) {
      //Máquina de estado
      switch(estado) {
      case stop:
        //Iniciar o cronômetro
        if(Tecla == '1') {
          estado = start;
          PosiCursor(2,5);
          EnviaString("00:00:00");
        }
        break;
      case start:
        //Pausar o cronômetro
        if(Tecla == '2') {
          estado = pause;
        }
        break;
      case pause:
        //Reiniciar o cronômetro
        if(Tecla == '3'){
          estado = start;
        }
        //Resetar o cronômetro
        if(Tecla == '0') {
          estado = stop;
        }
        break;
      }
    }
    //Chama a função do contador 
    if(estado == start){
      contador(0);
    } else if(estado == stop){
      contador(1);
    }
  }
}
//Função de contagem do cronômetro. Parâmetro de entrada: reset
void contador(int reset){
  static int mili = 0;
  static int segundo = 0;
  static int minuto = 0;
  static int hora = 0;
  
  //Verifica se o cronômetro chegou no máximo
  if(hora == 23 && minuto == 59 && segundo == 60){
    reset = 1;
  }
  //Reseta o contador
  if(reset) {
    segundo = 0;
    minuto = 0;
    hora = 0;
    PosiCursor(2,5);
    EnviaString("00:00:00"); 
    return;
  }
  //Contagem de milissegundos (omissa)
  if(mili <= 10){
    mili++;
    __delay_cycles(_100ms);
  } else {
    mili = 0;
    //Contagem dos segundos
    if(segundo < 59){
      segundo++;
      PosiCursor(2,11);
      EnviaDado((segundo / 10) + '0');
      EnviaDado((segundo % 10) + '0');
    } else {
      segundo = 0;
      //Contagem dos minutos
      if(minuto < 59){
        minuto++;
        PosiCursor(2,8);
        EnviaDado((minuto / 10) + '0');
        EnviaDado((minuto % 10) + '0');
      } else {
        minuto = 0;
        //Contagem das horas
        if(hora < 23){
          hora++;
          PosiCursor(2,5);
          EnviaDado((hora / 10) + '0');
          EnviaDado((hora % 10) + '0');
        }
      }
    }
  }
}

//Função da interrupção
/*
#pragma vector = PORT2_VECTOR
__interrupt void PARA_TECLA() {
  __delay_cycles(_5ms);
  if((BIT0 || BIT1 || BIT2)){
    Tecla = tec_rd(); 
  }
  #if defined (__MSP430F149__)          //Para o kit 149
      P6OUT |= BIT4+BIT5+BIT6+BIT7;     //Define P6.4 a P6.7 para 1 na saída
  #elif defined (__MSP430F1611__)       //Para o kit 1611
      P3OUT |= BIT0+BIT1+BIT2+BIT3;     //Define P3.0 a P3.3 para 1 na saída
  #endif
  P2IFG &= ~(BIT0+BIT1+BIT2);           //Zera os flags
}
*/