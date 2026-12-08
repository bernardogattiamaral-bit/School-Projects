
#include "io430.h"
#include "Lib_MLCD_v1.h"
#include "03_kb_lib_joel_cc_ddc.h"
void main( void )
{
  // Stop watchdog timer to prevent time out reset
  WDTCTL = WDTPW + WDTHOLD;

  
}
