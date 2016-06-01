/* ****************************************************************************
** roboTest_v01                                                              **
**                                                                           **
** Libreria di test                                                          **
**                                                    (C)na Monterotondo-Rm  **
**************************************************************************** */

#define button     input(pin_b0)

int16 ULT1, ULT2, ULT3, ULT4; //Variabili gestione US

int8 vnSaved;

/*  //Invia soglia rilevamento infrarossi
void mSend_i2c()  {
  i2c_start();
  i2c_write(slave);
  i2c_write(SOGLIA); 
  i2c_stop();
}
*/

void robo_test(void) 
{
  unsigned int8 g_grezzo;
  unsigned int16 gradi_reali;

  if(button) {      //No Test se non è premuto tasto B0
      // NO test
      return;
  }

// Se invece il pulsante B0 è premuto
 

// ============================================== Compass - Bussola
// ========================================= Set Riferimento Porta avversaria  
  lcd_putc("\f");
  lcd_gotoxy(3,1);
  lcd_putc("Robot_v0.1 Test");
  lcd_gotoxy(1,2);
  lcd_putc("Set Rif Porta avver");
  lcd_gotoxy(1,3);
  lcd_putc("Nord Porta avvers");
  lcd_gotoxy(6,4);
  lcd_putc("Premi -> B0");
  while(!button);
  delay_ms(200);
  lcd_gotoxy(1,1);
  lcd_putc("gradi reali: ");
  lcd_gotoxy(1,4);
  lcd_putc("Premi -> B0 to save");
  delay_ms(500);
  while(button) {
      g_grezzo=read_cmps();
      gradi_reali=g_grezzo*1.41;
      lcd_gotoxy(14,1);
      printf(lcd_putc,"%lu ",gradi_reali);
      delay_ms(200);
   }
  write_eeprom(0x00,g_grezzo);
  lcd_putc("\f");
  vnSaved=read_eeprom(0x00);
  
  lcd_gotoxy(1,1);
  printf(lcd_putc "V_N :%u  ", vnSaved);
  lcd_gotoxy(1,2);
  lcd_putc("Saved into eeprom");
  
  delay_ms(2000);
  lcd_putc("\f");
   
  while(!button); 
  {delay_ms(200);
  beep();}
  while(button) {
      beep();
      init_ranging(0x00);  //init_ranging per tutti i device sul bus
      delay_ms(75);
      ULT1=readUS(US_N);
      ULT2=readUS(US_E);
      ULT3=readUS(US_S);
      ULT4=readUS(US_W);
      delay_ms(500);
      
      lcd_gotoxy(10,1);
      lcd_putc("              ");
      lcd_gotoxy(1,1);
      printf(lcd_putc,"Front %lu ",ULT1);
      lcd_gotoxy(1,2);
      printf(lcd_putc,"Right %lu ",ULT2);
      lcd_gotoxy(1,3);
      printf(lcd_putc,"Back %lu ",ULT3);
      lcd_gotoxy(1,4);
      printf(lcd_putc,"Left %lu ",ULT4);
      
  }
  while(!button); 
  delay_ms(200);
  beep();
  lcd_putc("\f");
  lcd_gotoxy(2,1);
  lcd_putc("Check IR");
  lcd_gotoxy(1,2);
  lcd_putc("Premi RB0->Soglia");
  while(button) {
  
      showIFR();
      
      lcd_gotoxy(12,4);
      lcd_putc("        ");
      lcd_gotoxy(12,3);
      lcd_putc("      ");
      lcd_gotoxy(7,4);
      printf(lcd_putc,"%u  ", robo.perif.infrared.dist);
      lcd_gotoxy(17,4);
      printf(lcd_putc,"%u ", robo.perif.infrared.pos);  
      delay_ms(200);
  }
  
  // ============================================== Motor Test
  lcd_putc("\f");
  lcd_gotoxy(3,1);
  lcd_putc("Robot_v0.1 Test");
  lcd_gotoxy(3,2);
  lcd_putc("Check Motori"); 
  lcd_gotoxy(6,4);
  lcd_putc("Premi -> B0");
//----------------------------------- Robot Avanti  
  while(!button);
  delay_ms(200);
  while(button);  
  delay_ms(100);
  lcd_gotoxy(6,3);
  lcd_putc("Avanti");      
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_Avanti(ACTION_SPEED2,0);
  //Movimento_G(30,ACTION_SPEED2,0);
  lcd_gotoxy(4,3);
  lcd_putc("Stop Avanti");
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_stop();
  lcd_gotoxy(4,3);
  lcd_putc("           ");
//----------------------------------- Robot Indietro  
  while(!button);
  delay_ms(200);
  while(button);  
  delay_ms(100);
//  beep();
  lcd_gotoxy(6,3);
  lcd_putc("Indietro");      
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_Indietro(ACTION_SPEED2,0);
  lcd_gotoxy(4,3);
  lcd_putc("Stop Indietro");
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_stop();
  lcd_gotoxy(4,3);
  lcd_putc("              ");
//----------------------------------- Robot Sx Avanti 
  while(!button);
  delay_ms(200);
  while(button);  
  delay_ms(100);
//  beep();
  lcd_gotoxy(6,3);
  lcd_putc("Sinistra Avanti");      
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_AvantiSX(ACTION_SPEED2,0);
  lcd_gotoxy(4,3);
  lcd_putc("Stop Sinistra    ");
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_stop(); 
  lcd_gotoxy(4,3);
  lcd_putc("              ");
  
  //----------------------------------- Robot Sx Indietro 
  while(!button);
  delay_ms(200);
  while(button);  
  delay_ms(100);
//  beep();
  lcd_gotoxy(4,3);
  lcd_putc("Sinistra Indietro");      
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_IndietroSX(ACTION_SPEED2,0);
  lcd_gotoxy(4,3);
  lcd_putc("Stop Sinistra ind");
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_stop(); 
  lcd_gotoxy(4,3);
  lcd_putc("                 ");
  
//----------------------------------- Robot rotazione antiorario
  while(!button);
  delay_ms(200);
  while(button);  
  delay_ms(100);
  lcd_gotoxy(6,3);
  lcd_putc("Rot. Antiorario");      
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_RotAntiOrario(ACTION_SPEED2,0);
  lcd_gotoxy(4,3);
  lcd_putc("Stop rot. antior ");
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_stop(); 
  lcd_gotoxy(4,3);
  lcd_putc("                 ");
  
//----------------------------------- Robot rotazione oraria
  while(!button);
  delay_ms(200);
  while(button);  
  delay_ms(100);
  lcd_gotoxy(6,3);
  lcd_putc("Rot. Oraria");      
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_RotOrario(ACTION_SPEED2,0);
  lcd_gotoxy(4,3);
  lcd_putc("Stop Rot. oraria ");
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_stop(); 
  lcd_gotoxy(4,3);
  lcd_putc("                 "); 
  
  //----------------------------------- Robot dx  Avanti
  while(!button);
  delay_ms(200);
  while(button);  
  delay_ms(100);
  lcd_gotoxy(6,3);
  lcd_putc("destra Avanti");      
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_AvantiDX(ACTION_SPEED2,0);
  lcd_gotoxy(4,3);
  lcd_putc("Stop Avanti");
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_stop(); 
  lcd_gotoxy(4,3);
  lcd_putc("               ");
 
//----------------------------------- Robot Dx indietro  
  while(!button);
  delay_ms(200);
  while(button);  
  delay_ms(100);
//  beep();
  lcd_gotoxy(6,3);
  lcd_putc("Destra Indietro");      
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_IndietroDX(ACTION_SPEED2,0);
  lcd_gotoxy(4,3);
  lcd_putc("Stop Destra      ");
  while(!button);
  delay_ms(200);
  while(button);
  beep();
  robot_stop();
  
// ============================================== Setup End - Restart
  beep();
  lcd_putc("\f");
  lcd_gotoxy(3,1);
  lcd_putc("End Check");
  delay_ms(3000);
  reset_cpu();
}
