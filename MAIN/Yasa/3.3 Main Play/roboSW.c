#include <roboSW.h>

#include <ys_config.h>           //HW&SW Config & CHRONO 

#include "smartMemory.c"         //VARIABILI UTILI

#include "underground.c"         //CODICE A BASSO LIVELLO

#include "motorDrvYasa.c"        //Library driver movimenti robot 4 motori

#include "Movement.c"            //LIBRERIA MOVIMENTI

#include "roboTest_v01.c"        //TEST ROBOT & SET BUSSOLA 

#include "virtualSpace.c"        //VIRTUAL SPACE

//=============================================================================
//                           MAIN TIMER
//=============================================================================
// Int overFlow Timer1 (26.6 ms)
/*AGGIORNAMENTO DATI ROBOT, 
   OGNI 26.6 ms SONO AGGIORNATE:
      BUSSOLA - showCompass()
      INFRAROSSI - showIFR()
   OGNI +-100 ms SONO AGGIORNATI:
      ULTRASUONI - showUS()
      ZONE & WALL - loadField() <- strettamente legate all'aggiornamento US!
      
   showTimerWL()  SERVONO PER AZZERARE DOPO TOT TEMPO, LE VARIABILI
   timingField()  WHITE LINE, WALL & ZONE
*/
#INT_TIMER1
void  TIMER1_isr(void) {
   timerTick++;
   
   // On/Off TELEMETRIA///
   //showTelemetri();    ///
   ///////////////////////
   
   showCompass();                                       //AGGIORNAMENTO BUSSOLA 
   showIFR();                                        //AGGIORNAMENTO INFRAROSSI
   showTimerWL();                               //VERIFICA TEMPORALE WHITE LINE
   timingField();                              //VERIFICA TEMPORALE WALL & ZONE
   
//LETTURA ULTRASUONI, DELTA TRA RICEZIONE E TRASMISSIONE = 26.2ms*NUMERO CASI 
   static unsigned int8 perifUpdateScheduler=0; 
   switch(perifUpdateScheduler) {
      //Aggiornamento dati: init_us, compass, ifr, wltimer, ultrasound
      case 0:                                     //START RILEVAMENTO ULTRASUONI
         init_ranging(0x00); 
         perifUpdateScheduler=1;
         break;
         
      case 1:           //Lettura dati Infrarossi
         perifUpdateScheduler=2;
         break;
         
      case 2:           //Gestione variabili temporali
         perifUpdateScheduler=4;
         break;
      
      case 4:           //Legge dati ultrasuoni
         showUS();                                   //AGGIORNAMENTO ULTRASUONI
         loadField();                               //AGGIORNAMENTO WALL & ZONE
         perifUpdateScheduler=0;
         robotReady=1;  //Utilizzare per aggiornamento flag
         break;         
   }   
   
   // --- Beep ---
   if(beepTick)  {
      beepTick--;
      if(beepTick==0) BeepOff();  //Buzzer Off
   }
   
   // --- Led ---
   if(ledTick)  {
      ledTick--;
      if(ledTick==0)  LedOff();    //Led Off
   }
}
//=============================================================================
//                           end MAIN TIMER
//=============================================================================


//=============================================================================
//                           RS232 TELEMETRIA
//=============================================================================
/*
#INT_RDA
void  RDA_isr(void) {

}
*/
//=============================================================================
//                           end RS232
//=============================================================================


//=============================================================================
//                           WHITE LINE
//=============================================================================
/*+++++++++GESTIONE ARRIVO DATI TRAMITE INTERRUPT DELLA WHITE LINE+++++++++++*/
#INT_EXT3
void  EXT3_isr(void) {
   flagWL=TRUE;
   tempWL=0;
   tempWL=tempWL|input(PIN_E1);
   tempWL=tempWL<<1;
   tempWL=tempWL|input(PIN_E0);
   tempWL++;   //Così da avere un risultato tra 1 e 4
}
void WL_INTERRUPT(void){

   Beep2(500);                                  //Bip di avviso WL

   flagWL=FALSE;
   //load WALL
   if(!robo.field.wl.first){                    //Se first vuoto
      if(!robo.field.wl.second){                //e second vuoto:
         robo.field.wl.first=tempWL;             
         startChrono(CHRONO_WL1);
      }else{                              //Se first è vuoto e second è pieno                                     
         robo.field.wl.first=robo.field.wl.second;
         robo.field.wl.second=tempWL;
         time[CHRONO_WL1]=time[CHRONO_WL2];
         startChrono(CHRONO_WL2);
      }
   }else{                                       //Se first è pieno 
      if(robo.field.wl.first==tempWL){
         startChrono(CHRONO_WL1);
      }else{
         if(!robo.field.wl.second){                //second è vuoto e ha 
            robo.field.wl.second=tempWL;           //un val diverso da first    
            startChrono(CHRONO_WL2);               
         }else{                                    //se entrambi sono pieni
            if(robo.field.wl.second==tempWL){
               startChrono(CHRONO_WL2);
            }
         }
      }
   }
   
   //Porta la white line in dei valori da 1 a 8(vedi funzione);
   robo.field.wl.one=toOne(&robo.field.wl.first,&robo.field.wl.second,1);
   //Oscura gli IR in funzione della white line
   robo.perif.infrared.outBall=DarkPOS(robo.field.wl.one, &robo.perif.infrared.pos);
   
   field.ir[0]=robo.perif.infrared.pos;
   field.wl[0]=robo.field.wl.first;
   field.wl[1]=robo.field.wl.second;
}
//=============================================================================
//                           end WHITE LINE
//=============================================================================


