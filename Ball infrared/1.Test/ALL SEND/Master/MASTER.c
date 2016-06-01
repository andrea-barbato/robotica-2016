#include <MASTER.h>
#include "na_lcd_4x20D2Free.c"
#define   slave   0x10  //Indirizzo device I2C Slave
#define BUZZER  PIN_D2     //Buzzer di sistema
#define LED PIN_D3

int8 data, Pos, soglia=238;   //Dati scambiati via I2C
int1 intF=FALSE;

void beep(void)   {
   output_high(Buzzer);
   delay_ms(80);
   output_low(Buzzer);
}

#int_EXT
void  EXT_isr(void) { //Interrupt su RB0     
    intF=TRUE;    //Abilita flag corrispondente  
    clear_interrupt(INT_EXT);
}

void  doc_i2c()   {  
  int8 bo, i=0;
  while( i!=2) {
    i++;
    i2c_start();
    i2c_write(slave+1);    
    switch(i)   {
       case  1: data=i2c_read(1); //Legge dato con attesa Ack
                Pos=i2c_read(1); //Legge dato con attesa Ack
                break;
       case  2: bo=i2c_read(1);   //Legge dato con attesa Ack
                break;   
       i2c_stop();
    }
  }
}



void mSend_i2c()  {
  i2c_start();
  i2c_write(slave);
  i2c_write(soglia); 
  i2c_stop();
}


void main() {

   port_b_pullups(TRUE);    //Pullup PORTB
   setup_adc_ports(sAN0);
   setup_adc(ADC_CLOCK_INTERNAL|ADC_TAD_MUL_8);
   setup_timer_3(T3_DISABLED | T3_DIV_BY_1);
   setup_timer_4(T4_DISABLED,0,1);
   setup_timer_5(T5_DISABLED | T5_DIV_BY_1);
   setup_timer_6(T6_DISABLED,0,1);
   setup_timer_7(T7_DISABLED | T7_DIV_BY_1);
   setup_timer_8(T8_DISABLED,0,1);
   setup_timer_10(T10_DISABLED,0,1);
   setup_timer_12(T12_DISABLED,0,1);
   clear_interrupt(INT_EXT);
   enable_interrupts(INT_EXT);
   enable_interrupts(GLOBAL);

   setup_comparator(NC_NC_NC_NC);// This device COMP currently not supported by the PICWizard
   
   beep();
   lcd_init(); 
   lcd_gotoxy(1,1);
   lcd_putc("Data:");
   lcd_gotoxy(12,1);
   lcd_putc("Pos:");
   delay_ms(1);
   lcd_gotoxy(1,2);
   lcd_putc("Valore soglia:");
   delay_ms(500);
   beep();
   set_adc_channel(0);    //Selezione il canale 0 dell'ADC (AN0 - RA0)
   delay_us(100);     //20 microsecondi per set livelli hardware
   
//   mSend_i2c();
   lcd_gotoxy(16,2);
   printf(lcd_putc,"%u  ", soglia); 
   delay_ms(50);
   char invia[10];
   while(TRUE){
   
      
//      beep();
      for(int8 i=0; i<18; i++){
         while(input(pin_b0)){}
         doc_i2c(); //Legge il valore inviato dallo slave
         lcd_gotoxy(7,1);
         printf(lcd_putc,"%u  ", data);
         lcd_gotoxy(17,1);
         printf(lcd_putc,"%u ", Pos);  
         delay_ms(100);
         sprintf(invia,"%02u%03u",pos,data);
         printf(invia);
      }
      if(intF)  {
        intF=FALSE;
        beep();        
        soglia=read_adc();  //leggo corrispondente valore di soglia       
        lcd_gotoxy(16,2);
        printf(lcd_putc,"%u  ", soglia); 
        delay_ms(50);
        mSend_i2c();
      }
   }
}
