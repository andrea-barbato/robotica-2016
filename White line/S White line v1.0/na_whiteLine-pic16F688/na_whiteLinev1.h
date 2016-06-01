#include <16F688.h>
#device ADC=10

#FUSES NOWDT                   //No Watch Dog Timer
#FUSES PUT                     //Power Up Timer
#FUSES NOBROWNOUT              //No brownout reset

#use delay(internal=8000000)
//#use FIXED_IO( C_outputs=PIN_C5,PIN_C2,PIN_C1 )
#define sensA PIN_A0
#define sensB PIN_A1
#define sensC PIN_A2
#define outC1 PIN_C2
#define outC2 PIN_C3
#define outIntr PIN_C0



