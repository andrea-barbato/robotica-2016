#include <Elettro.h>    //Non copiare questa riga di codice
/* =============================================================================
       Copiare le righe di codice sottoriportate nel file "mioprogetto.c"
============================================================================= */
#include <na_lcd4x20D2Free.c>
#include <string.h>
#include <na_RS232VTf.c>     //Libreria ricezione seriale RS232
#include <math.h>
#include <testVT.c>


void main() {
// ================================================================ System Setup
  setup_timer_3(T3_DISABLED | T3_DIV_BY_1);
//  setup_low_volt_detect(FALSE);
  clear_interrupt(INT_RDA);
  enable_interrupts(INT_RDA);
  enable_interrupts(GLOBAL);
  lcd_init();                             //Init display LCD
  delay_ms(10);                           //Delay 10 ms
// ============================================================ System Setup end
// =============================== TODO USER CODE ==============================
   while(true){
      testRec();
      printf("\r");
   }

}
