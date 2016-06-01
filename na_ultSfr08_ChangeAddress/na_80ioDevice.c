/* *****************************************************************************
** na_iodevice.c                                                              **
**                                                                            **
** Libreria di funzioni per DemoBoard na_anxaPic80 v1.0 e succ. PCB revA      **
**                                                    (C)na Monterotondo-Rm   **
***************************************************************************** */
/* ================================= Define ================================= */
#define  LED    PIN_D3  //Led di sistema - Compatibilità versioni precedenti
#define  DL1    PIN_D3  //Led1 di sistema
#define  DL2    PIN_C5  //Led2 di sistema
#define  DL3    PIN_C2  //Led3 di sistema
#define  DL4    PIN_C1  //Led4 di sistema
#define  DL5    PIN_C0  //Led5 di sistema
#define  DL6    PIN_B4  //Led6 di sistema
#define  DL7    PIN_B5  //Led7 di sistema
#define  DL8    PIN_A4  //Led8 di sistema
#define  BUZZER PIN_D2   //Buzzer di sistema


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
  delay_ms(80);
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
++ Description: Avviso Change Address sfr08                     
++ Author: na -> Nicola Amoroso                                                   
++ Parameters: Void                                                                  
++ Returned: Void                                                              
+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
void presentation(void){
  
  lcd_putc("\f");   //Pulisco il display
  lcd_gotoxy(1,1);
  lcd_putc("na_SFR08 change addr");
  lcd_gotoxy(1,3);
  printf(lcd_putc,"old: %x  new: %x",old_addr, new_addr);
  beep();
  delay_ms(500);
  beep();       //Avviso start
  delay_ms(1000);  
}
// --- End Presentazione progetto in avvio



