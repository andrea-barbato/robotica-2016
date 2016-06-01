/* *****************************************************************************
** na_80iodevicev3.c                                                          **
**                                                                            **
** Libreria di funzioni per DemoBoard na_anxaPic80 v3.0 PCB revA              **
**                                                    (C)na Monterotondo-Rm   **
***************************************************************************** */
/* ================================= Define ================================= */
#define  LED    PIN_D3  //Led di sistema - Compatibilità versioni precedenti
#define  DL8    PIN_D3  //Led8 di sistema
#define  DL7    PIN_F5  //Led7 di sistema
#define  DL6    PIN_F7  //Led6 di sistema
#define  DL5    PIN_F2  //Led5 di sistema
#define  DL4    PIN_F1  //Led4 di sistema
#define  DL3    PIN_B5  //Led3 di sistema
#define  DL2    PIN_B4  //Led2 di sistema
#define  DL1    PIN_A4  //Led1 di sistema
#define  BUZZER PIN_D2  //Buzzer di sistema

/* ================================ funzioni ================================ */
/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: Beep                                               
++ Description: Beep Buzzer di sistema                          
++ Author: na -> Nicola Amoroso                                 
++ Parameters: Void                                             
++ Returned: Void                                               
+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
void Beep(void) {
  output_high(BUZZER);
  delay_ms(50);
  output_low(BUZZER);
}
/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: led_buzz                                                                 
++ Description: Prova led e beep di sistema                                       
++ Author: na -> Nicola Amoroso                                                   
++ Parameters: Void                                                                         
++ Returned: Void                                                                       
+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
void led_buzz(void){
int j;
   for(j=0; j<=4; j++) {
      delay_ms(500);
        output_high(LED);
        Beep();
        delay_ms(500);
        output_low(LED);
  }
}
/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: Presentation                                                            
++ Description: Prova led, Buzzer e text-lcd di sistema                     
++ Author: na -> Nicola Amoroso                                                   
++ Parameters: Void                                                                  
++ Returned: Void                                                              
+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
void presentation(void){
  lcd_putc("\f");   //Pulisco il display
  lcd_gotoxy(6,1);
  lcd_putc("liviusSPT");
  lcd_gotoxy(2,2);
  lcd_putc("test IFR-US device");
  led_buzz();       //Avviso start
  delay_ms(1000);
  lcd_gotoxy(9,3);
  lcd_putc("na Mar '13");
  lcd_gotoxy(7,4);
  lcd_putc("--> Enjoy! <--");
  led_buzz();       //Avviso start
  delay_ms(1000);
  lcd_putc("\f");   //Pulisco il display
}
// --- End Presentazione progetto in avvio
