#include <naUlt_SFR08CA.h>
#include "na_lcd4x20D2Free.c"      //Driver display LCD-Txt

#include "na_srf08.c"      //Routine gestione SRF08 Ultrasonic sensor
// Address location I2C SRF08 device to change
#define old_addr 0xE8  //old I2C address to chane
#define new_addr 0xE0  // new I2C address to change

#include "na_80iodevice.c"   //Routine gestione I/O NA_anxaPic80

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: Main                                               
++ Description: Main function                          
++ Author: na -> Nicola Amoroso                                 
++ Parameters: Void                                             
++ Returned: Void                                               
+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
void main() {
//   unsigned int8 rangehigh;
//   unsigned int16 range;
   setup_timer_3(T3_DISABLED | T3_DIV_BY_1);
   setup_timer_4(T4_DISABLED,0,1);
   setup_timer_5(T5_DISABLED | T5_DIV_BY_1);
   setup_timer_6(T6_DISABLED,0,1);
   setup_timer_7(T7_DISABLED | T7_DIV_BY_1);
   setup_timer_8(T8_DISABLED,0,1);
   setup_timer_10(T10_DISABLED,0,1);
   setup_timer_12(T12_DISABLED,0,1);

   setup_comparator(NC_NC_NC_NC);// This device COMP currently not supported by the PICWizard

   delay_ms(1000);
   init_I2C();       //Init I2C bus
   delay_ms(100);
   lcd_init();
   delay_ms(100);
   presentation();   //Videata iniziale presentazione progetto
/*
    lcd_gotoxy(6,3);
   printf(lcd_putc,"%x", old_addr);
   delay_ms(5);
   lcd_gotoxy(15,3);
   printf(lcd_putc,"%x", new_addr);
*/
   delay_ms(5);
   change_address(new_addr, old_addr);
   delay_ms(50);
   lcd_gotoxy(14,4);
   printf(lcd_putc,"Done!");
   beep();
   while(TRUE);
}
