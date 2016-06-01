#include <Slave.h>

#define  slave 0x10 //Address slave device
#define buzzer Pin_C0
#define nIR    18
#define NEARPIN   PIN_D0
#define SOGLIAN   230

int8 data=0,pos=0,data_temp=0, pos_temp=0, state, soglia=230, nearFLAG=0;

//Beep function
void beep(void) {
  output_high(buzzer);
  delay_ms(75);
  output_low(buzzer);
}
//Double Beep function
void dbeep(void) {
  output_high(buzzer);
  delay_ms(75);
  output_low(buzzer);
  delay_ms(250);
  output_high(buzzer);
  delay_ms(75);
  output_low(buzzer);
}

#int_SSP
void  SSP_isr(void) {
  state= i2c_isr_state();
  if(state>=0x80) {
  switch ( state) {
    case  0x80: i2c_write(data);  //Il Master chiede i dati
                break;
    case  0x81: i2c_write(Pos); 
                break;
    case  0x82: i2c_write(nearFLAG);
                break;
    case  0x83: i2c_write(Slave+1);
                break;
  }
  } else {
      switch(state) {
      case  0x00: i2c_read();  //Il Master invia dati-Leggi indirizzo slave
                  break;
      case  0x01: soglia=i2c_read(0); //Il master ha inviato il valore 
                  break;                  //di soglia - Leggilo!
     
      } //End switch(state)
    }
}

///////////////////////////////////////////////////////////////////////////////
//Assegnazione Coeficente di sensibilità in base al sensore letto
//NB: PIU' ALTO E' IL COEFICENTE PIU' AUMENTA LA SENSIBILITA' DEL SENSORE!!
float Coef_Pos(int8 posx){
   float coef;
   switch(posx){
      case 1:   coef=1.15;  break;
      case 2:   coef=1.0;  break;
      case 3:   coef=1.0;  break;   //
      case 4:   coef=1.0;  break;
      case 5:   coef=1.0;  break;
      case 6:   coef=1.0;  break;
      case 7:   coef=1.0;  break;   //
      case 8:   coef=1.0;  break;
      case 9:   coef=1.0;  break;
      case 10:  coef=1.0;  break;
      case 11:  coef=1.0;  break;
      case 12:  coef=1.0;  break;
      case 13:  coef=1.0;  break;
      case 14:  coef=1.0;  break;
      case 15:  coef=0.75;  break;
      case 16:  coef=1.0;  break;
      case 17:  coef=1.0;  break;   //
      case 18:  coef=1.0;  break;
      case 19:  coef=1.0;  break;
      case 20:  coef=1.0;  break;
   }
   return(coef);
}
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
//CONVERT pos_temp TO i
//Dato il valore della posizione dell'IFR questa funzione genera il valore
//rispettivo del channel dell'Adc in base alla posizione data. Ciò ci sarà 
//utile per poter utilizzare direttamente la posizione nominale degli IFR da noi
//assegnata e quindi lineare invece del più confuso ordine dei channel degli 
//ADC ad essi assegnati.
//Sfasamento che rende i channel dell'Adc non lineari: //&
//Per ulteriori chiarimenti vedi funzione: Convert_Ch_Pos();
//situata più sotto.
int8 Convert_Pos_Ch(int8 posx){    //i=Convert_Pos_I(pos_temp);      
   int8 ind;
   switch(posx){
      case 1:  ind=0;  break;
      case 2:  ind=1;  break; 
      case 3:  ind=2;  break;
      case 4:  ind=3;  break;
      case 5:  ind=4;  break;
      case 6:  ind=5;  break;
      case 7:  ind=6;  break;
      case 8:  ind=7;  break;
      case 9:  ind=8;  break;
      case 10: ind=9;  break;
      case 11: ind=10; break;
      case 12: ind=11; break;
      case 13: ind=12; break;
      case 14: ind=13; break;
      case 15: ind=14; break; //&      //Da Channel=pos-1;
      case 16: ind=17; break; //&      //a  Channel=pos+1;
      case 17: ind=18; break; 
      case 18: ind=19; break;
      case 19: ind=20; break;
      case 20: ind=21; break;
   }
   return(ind);
}
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
//Lascia circoscritti nei channel la variazione delle i
//Dato che la variabile posizione subisce varie somme o sottrazioni essa 
//potrebbe superare il range delle posizioni degli IFR o incrementando troppo
//a causa della somma "posizione=posizione+2" che si effettua nelle
//funzioni per scansionare l'IFR successivo, stessa cosa ma in modo 
//complementare per gli altri casi essi invece generati dalla sottrazione
//"posizione=pos_temp-4" effettuata per dare il punto di partenza della 
//scansione parziale degli IFR.
//Per esempio: 
//posizione=1; posizione=posizione-4; -> posizione==-3 -> 
//posizione=Regular_Pos(posizione); -> posizione==17

