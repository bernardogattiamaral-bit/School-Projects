



/*
Elaborar um programa que faça o controle do acionamento do kit motor de passo do nosso laboratório (veja o Anexo I deste roteiro).
• As conexões entre o kit Motor de Passo e o kit MSP são apresentadas na figura abai-xo:
• Uma mensagem de abertura com a sua identificação, sua turma e o ano corrente de-verá ser exibida, durante 3 segundos, na primeira e na segunda linha do display.
• Serão utilizadas as teclas 2, 4, 5, 6 e 8. O display deverá estar sempre atualizado com a situação do motor. Portanto, devem ser sempre exibidas a direção de giro e a velo-cidade.
• A indicação de velocidade deverá ser exibida na primeira linha do display no formato “Velocidade = n” e a situação do motor (Parado, Esquerda, Direita) na segunda linha.
• A velocidade de giro do motor, deve ser de, no máximo 500 pps (intervalo de 2 ms), o que corresponde ao valor 9. Os demais valores (8, 7, 6, ...., 1) devem apresentar uma relação linear.
• Logo após o RESET o motor deve estar parado e o valor da velocidade deve ser igual a 5.
• As teclas e suas funções são:
Tecla Função “Mensagem no Display”
5 parar o motor “Parado”
4 girar para a esquerda “Esquerda”
6 girar para a direita “Direita”
2 aumentar a velocidade atualiza a velocidade
8 diminuir a velocidade atualiza a velocidade

*/

//Defines e diretivas
#include "io430.h"
#include <stdlib.h>
#include "03_kb_lib_joel_cc_ddc.h"
#include "Lib_MLCD_v1.h"

#define Parado 0
#define Esquerda -1
#define Direita 1
#define _3s (long int)(Fclk *   3)

//Variáveis globais
char VELOCIDADE = 5;
int GIRO = Parado;

//Função principal
void main( void )
{
  // Stop watchdog timer to prevent time out reset
  WDTCTL = WDTPW + WDTHOLD;
  
  //Configuração de I/O
  P1SEL &= ~(BIT0 + BIT1 + BIT2 + BIT3);
  P1DIR |= (BIT0 + BIT1 + BIT2 + BIT3);         //Bits 0 a 3 são colocados como saída
  
  //Configuração inicial do Timer_A: (parado)
  TACTL = TASSEL0 + TACLR + TAIE;
  TACCR0 = 66*5; // O valor *5 corresponde à condição inicial de velocidade = 5
  
  //Inicializa as funções do display e teclado
  tec_config();
  ConfigIO_MLCD();
  Init_MLCD();
  
  //Configuração do display inicial
  PosiCursor(1,2);
  EnviaString("Bernardo Gatti");
  PosiCursor(2,4);
  EnviaString("ELT3B 2026");
  __delay_cycles(_3s);
  
  //Display principal
  PosiCursor(1,2);
  EnviaString("Velocidade = 5");
  PosiCursor(2,1);
  EnviaString("Parado       ");
  
  //Inicializa a interrupção
  __enable_interrupt();
  
  //Loop infinito
  while(1){
    if(Tecla){
      switch(Tecla){
      case '4':
        if(GIRO != Esquerda){
          //Atualiza display para esquerda
          PosiCursor(2,1);
          EnviaString("Esquerda");
        }
        GIRO = Esquerda;
        //Para colocar o timer em funcionamento: (teclas 4 ou 6)
        TACTL |= MC0 + TACLR;
        
        break;
        
      case '6':
        if(GIRO != Direita){
          //Atualiza display para direita
          PosiCursor(2,1);
          EnviaString("Direita ");
        }
        GIRO = Direita;
        //Para colocar o timer em funcionamento: (teclas 4 ou 6)
        TACTL |= MC0 + TACLR;
        
        break;
      case '2':
        if(VELOCIDADE < 9){
          VELOCIDADE++;
          //Atualiza display aumenta velocidade
          PosiCursor(1,15);
          EnviaDado(0x30 + VELOCIDADE);
        }
        //Para alterar a velocidade: (teclas 2 ou 8)
        TACCR0 = (10 - VELOCIDADE) * 66;
        break;
        
      case '8':
        if(VELOCIDADE > 1){
          VELOCIDADE--;
          //Atualiza display diminui velocidade
          PosiCursor(1,15);
          EnviaDado(0x30 + VELOCIDADE);
        }
        //Para alterar a velocidade: (teclas 2 ou 8)
        TACCR0 = (10 - VELOCIDADE) * 66;
        break;
        
      case '5':
        if(GIRO != Parado){
          //Atualiza display para parado
          PosiCursor(2,1);
          EnviaString("Parado  ");
        }
        GIRO = Parado;
        //Para parar o timer: (tecla 5)
        TACTL &= ~MC0;
        break;
      }
      Tecla = 0;
    }
  }
}
//Função de interrupção do watchdog que incrementa o giro do motor de passo
#pragma vector = TIMERA1_VECTOR
__interrupt void Motor(){
  static int Step = 0;
  static int Estado[2][4] = {0x00, 0x00, 0x00, 0x00, //Parado
  0x0C, 0x06, 0x03, 0x09}; //seq. crescente = Esquerda e seq. decrescente = Direita 
  
  //Atribui o valor de giro do motor seguindo o vetor na direção definida
  P1OUT = Estado[abs(GIRO)][Step];
  Step = (GIRO+Step) & (BIT1 + BIT0);
  TACTL &= ~TAIFG;
}
