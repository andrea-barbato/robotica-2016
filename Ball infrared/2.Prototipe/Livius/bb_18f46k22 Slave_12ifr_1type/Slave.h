#include <18F46K22.h>
#device adc=8

#FUSES NOWDT                   //No Watch Dog Timer
#FUSES WDT128                  //Watch Dog Timer uses 1:128 Postscale
#FUSES INTRC_IO                //Internal RC Osc, no CLKOUT
#FUSES NOPLLEN                 //4X HW PLL disabled, 4X PLL enabled in software
#FUSES PUT                     //Power Up Timer
#FUSES NOBROWNOUT              //No brownout reset
//#FUSES WDT_SW                  //No Watch Dog Timer, enabled in Software
#FUSES NOLVP                   //No low voltage prgming, B3(PIC16) or B5(PIC18) used for I/O
#FUSES NOXINST                 //Extended set extension and Indexed Addressing mode disabled (Legacy mode)

#use delay(int=8000000)

#use i2c(Slave,Fast,sda=PIN_C4,scl=PIN_C3,address=0x10)