int8 Regular_Pos(signed int8 posx){ 
   if(posx<=0){ 
      posx=nIR+posx;
   }
   if(posx>nIR){ 
      posx=posx-nIR;
   }
   return(posx);
}

///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
//CONVERT i to pos
//INUTILIZZATA!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
//Dato il valore per il channel dell'Adc di un IFR si ricava la posizione 
//nominale da noi assegnata, ciò per sopperire allo sfasamento dei channel nei
//punti evidenziati(attraverso il segno //&)
int8 Convert_Ch_Pos(int8 ind){    //pos=Convert_I_Pos(i);
   int8 posx;
   switch(ind){
      case 0:  posx=1;  break;
      case 1:  posx=2;  break;
      case 2:  posx=3;  break;
      case 3:  posx=4;  break;    //QUESTA FUNZIONE NON E' UTILIZZATA
      case 4:  posx=5;  break;    //QUESTA FUNZIONE NON E' UTILIZZATA!!!!!!!!
      case 5:  posx=6;  break;    //(PERCHE' INUTILE AL PROGRAMMA)
      case 6:  posx=7;  break;
      case 7:  posx=8;  break;
      case 8:  posx=9;  break;
      case 9:  posx=10; break;
      case 10: posx=11; break;
      case 11: posx=12; break;
      case 12: posx=13; break;
      case 13: posx=14; break;    
      case 14: posx=15; break;    //&
      case 17: posx=16; break;    //&
      case 18: posx=17; break;
      case 19: posx=18; break;
      case 20: posx=19; break;
      case 21: posx=20; break;
   }
   return(posx);
}
///////////////////////////////////////////////////////////////////////////////

int8 read_ifr(int8 posizione){
                                    //Settiamo l'Adc al channel richiesto.
   set_adc_channel(Convert_Pos_Ch(posizione));             
   delay_us(30);                    //Ritardo che serve per il set dell'Adc.
   //START MEDIA ADC//              /////////////////////////////////////////
   int16 value=0;                   //
   int8 max=0, val;                 //Una volta settato l'Adc da esaminare
   int8 min=soglia;                 //lo controlliamo 10 volte
                                    //(somma salvata in value) per poi  
   for(int8 j=0; j<8; j++){         //sottrargli il valore max e min 
      val=read_adc();               //registrato ed infine dividendolo per 8
      value+=val;                   //
   }                                //
   value=value>>3;
   Coef_Pos(posizione);
   if(value<230){value=value/Coef_Pos(posizione);}
   return(value);                //Return media adc
   //END MEDIA ADC//
}
///////////////////////////////////////////////////////////////////////////////

int8 scan_all_ifr(int8* dat){
   int8 data_min=soglia, val;
   int8 pos_min;
   for(int8 i=1; i<=nIR; i++){
      val=read_ifr(i);
      if(val<data_min){
         data_min=val;
         pos_min=i;
      }
   } *dat=data_min; return(pos_min);
}
///////////////////////////////////////////////////////////////////////////////   
int8 scan_all_ifr12(int8* dat){
   int8 data_min=soglia, val;
   int8 pos_min;
   for(int8 i=1; i<=nIR; i++){
      val=read_ifr(i);
      if(*dat<=95)
         if((i==2)||(i==4)||(i==6)||(i==18)||(i==16)||(i==14)) val=soglia;
      if(val<data_min){
         data_min=val;
         pos_min=i;
      }
   } *dat=data_min; return(pos_min);
}
///////////////////////////////////////////////////////////////////////////////   
   
void main() {
   setup_adc_ports(sAN0|sAN1|sAN2|sAN3|sAN4|sAN5|sAN6|sAN7|sAN8|sAN9|sAN10|sAN11|sAN12|sAN13|sAN14|sAN17|sAN18|sAN19|sAN20);
   setup_adc(ADC_CLOCK_INTERNAL|ADC_TAD_MUL_0);
   setup_timer_3(T3_DISABLED | T3_DIV_BY_1);
   setup_timer_4(T4_DISABLED,0,1);
   setup_timer_5(T5_DISABLED | T5_DIV_BY_1);
   setup_timer_6(T6_DISABLED,0,1);
   
   setup_comparator(NC_NC_NC_NC);// This device COMP currently not supported by the PICWizard
   delay_ms(500);
   enable_interrupts(INT_SSP);
   enable_interrupts(GLOBAL);
  
   delay_ms(10);
   dbeep();
   delay_ms(10); 
   data_temp=soglia;
   while(TRUE){
      
//     delay_ms(1);
    pos_temp=scan_all_ifr12(&data);
    if(data<soglia) pos=pos_temp; 
    else pos=0;
    if(read_ifr(19)<SOGLIAN) nearFLAG=1;
    else nearFLAG=0;
  }
}
