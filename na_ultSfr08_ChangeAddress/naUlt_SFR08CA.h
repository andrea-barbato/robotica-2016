#include <18F87k22.h>
#device adc=12

#FUSES NOWDT                    //No Watch Dog Timer
#FUSES WDT128                   //Watch Dog Timer uses 1:128 Postscale
#FUSES SOSC_DIG                 //Digital mode, I/O port functionality of RC0 and RC1
#FUSES NOXINST                  //Extended set extension and Indexed Addressing mode disabled (Legacy mode)
#FUSES HSM                      //High speed Osc, medium power 4MHz-16MHz
#FUSES NOPLLEN                  //4X HW PLL disabled, 4X PLL enabled in software
#FUSES NOBROWNOUT               //No brownout reset
//#FUSES WDT_SW                   //No Watch Dog Timer, enabled in Software

#use delay(clock=10000000)
#ifndef brd_SDA
  #define brd_SDA PIN_C4
  #define brd_SCL PIN_C3
#endif
#use i2c(Master,Fast,sda=brd_SDA,scl=brd_SCL)

