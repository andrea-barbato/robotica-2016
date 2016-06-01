#include <Slave_wl_4sens.h>

int1 IntrA = FALSE;           //Flag di controllo dell'interrupt sulla porta A
int8 statePortA = 0;             //Legge i valori logici derivanti dai sensori

#int_RA
void RA_isr(void) {
   intrA = TRUE;                  //Se a TRUE svolge la routine dell'interrupt 
                                  //nel main
   statePortA = (input_a() & 0x17); 
                             //Salva i valori dei white sensor nei primi 4 bit
                             //in logica negativa
} 

void sensA_ON(void) {
   output_low(outC1);
   output_low(outC2);
}

void sensB_ON(void) {
   output_high(outC1);
   output_low(outC2);
}

void sensC_ON(void) {
   output_low(outC1);
   output_high(outC2);
}

void sensD_ON(void) {
   output_high(outC1);
   output_high(outC2);  
}

/*void sensAB_ON(void) {
   output_low(outC1);
   output_low(outC2);
}

void sensBC_ON(void) {
   output_low(outC1);
   output_high(outC2);
}

void sensCD_ON(void) {
   output_high(outC1);
   output_low(outC2);
}

void sensAC_ON(void) {  //DA
   output_high(outC1);
   output_high(outC2);
}*/

void intrAdvise(void) {
  output_low(outIntr);
  delay_ms(1);
  output_high(outIntr);
  delay_ms(20);
}


void main() {
   
   enable_interrupts(INT_RA);
   enable_interrupts(GLOBAL);
   delay_ms(1);
   
   statePortA = (input_a() & 0x17);        //Leggo lo stato dei 4 pin di input
   delay_ms(1);
   while(TRUE) {
   
      statePortA = (input_a() & 0x17); 
      
      if(IntrA == TRUE){                 
         IntrA=FALSE;
         switch(statePortA){
   //CASI SINGOLO SENSORE LETTO
             case 0x16:                      //Invio al master la combinazione
               sensA_ON();                   //per il sensore A
               intrAdvise();  
               break;
            
            case 0x15:                       //Invio al master la combinazione
               sensB_ON();                   //per il sensore B
               intrAdvise();
               break;
            
            case 0x13:                       //Invio al master la combinazione
               sensC_ON();                   //per il sensore C
               intrAdvise();
               break;
            
            case 0x07:                       //Invio al master la combinazione
               sensD_ON();                   //per il sensore D
               intrAdvise();
               break; 
   //CASI DI PIU' SENSORI LETTI
            case 0x14:                       //Invio al master la combinazione          
               sensA_ON();                   //per i sensori A e B
               intrAdvise();
               sensB_ON();
               intrAdvise();
               break;
            
            case 0x12:                       //Invio al master la combinazione
               sensA_ON();                   //per i sensori A e C
               intrAdvise();
               sensC_ON();                   
               intrAdvise();
            
            case 0x06:                       //Invio al master la combinazione
               sensA_ON();                   //per i sensori A e D
               intrAdvise();
               sensD_ON();
               intrAdvise();
               break;
            
            case 0x05:                       //Invio al master la combinazione
               sensB_ON();                   //per i sensori B e D
               intrAdvise();
               sensD_ON();
               intrAdvise();
               break;
            
            case 0x11:                       //Invio al master la combinazione
               sensC_ON();                   //per i sensori C e B
               intrAdvise();
               sensB_ON();
               intrAdvise();
               break;
            
            case 0x03:                       //Invio al master la combinazione 
               sensC_ON();                   //per i sensori C e D
               intrAdvise();
               sensD_ON();
               intrAdvise();
               break;                 
         }
      }
   }
}
