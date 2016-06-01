#include <18F87K22.h>
#device ADC=12

#FUSES NOWDT           //No Watch Dog Timer
#FUSES WDT128          //Watch Dog Timer uses 1:128 Postscale
#FUSES NOXINST         //Extended set extension and Indexed Addressing mode disabled (Legacy mode)
#FUSES NOBROWNOUT      //No brownout reset
#define LOOP() WHILE(TRUE)

#use delay(crystal=10MHz)
// ACTIVE RS232
//#use rs232(baud=115200,parity=N,xmit=PIN_C6,rcv=PIN_C7,bits=8,stream=PORT1)//
/////////////////////////////////////////////////////////////////////////////
#use i2c(Master,Fast,sda=Pin_C4,scl=Pin_C3)

