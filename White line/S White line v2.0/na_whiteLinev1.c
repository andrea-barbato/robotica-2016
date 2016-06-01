/* ************************************************************************* **
** na_whiteLine project - Robotic projects                                   **
** na_whiteLinev1.c - main() File                                            **
** micro: pic16F688 - 8 MHz internal oscillator                              **
** CCSsw: ccsPCWHD pic-C compiler v5.007                                     **
** ------------------------------------------------------------------------- **
** hw sensori: fairchild QRD1114 - white line follower                       **
** ------------------------------------------------------------------------- **
** La condizione di uscita di tre sensori: senA (A0), senB (A1), sensC (A2)  **
** viene monitorata mediante i tre pin di ingresso del micro; qualsiasi      **
** variazione dello stato do uscita dei sensori viene rilevata dal micro     **
** (condizione di interrupt attivo su variazione dello stato logico di input **
** sui pin della portA) e viene generato un segnale ad onda quandra H->L->H  **
** della durata di 1ms (C0) e i livelli dei due pin C1 e C2 vengono imposta_ **
** ti con opportuni codici in funzione del pin attivo: 00 nessuna sensore    **
** attivo, 10 sensA attivo, 01 sensB attivo, 11 sens C attivo.               **
** Il segnale ad onda quadra (durata 1 ms) su pin C0 sarà un segnale di      **
** interrupt extern per il pic18F87K22 il quale a seguito di questa condi_   **
** zione andrà a leggere lo stato dei pin C1 e C2 per individuare il sensore **
** attivo.                                                                   **
** ------------------------------------------------------------------------- **
**                                                          (C)na june '13   **
** ************************************************************************* */
#include <na_whiteLinev1.h>

/* ________________________________________________________ global variables */
int1 fIntr=FALSE; //Flag attivo con interrupt on portA
int8 pinAstate; //Stato portA
/* ______________________________________________________________ interrupts */
#INT_RA
void  RA_isr(void) {
//  disable_interrupts(int_RA);
//  clear_interrupt(int_RA);  //Clear interrupt flag
  fIntr=TRUE; //flag state active
  pinAstate=(input_a() & 0x17); //leggo lo stato dei 4 pin di input;
//  enable_interrupts(int_RA);
}
/* _______________________________________________________________ functions */
/* ************************************************************************* **
** Genera codice opportuno nel caso sia attivo un solo sensore -> C1C2:00    **
** author: na                                                                **
** parameter: void                                                           **
** return: void                                                              **
** ************************************************************************* */
void sensNULL(void)  {
  output_low(outC1);
  output_low(outC2);
  delay_ms(1);
}
/* ************************************************************************* **
** Genera codice opportuno per sensA (NORD) attivo -> C1C2:00                **
** author: na                                                                **
** parameter: void                                                           **
** return: void                                                              **
** ************************************************************************* */
void sensAON(void)  {
  output_low(outC1);
  output_low(outC2);
  delay_ms(1);
}
/* ************************************************************************* **
** Genera codice opportuno per sensB (EST) attivo -> C1C2:01                 **
** author: na                                                                **
** parameter: void                                                           **
** return: void                                                              **
** ************************************************************************* */
void sensBON(void)  {
  output_high(outC1);
  output_low(outC2);
  delay_ms(1);
}
/* ************************************************************************* **
** Genera codice opportuno per sensC (SUD) attivo -> C1C2:10                 **
** author: na                                                                **
** parameter: void                                                           **
** return: void                                                              **
** ************************************************************************* */
void sensCON(void)  {
  output_low(outC1);
  output_high(outC2);
  delay_ms(1);
}
/* ************************************************************************* **
** Genera codice opportuno per sensD (OVEST) attivo -> C1C2:11               **
** author: na                                                                **
** parameter: void                                                           **
** return: void                                                              **
** ************************************************************************* */
void sensDON(void)  {
  output_high(outC1);
  output_high(outC2);
  delay_ms(1);
}
/* ************************************************************************* **
** Genera segnale di interrupt (C5) della durata di 1 ms                     **
** author: na                                                                **
** parameter: void                                                           **
** return: void                                                              **
** ************************************************************************* */
void intrAdvise(void) {
  output_low(outIntr);
  delay_ms(1);
  output_high(outIntr);
  delay_ms(50);
}
/* ___________________________________________________________ main function */
/* ************************************************************************* **
** main function project                                                     **
** author: na                                                                **
** parameter: void                                                           **
** return: void                                                              **
** ************************************************************************* */
void main() {
//  port_A_pullups(0x07); //pullUps attivo on A0, A1 e A2
  setup_comparator(NC_NC_NC_NC);   // Disconnect Comparators 
  clear_interrupt(int_RA);  //Clear interrupt flag
//  output_low(outIntr);
//  delay_ms(5);
//  ext_int_edge(L_TO_H); //Active interrupt sul fronte di salita
  enable_interrupts(INT_RA);  //Interrupt attivo on portA pin change state
  enable_interrupts(GLOBAL);
  delay_ms(1);
  pinAstate=(input_a() & 0x17); //leggo lo stato dei 4 pin di input;
  delay_ms(1);
  while(TRUE) {
    if(fIntr) {   //Interrupt on portA pin change state
      fIntr=FALSE;  //reset flag state
      switch(pinAstate) {
      //Singolo sensore attivo - Ricordiamo che gli ingressi sono in
      //pull-up attivo; gli ingressi sono tutti alti eccetto quello attivato
        case 0x16: sensAON(); //sensA ON code
                   intrAdvise();  //segnale di interrupt on C5
                   delay_ms(50);
                   break;
        case 0x15: sensBON(); //sensB ON code
                   intrAdvise();  //segnale di interrupt on C5
                   delay_ms(50);
                   break;
        case 0x13: sensCON(); //sensC ON code
                   intrAdvise();  //segnale di interrupt on C5
                   delay_ms(50);
                   break;
        case 0x07: sensDON(); //sensD ON code
                   intrAdvise();  //segnale di interrupt on C5
                   delay_ms(50);
                   break;
      
      //Più sensori attivi contemporaneamente
        case 0x14: sensAON(); //sensA e sensB attivi
                   intrAdvise();  //segnale di interrupt on C5
                   delay_ms(50);
                   sensBON(); 
                   intrAdvise();  //segnale di interrupt on C5
                   delay_ms(50);
                   break;
        case 0x06: sensAON(); //sensA e sensD attivi
                   intrAdvise();  //segnale di interrupt on C5
                   delay_ms(50);
                   sensDON(); 
                   intrAdvise();  //segnale di interrupt on C5
                   delay_ms(50);
                   break;
        case 0x11: sensCON(); //sensC e sensB attivi
                   intrAdvise();  //segnale di interrupt on C5
                   delay_ms(50);
                   sensBON(); 
                   intrAdvise();  //segnale di interrupt on C5
                   delay_ms(50);
                   break;
        case 0x03: sensCON(); //sensC e sensD attivi
                   intrAdvise();  //segnale di interrupt on C5
                   delay_ms(50);
                   sensDON(); 
                   intrAdvise();  //segnale di interrupt on C5
                   delay_ms(50);
                   break;
        default:   delay_ms(50);
      } //end switch
//      enable_interrupts(GLOBAL);  enable_interrupts(GLOBAL);
    } //end if
    delay_ms(50);
  } //end while
} //end main