//=============================================================================
//                           INIT   Robot
//=============================================================================
void roboInit()  {
   // Init HW
   port_B_pullups(0xFF);   //Pull Up interno attivo su PortB
   setup_timer_1(T1_INTERNAL|T1_DIV_BY_1);    //26,2 ms overflow
   //setup_timer_1(T1_INTERNAL|T1_DIV_BY_8);
   setup_timer_2(T2_DIV_BY_1,249,1);    //100 us overflow, 100 us interrupt
  
   setup_ccp7(CCP_PWM);
   setup_ccp8(CCP_PWM);
   setup_ccp9(CCP_PWM);
   setup_ccp10(CCP_PWM);
//   set_pwm7_duty((int16)498);
//   set_pwm8_duty((int16)498);
//   set_pwm9_duty((int16)498);
//   set_pwm10_duty((int16)498);
   set_pwm7_duty((int16) 0);
   set_pwm8_duty((int16) 0);
   set_pwm9_duty((int16) 0);
   set_pwm10_duty((int16)0);

   clear_interrupt(INT_TIMER1);
   clear_interrupt(INT_EXT3);
  
//   enable_interrupts(INT_RDA); //Per ora RS232 non serve
   enable_interrupts(INT_EXT3);
   enable_interrupts(GLOBAL);
  
   // Clear display
   lcd_putc("\f");
   
   // Init SW
   timerTick=0;
   robotReady=FALSE;
   beepTick=0;
   ledTick=0;
   
   robo.par.gradiPorta  = read_eeprom(0x00)*1.41;
//   robo.route = DIREC_UNKNOWN;
   
   delay_ms(10);
   init_us();           //Inizializza ultrasuoni
   delay_ms(1000);
   i2c_init();          //Inizializza I2C
   delay_ms(1);
   lcd_init();          //Inizializza display LCD
   delay_ms(10);
      
   lcd_putc("\f");      //Clear display
  
}
//=============================================================================
//                           end INIT Robot
//=============================================================================


//=============================================================================
//                           TEST   Robot
//=============================================================================
void roboTest() {
   lcd_gotoxy(3,1);
   lcd_putc("Robot_v0.1 Test");
   lcd_gotoxy(6,4);
   lcd_putc("Premi -> B0");
   
   robo_test();
   delay_ms(1);
}
//=============================================================================
//                           end TEST Robot
//=============================================================================
int1 swit=FALSE;
void displaySWT(void){
   if(!input(pin_b0))
      swit=!swit;
   if(swit)
      showLCD();
   else
      printf(lcd_putc,"\f");
}
//=============================================================================
//                           MAIN 
//=============================================================================
void main() {

   // Inizializza HW & SW/
   roboInit();         ///
   ///////////////////////
                                    
   // Test opzionale su pulsante B0/
   if(!input(pin_b0)) roboTest();///
   // //////////////////////////////
                                                
   //Abilito interrupt TIMER1 - START CRONOMETRO///
   enable_interrupts(INT_TIMER1);               ///
   ////////////////////////////////////////////////
                        
   // Pulisco lo schermo///
   lcd_putc("\f");      ///
   ////////////////////////
   
   robo.perif.infrared.near=0;
   azzeraField(); //Porta a zero tutte le variabili della struttura field
   startChrono(CHRONO_MOV);
   postMOV1=0;
   
   
   while(true){                                                                                            
      // On/Off TELEMETRIA///
      //showTelemetriM();   ///
      ///////////////////////
                           
      chooseState();          //SELEZIONE '''MACCHINA A STATI ROBOT'''
                              //GO TO CENTER
                              //RECOVERY BALL
                              //CATCH BALL
      
      showLCD();
      printVS();
      
      //WHITE LINE INTERRUPT CODE///
      if(flagWL)  WL_INTERRUPT();///
      //////////////////////////////
      
   }
}
//=============================================================================
//                           end MAIN 
//=============================================================================
