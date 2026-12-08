
/*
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

  

// Crie aqui seus defines
#define Fclk 750e3


#include "io430.h"

// Configuração da portas de E/S
void ConfigIO()
{
  /*  
    Bit0: E
    Bit1: E
    Bit2: E
    Bit7: S
  */
  P1DIR &= 0x78;
  P1DIR |= 0x80;
  P1SEL &= 0x78;
  
  
  
  
}

void main( void )
{ 
  // Stop watchdog timer to prevent time out reset
  WDTCTL = WDTPW + WDTHOLD;

  // Chama função I/O
  ConfigIO();  
  
  // Loop Principal
  while (1)
  {
    //Compara o valor das chaves para avaliar se as três estão ligadas
    if((P1IN & 0x07) == 0x07)
    {
      P1OUT |= 0x80;
    }
    else 
    {
      P1OUT &= 0x00;
    }
  }
}




