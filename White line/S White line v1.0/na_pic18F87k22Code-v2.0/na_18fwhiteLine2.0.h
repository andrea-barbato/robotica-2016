#include <18F87K22.h>
#device ADC=12

#FUSES NOWDT                   //No Watch Dog Timer
#FUSES WDT128                  //Watch Dog Timer uses 1:128 Postscale
#FUSES SOSC_DIG                //Digital mode, I/O port functionality of RC0 and RC1
#FUSES NOXINST                 //Extended set extension and Indexed Addressing mode disabled (Legacy mode)
#FUSES PUT                     //Power Up Timer
#FUSES NOBROWNOUT              //No brownout reset

#use delay(crystal=10MHz)

