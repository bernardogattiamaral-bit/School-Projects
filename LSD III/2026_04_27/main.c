/*
V2. Relé de falta de fase com interface alfanumérica
Elaborar uma nova versão do programa Prog01 que, agora, contará com a exibição,
no MLCD do status de cada fase, assim como da saída para a habilitação do motor.
Utilize a seguinte formatação no MLCD:

Colunas
1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16
Linha 1: F  a  s  e  s  :  A  B  C    M  o  t  o  r	
Linha 2:                   1  1  0    0					


Observação: Altere apenas a informação no MLCD que notadamente variou!



Prog01: Relé de falta de fase
Motores que são alimentados por um sistema trifásico só devem funcionar ser as
3 fases estiverem fornecendo energia. A falta de uma fase compromete severamente
o funcionamento do motor.

Elabore um sistema de monitoramento das 3 fases para que o funcionamento do 
motor só seja habilitado se houver a alimentação das 3 fases.

Considere que as seguintes entradas já tiveram os seus sinais condicionados
e que o nível 1 indica a presença da alimentação da fase correspondente.
P1.0 = Fase A
P1.1 = Fase B
P1.2 – Fase C

Utilize a saída P1.7 como a saída que vai fornecer o nível 1 para habilitar
o funcionamento do motor.
*/
#include "io430.h"
#include "intrinsics.h"
#include "Lib_MLCD_v1.h"

#define FASEA BIT2
#define FASEB BIT1
#define FASEC BIT0
#define motor P1OUT

void ConfigIO(void);

void main( void )
{
  char atual;
  char anterior = 0xFF;                                         //Número diferente de qualquer valor da variável atual
  // Stop watchdog timer to prevent time out reset
  WDTCTL = WDTPW + WDTHOLD;
  
  //Chama as funções de configuração do I/O e display
  ConfigIO();
  ConfigIO_MLCD();
  Init_MLCD();
  
  
  
  //Texto padrão do display
  PosiCursor(1,1);
  EnviaString("Fases:ABC Motor");
  
  
  //Ciclo infinito
  
  while(1) {
    atual = P1IN & (FASEA + FASEB + FASEC);
    //Verifica se as condições mudaram
    if(atual != anterior) {
      //Todas as fases ligadas
      if(atual  == (FASEA + FASEB + FASEC)){
        //Liga o motor
        PosiCursor(2,7);
        EnviaString("111 1");
        motor |= BIT7;          
        
      }
      else {
        //Desliga o motor
        PosiCursor(2,11);
        EnviaString("0");
        motor &= ~BIT7;
        
        //Verifica se a Fase A está ligada e se mudou no atual
        if((atual & FASEA) && (atual != anterior)) {
          PosiCursor(2,7);
          EnviaDado('1');
        } else if(atual != anterior) {
          PosiCursor(2,7);
          EnviaDado('0');
        }
        
        //Verifica se a Fase B está ligada e se mudou no atual
        if((atual & FASEB) && (atual != anterior)) {
          PosiCursor(2,8);
          EnviaDado('1');
        } else if(atual != anterior) {
          PosiCursor(2,8);
          EnviaDado('0');
        }
        
        //Verifica se a Fase C está ligada e se mudou no atual
        if((atual & FASEC) && (atual != anterior)) {
          PosiCursor(2,9);
          EnviaDado('1');
        } else if(atual != anterior) {
          PosiCursor(2,9);
          EnviaDado('0');
        }
      }
      
      //A variável atual torna-se a anterior
      anterior = atual;
    }
  }
}

//Configuração de I/O
void ConfigIO() {
  P1SEL &= ~(FASEA + FASEB + FASEC + BIT7);
  P1DIR &= ~(FASEA + FASEB + FASEC);
  P1DIR |= BIT7;
  P1OUT &= ~BIT7;               //Zera a saída do BIT7
}

