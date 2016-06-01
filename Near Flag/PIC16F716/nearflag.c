#include <nearflag.h>
#define nS        4
#define OUT       PIN_B0
#define SOGLIA    123

void main()
{
   int8 temp=255;
   setup_adc_ports(ALL_ANALOG);
   setup_adc(ADC_CLOCK_INTERNAL);
   while(TRUE)
   {
      temp=255;
      for(int8 i=0; i<nS; i++){
         set_adc_channel(i);
         delay_us(100);
         int8 val=0;
         for(int8 j=0; j<8; j++){
            val+=read_adc();
            delay_us(100);
         }
         if((val>>3)<temp)
            temp=val>>3;
      }
      if(temp<SOGLIA)   output_high(OUT);
      else              output_low(OUT);
   }

}
