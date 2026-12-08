/* Cabeçalho:
  Nome do programa: REV01
  Descrição do programa: Elaborar um fragmento de programa que configure 
  toda a porta P1 como entrada e toda a porta P2 como saída.
  */
  

// Crie aqui seus defines
#define Fclk 750e3


#include "io430.h"


// Definição de variáveis globais
// Tem que ter uma justificativa muito importante para criar uma variável global


// Apresentação de protótipo das funções que foram definidas após a função maim
void ConfigIO();



void main( void )
{
  //Crie as variáveis locais sempre no inicio de cada função
  
  
  
  // Stop watchdog timer to prevent time out reset
  WDTCTL = WDTPW + WDTHOLD;
  
  
  // Configuração de periféricos
  // 1a possibilidade: inserir linhas de código abaixo
  // Não recomendado para muitas linhas
  
  // 2a possibilidade: criar uma função
  ConfigIO();  
  
   
  
  
  // Definição de funções antes do main
  
  // Loop Principal
  while (1)
  {
    // Evite criar variáveis dentro de loops. Principalmente as inicializadas.
    
    
  }
}


// Configuração da portas de E/S
void ConfigIO()
{
  // Variavel local desta função.
  
  
  
  
  
}

