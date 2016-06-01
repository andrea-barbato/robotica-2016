/* ************************************************************************* **
** na_whiteLine project - Robotic projects                                   **
** na_whiteLinev2.c - main() File                                            **
** micro: pic16F688 - 8 MHz internal oscillator                              **
** CCSsw: ccsPCWHD pic-C compiler v5.006                                     **
** ------------------------------------------------------------------------- **
** hw sensori: fairchild QRD1114 - white line follower                       **
** ------------------------------------------------------------------------- **
** La condizione di uscita di tre sensori: senA (A0), senB (A1), sensC (A2)  **
** viene monitorata mediante i tre pin di ingresso del micro; qualsiasi      **
** variazione dello stato do uscita dei sensori viene rilevata dal micro     **
** (condizione di interrupt attivo su variazione dello stato logico di input **
** sui pin della portA) e viene generato un segnale ad onda quandra L->H->L  **
** della durata di 1ms (C5) e i livelli dei due pin C1 e C2 vengono imposta_ **
** ti con opportuni codici in funzione del pin attivo: 00 nessuna sensore    **
** attivo, 10 sensA attivo, 01 sensB attivo, 11 sens C attivo.               **
** Il segnale ad omda quadra (durata 1 ms) su pin C5 sarà un segnale di      **
** interrupt extern per il pic18F87K22 il quale a seguito di questa condi_   **
** zione andrà a leggere lo stato dei pin C1 e C2 per individuare il sensore **
** attivo.                                                                   **
** ------------------------------------------------------------------------- **
**                                                          (C)na june '13   **
** ************************************************************************* */
#include <na_18fwhiteLine2.0.h>
#include <na_lcd_4x20D2Free.c>
#include <na_80iodevicev3.c>    //Routine gestione anxapic80v3 board
/* ________________________________________________________ global variables */
int1 fIntr=FALSE; //Flag attivo con extern-interrupt on RB0
int1 fIntr3=FALSE;//Flag attivo con extern-interrupt on RB3
/* ______________________________________________________________ interrupts */
/* ************************************************************************* **
** Interrupt esterno su RB0 => su display avviso;                            **
** author: na                                                                **
** parameter: void                                                           **
** return: void                                                              **
** ************************************************************************* */
#INT_EXT
void  EXT_isr(void) {
  fIntr=TRUE; //abilito flag interrupt

}
/* ************************************************************************* **
** Interrupt esterno su RB3 => su display avviso; legge codice su pin C1C2   **
** author: na                                                                **
** parameter: void                                                           **
** return: void                                                              **
** ************************************************************************* */
#INT_EXT3
void  EXT3_isr(void) {
  fIntr3=TRUE; //abilito flag interrupt
}
/* _______________________________________________________________ functions */

/* ___________________________________________________________ main function */
/* ************************************************************************* **
** main function project                                                     **
** author: na                                                                **
** parameter: void                                                           **
** return: void                                                              **
** ************************************************************************* */
void main() {
//  unsigned int16 value; //<-- Dichiarazione variabili
//  float voltvalue=3.95;     //<-- Dichiarazione variabili
  int8 codeSensor=0;
  port_b_pullups(TRUE);    //Pullup PORTB
  
  setup_adc_ports(NO_ANALOGS);
  setup_adc(ADC_OFF);
  ext_int_edge(2, H_TO_L );   // Set external-Interrupt active from L to H
  clear_interrupt(INT_EXT);   //Clear registro interrupt int_ext
  clear_interrupt(INT_EXT3);  //Clear registro interrupt int_ext3
  enable_interrupts(INT_EXT); //Abilito external-interrupt su RB0
  enable_interrupts(INT_EXT3);//Abilito external-interrupt su RB3
  enable_interrupts(GLOBAL);

  beep(); 
  lcd_init();
  delay_ms(5);
//  presentation();   //Videata iniziale presentazione progetto      
  delay_ms(50);
//  set_adc_channel(0);  //Voglio leggere il canale 0 (AN0) dell'ADC
//  delay_us(20);   //Dopo la scelta del canale attendere
  lcd_putc("\f");   //Pulisco il display
  delay_ms(50);
  lcd_gotoxy(1,1);  //Mostro i risultati
  lcd_putc("Ciao belli!!"); //Manual CCS PICC compiler

  while(TRUE) {
  
    delay_ms(1);

 
    if(fIntr3) { //è arrivato un interrupt
      codeSensor=0;
      static int8 cont=0;
      cont++;
      fIntr3=FALSE;  //reset per nuovo interrupt
      codeSensor=codeSensor|input(PIN_E1);
      codeSensor=codeSensor<<1;
      codeSensor=codeSensor|input(PIN_E0);
      
      beep();
      lcd_putc("\f");      //Pulisco il display
      lcd_gotoxy(1,2);
      lcd_putc("Achtung-Warning");
      lcd_gotoxy(1,3);
      lcd_putc("Interrupt su RB3");
      
      lcd_gotoxy(1,4);
      printf(lcd_putc,"codeSensor: %d     %u", codeSensor,cont);
//      lcd_putc("\f");   //Pulisco il display

    }
 
    if(fIntr) { //è arrivato un interrupt
      codeSensor=0;
      fIntr=FALSE;  //reset per nuovo interrupt
 
      
      beep();
      lcd_putc("\f");      //Pulisco il display
      lcd_gotoxy(1,2);
      lcd_putc("Achtung-Warning");
      lcd_gotoxy(1,3);
      lcd_putc("Interrupt su RB0");
      
//      lcd_putc("\f");   //Pulisco il display
//      enable_interrupts(INT_EXT);//Riabilito di nuovo l'interrupt su RB0
    }
  }

}
