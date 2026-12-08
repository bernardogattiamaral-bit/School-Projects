/*      Prog04: Anunciador visual

Elabore um programa para o kit MSP430F1611 que implemente a função de anunciador visual
de paradas do metrô, para atender aos deficientes auditivos.

Durante as viagens do metrô, o condutor anuncia pelos autofalantes o nome da próxima parada.

Mas os deficientes auditivos precisam desta informação de forma visual, em um display 
por exemplo.  

Na primeira linha do display será exibida a frase “Proxima parada:” e na segunda linha, 
o nome da estação.

	1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16
Linha 1:P r o x i m a   p a  r  a  d  a  :	
Linha 2:E s t   V i l a r i  n  h  o			

O início de uma viagem acontece na primeira estação listada abaixo. O condutor é responsável 
por gerar um pulso de nível alto em P1.0 logo que ocorrer a partida de uma estação, para 
que a mensagem no display exiba o nome da próxima estação. 
Lembre-se que ao chegar a um dos extremos da linha, a composição retorna, passando pelas
estações, agora em sentido inverso. 
A cada novo anúncio de estação, o bit P1.7, que comandará uma lâmpada, 
que deverá acender por 3 segundos, fazendo o reforço com a sinalização visual.

Lista de estações:
"Est VILARINHO   "
"Est FLORAMAR    "
"Est WALDO LOBO  "
"Est 1o. DE MAIO "
"Est SAO GABRIEL "
"Est MINAS SHOPP "
"Est J. CANDIDO  "  
"Est SANTA INES	 "
"Est HORTO	 "
"Est STA TEREZA	 "
"Est STA EFIGENIA"
"Est CENTRAL	 "
"Est LAGOINHA    "
"Est C. PRATES	 "
"Est CALAFATE	 "
"Est GAMELEIRA	 "
"Est VILA OESTE	 "
"Est ELDORADO	 "

Sugestão: criar uma matriz de caracteres
char Estacoes[18][17] = {"Est VILARINHO   ",
                         "Est FLORAMAR    ",
                     assim por diante       };*/
#include "io430.h"
#include "Lib_MLCD_v1.h"
#define LAMP P1OUT
#define _3s (long int) (Fclk*1)


//Configuração de I/O
void ConfigIO() {
  P1SEL &= ~(BIT1 + BIT7);
  P1DIR &= ~ BIT1;
  P1DIR |= BIT7;
  P1OUT &= ~BIT7;              //Zera o BIT7 na saída
}

//Função que mostra a próxima estação no display
void gerenciaMetro(int prox_parada) {
  //Matriz com todas as estações
  char Estacoes[18][17] = {
    "VILARINHO   ",
    "FLORAMAR    ",
    "WALDO LOBO  ",
    "1o. DE MAIO ",
    "SAO GABRIEL ",
    "MINAS SHOPP ",
    "J. CANDIDO  ", 
    "SANTA INES	 ",
    "HORTO	 ",
    "STA TEREZA	 ",
    "STA EFIGENIA",
    "CENTRAL	 ",
    "LAGOINHA    ",
    "C. PRATES	 ",
    "CALAFATE	 ",
    "GAMELEIRA	 ",
    "VILA OESTE	 ",
    "ELDORADO	 "
  };
  
  PosiCursor(2,5);
  EnviaString(Estacoes[prox_parada]);
}

void main( void )
{
  int cont = 1;
  
  // Stop watchdog timer to prevent time out reset
  WDTCTL = WDTPW + WDTHOLD;

  //Chama as funções de configuração do I/O e display
  ConfigIO();
  ConfigIO_MLCD();
  Init_MLCD();
  
  //Texto padrão do display
  PosiCursor(1,1);
  EnviaString("Proxima parada:");
  PosiCursor(2,1);
  EnviaString("Est ");
  
  while(1){
    char sinal_estacao = P1IN & BIT1;
      if((cont < 18) && (sinal_estacao == BIT1)) {
        gerenciaMetro(cont);
        cont++;
        LAMP |= BIT7;           //Liga a lâmpada por 3 segundos
        __delay_cycles(_3s);
        LAMP &= ~BIT7;
        __delay_cycles(_3s);    //Desliga a lâmpada por 3 segundos
        
      }else if(sinal_estacao == BIT1) {
        gerenciaMetro(cont);
        cont--;
        LAMP |= BIT7;           //Liga a lâmpada por 3 segundos
        __delay_cycles(_3s);
        LAMP &= ~BIT7;
        __delay_cycles(_3s);    //Desliga a lâmpada por 3 segundos
      } 
  }
}
