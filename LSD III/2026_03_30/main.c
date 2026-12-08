/*
1. Escreva dois caracteres no MLCD

2. Altere o programa anterior para exibir CEFET-MG centralizado na primeira linha e o seu nome na segunda linha
Mantenha essa exibição por 5 segundos e depois escreva "Bom dia" na primeira linha
*/

#include "io430.h"


#define Enable BIT6
#define RS BIT7
#define Fclk 750e3
#define _100us (long int)(Fclk * 100e-6)
#define _250ms (long int)(Fclk * 250e-3)
#define _5ms   (long int)(Fclk *   5e-3)
#define _2ms   (long int)(Fclk *   2e-3)
#define _5s    (long int)(Fclk *      5)

/*
Função que configura os bits de IO ligados ao MLCD
P5OUT = barramento de dados
P3.7 = pino RS
P3.6 = pino Enable
*/
void ConfigIO_MLCD()
{
  P5SEL = 0x00;                         //Configura todo o pino 5 como função principal
  P5DIR = 0xFF;                         //Configura todo o pino 5 como saída
  P3SEL &= ~(Enable + RS);              //Configura os pinos RS e Enable como função principal
  P3DIR |= Enable + RS;                 //Configura os pinos RS e Enable como saída
  
}

// Função que gera o pulso de Enable no MLCD
void Envia()
{
  P3OUT &= ~Enable;
  P3OUT |=  Enable;
  P3OUT &= ~Enable;
  __delay_cycles(_100us);
}


// Função que envia um comando/configuração para o MLCD
void EnviaComando(char comando)
{
  P5OUT = comando;
  P3OUT &= ~RS;       // Seleciona a opção de comando para o MLCD
  Envia();            // Gera o pulso de Enable
}

// Função que envia um caractere para ser exibido no MLCD
void EnviaDado(char Dado)
{
  P5OUT = Dado;
  P3OUT |=  RS;       // Seleciona a opção de exibição de caracteres no MLCD
  Envia();            // Gera o pulso de Enable
}

// Envia a sequencia de inicialização obrigatória do MLCD
void Init_MLCD() 
{
  // Delay para estabilização da tensão de alimentação
  __delay_cycles(_250ms);
  
  // Seleciona inteface de 8 bits; duas linhas de exibição e matriz 5x8
  EnviaComando(0x38);
  
  // Delay sugerido pel fabricante
  __delay_cycles(_5ms);
  
  // Descrever
  EnviaComando(0x0E);
  
  // Descrever
  EnviaComando(0x06);
  
  // Limpa display
  EnviaComando(0x01);
  __delay_cycles(_2ms);
}




void main( void )
{
  // Stop watchdog timer to prevent time out reset
  WDTCTL = WDTPW + WDTHOLD;
  
  ConfigIO_MLCD();     // Configura os bits de IO ligados ao MLCD
  
  Init_MLCD();         // Envia a sequencia de inicialização obrigatória do MLCD
  
  EnviaComando(0x84);   //Função de comando que centraliza o texto na primeira linha
  EnviaDado('C');
  EnviaDado('E');
  EnviaDado('F');
  EnviaDado('E');
  EnviaDado('T');
  EnviaDado('-');
  EnviaDado('M');
  EnviaDado('G');
  
  EnviaComando(0xC0);   //Função de comando que coloca o texto no início da segunda linha
  EnviaDado('B');
  EnviaDado('e');
  EnviaDado('r');
  EnviaDado('n');
  EnviaDado('a');
  EnviaDado('r');
  EnviaDado('d');
  EnviaDado('o');
  EnviaDado(' ');
  EnviaDado('G');
  EnviaDado('a');
  EnviaDado('t');
  EnviaDado('t');
  EnviaDado('i');
  
  __delay_cycles(_5s);
  
  EnviaComando(0x80);   //Função de comando que coloca o texto no início da primeira linha
  EnviaDado('B');
  EnviaDado('O');
  EnviaDado('M');
  EnviaDado(' ');
  EnviaDado('D');
  EnviaDado('I');
  EnviaDado('A');
  EnviaDado(' ');
  EnviaDado(' ');
  EnviaDado(' ');
  EnviaDado(' ');
  EnviaDado(' ');
  EnviaDado(' ');
  EnviaDado(' ');
  EnviaDado(' ');
}

