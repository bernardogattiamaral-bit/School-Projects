/*
Nome: Lib_MLCD_v1.h
Versão: 1
Data: abril/2026

Biblioteca de funções básicas para a operação de display alfanumérico
de 2 linhas de 16 caracteres cada, compatível com o chip controlador
HD44780.

Funções disponíveis:
ConfigIO_MLCD
Init_MLCD
EnviaDado
EnviaComando
EnviaString
PosiCursor
*/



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

//Função que envia uma string para ser exibido no MLCD
void EnviaString (char *string) {
  char max_cont = 0;       //Cria a variável de contagem
  while ((*string != 0x00) & (max_cont < 16)) {
    EnviaDado(*string);    //Usa a função EnviaDado para mandar cada caractere por vez
    string++;              //Avança para o próximo caractere da string
    max_cont++;
  }
}

void PosiCursor (int linha, int coluna) {
  if((coluna > 0) && (coluna < 16)) {
    if(linha == 1){
      EnviaComando(0x80 + (coluna - 1));      //O número 0x80 é a posição inicial do display na linha 1
    }
    if(linha == 2){
      EnviaComando(0xC0 + (coluna - 1));      //O número 0xC0 é a posição inicial do display na linha 2
    }
    if(linha > 2) {
      return;
    }
  } else {
    return;
  }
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
  
  // Liga o Display e Cursor 
  EnviaComando(0x0C);
  
  // Seleciona o deslocamento do cursor à direita
  EnviaComando(0x06);
  
  // Limpa display
  EnviaComando(0x01);
  __delay_cycles(_2ms);
}



