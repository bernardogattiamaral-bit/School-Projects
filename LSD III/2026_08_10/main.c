
#include "io430.h"
#include "03_kb_lib_joel_cc_ddc.h"
#include "Lib_MLCD_v1.h"
#define stop 0
#define start 1
#define pause 2
#define Fclk 750e3
#define _100ms (long int) (Fclk * 100e-3)
#define _5ms   (long int)(Fclk *   5e-3)

//Variáveis globais
int estado = 0;
int segundo = 0;
char mudou = 0;

//Protótipo da função
void contador(int reset);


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
          //Coloca watchdog timer no modo intervalo com 1 segundo
          WDTCTL = WDTPW + WDTTMSEL + WDTCNTCL + WDTSSEL;
          //Interrupção do timer ligada
          IE1 |= WDTIE;
          PosiCursor(2,5);
          EnviaString("00:00:00");
        }
        break;
      case start:
        //Pausar o cronômetro
        if(Tecla == '2') {
          estado = pause;
          // Stop watchdog timer to prevent time out reset
          WDTCTL = WDTPW + WDTHOLD;
        }
        break;
      case pause:
        //Reiniciar o cronômetro
        if(Tecla == '3'){
          estado = start;
          //Coloca watchdog timer no modo intervalo com 1 segundo sem reiniciar
          WDTCTL = WDTPW + WDTTMSEL + WDTSSEL;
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
  //Verifica o flag
  if(mudou) {
    //Contagem dos segundos
    if(segundo < 59){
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
    //Zera variável flag
    mudou = 0;
  }
}
//Função de interrupção do watchdog timer que conta o tempo de 1 segundo, usando as variáveis 'segundo' e 'mudou'
#pragma vector = WDT_VECTOR
__interrupt void tempo(){
  //Incrementa segundo
  segundo++;
  //Ativa variável flag
  mudou = 1;
}
