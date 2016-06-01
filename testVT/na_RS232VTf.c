/* ========================================================================== */
/*                                                                            */
/*   na_RS232VTf.c                                                            */
/*   (c)2012 Nicola Amoroso                                                   */
/*                                                                            */
/*   Description: ricezione RS232 con una coda circolare riempita             */
/*                dall'interrupt RDA; dataRx() legge un numero con la virgola.*/
/*                La coda e' stata riscritta nel 2026: quella del 2012        */
/*                riprendeva l'esempio ex_Sisr.c del compilatore CCS.         */
/*                                                                            */
/* ========================================================================== */
#INCLUDE <stdlib.h>   //Per la funzione atof()
// __________________________________________________________ Variabili Globali
// Sezione Rx: i caratteri ricevuti, in ordine di arrivo
#define RX_DIM 32            //Caratteri che la coda puo' tenere
char rx_coda[RX_DIM];        //La coda
int8 rx_testa = 0;           //Dove l'interrupt scrive il prossimo carattere
int8 rx_quanti = 0;          //Caratteri arrivati e non ancora letti
// -----------------------------------------------------------------------------
//In questo array vengono immagazzinati i caratteri ricevuti
char p[RX_DIM];
// ____________________________________________________________________ Funzioni
//Interrupt di ricezione: accoda il carattere; a coda piena il carattere va perso
#int_rda
void rx_interrupt(void) {
   char c;
   c = getc();
   if(rx_quanti < RX_DIM) {
      rx_coda[rx_testa] = c;
      rx_testa++;
      if(rx_testa == RX_DIM)
         rx_testa = 0;
      rx_quanti++;
   }
}
//Toglie dalla coda il carattere piu' vecchio (se e' vuota aspetta che ne arrivi uno)
char rx_leggi(void) {
   char c;
   int8 primo;
   while(rx_quanti == 0);
   disable_interrupts(INT_RDA);  //La coda non cambia mentre la si legge
   if(rx_testa >= rx_quanti)
      primo = rx_testa - rx_quanti;
   else
      primo = rx_testa + RX_DIM - rx_quanti;
   c = rx_coda[primo];
   rx_quanti--;
   enable_interrupts(INT_RDA);
   return(c);
}
//Immagazzina i dati ricevuti in opportuno array
//Converte la stringa in valore numerico float
Float dataRx(void)  {
 int1 val=FALSE; //Leggi il buffer seriale sino a cambio condizione
 static int8 i=0;
 float num=0.0;      //Valore numerico letto
 do {            //Itera sino a quando
  if(rx_quanti > 0) {   //E' stato ricevuto un dato sulla seriale
//Leggi il dato ricevuto e immagazzinalo nell'array
    p[i]=rx_leggi(); //Immagazzina nell'array il valore immesso
    putc(p[i]);   //Visualizza su VT il valore immesso
    if((p[i]==0x08) && (i>0)) {   //Premuto backSlash <--
      i=i-2;  //Decremento indice di 2 perche' viene successivamente incrementato
    }
    i++;      //Incrementa l'indice dell'array
    if(p[i-1]==0x0D)  {   //E' stato ricevuto un carriage return CR
      p[i-1]='\0';        //Carattere fine stringa
      i=0;                //Riinizializza indice
      num=atof(p);        //Converto la stringa in numero float
      val=TRUE;        //Ho letto il valore immesso - Condizione fine iterazione
    }
  }
 }while(!val);  //Ripeti ierazione sino a quando VAL=FALSE
 return(num);             //Ritorna il valore numerico
}
