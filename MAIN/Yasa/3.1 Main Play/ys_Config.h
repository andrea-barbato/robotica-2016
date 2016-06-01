/* ****************************************************************************
** ys_Config.h                                                               **
**                                                                           **
** Impostazioni hw e sw per robot Yasa                                       **
**                                                    (C)na Monterotondo-Rm  **
**************************************************************************** */

//=============================================================================
//                                  COSTANTI
//=============================================================================

//AnxaPic80 v3.11 motherBoard - Led system
#define  LED    PIN_D3  //Led di sistema - Compatibilità versioni precedenti
#define  DL8    PIN_D3  //Led8 di sistema
#define  DL7    PIN_F7  //Led7 di sistema
#define  DL6    PIN_F5  //Led6 di sistema
#define  DL5    PIN_F2  //Led5 di sistema
#define  DL4    PIN_F1  //Led4 di sistema
#define  DL3    PIN_B5  //Led3 di sistema
#define  DL2    PIN_B4  //Led2 di sistema
#define  DL1    PIN_A4  //Led1 di sistema
#define  BUZZER PIN_D2   //Buzzer di sistema

//=============================================================================
//                                  COSTANTI
//=============================================================================
#define SOGLIA  230  //Soglia dati scambiati via I2C per infrarossi
#define middle  90
//Indirizzo I2C Slave Infrarossi
#define slave   0x10  //Indirizzo device I2C Slave


//Enum di decodifica dei segnali inviati dallo white line slave
enum WhiteLineE {
   N2=1,
   O2=4,
   S2=2,
   E2=3
};
// Indirizzi validi per Yasa gestione US
#define  US_S     0xE4  // Addr ULTRASUONO POSTERIORE
#define  US_N     0xE0  // Addr ULTRASUONO ANTERIORE
#define  US_E     0xE6  // Addr ULTRASUONO LATERALE DX
#define  US_W     0xE2  // Addr ULSTRASUONO LATERALE  SX

// Indirizzi validi per Nikolete gestione Bussola elettronica ((Compass)
#define addr_cmps      0xC0
#define addr_calibrate 0x0F
#define addr_read_C    0x01

//In ogni campo di questo array viene memorizzato il valore di timerTick (n.ro
//impulsi di overflow del TIMER1) al momento dello start del cronometro
//opportuno.
unsigned int16 time[30];   //Array per base tempi 8 cronometri

unsigned int16  timerTick;    //Contatore impulsi overfow TIMER1

enum CHRONOS  {
   CHRONO_WL1,
   CHRONO_WL2,
   CHRONO_WLL1,
   CHRONO_WLL2,
   CHRONO_ZONE1,
   CHRONO_ZONE2,
   CHRONO_CM,
   CHRONO_MOV,
   CHRONO_NF,
};
/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: StartChrono                                                                
++ Description: freeze time 
++ Parameters: CHRONOS idx                                                                         
++ Returned: Void                                                                       
+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
void StartChrono(CHRONOS idx) {
   time[idx] = timerTick;
}

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: ElapsedTime                                                                
++ Description: calcola il tempo trascorso rispetto allo startChrono
++ Parameters: CHRONOS idx                                                                         
++ Returned: tick                                                                       
+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
unsigned int16 ElapsedTime(CHRONOS idx) {
   
   if ( timerTick >= time[idx] )
      return timerTick - time[idx];
   else
      return (65535 - time[idx]) + timerTick;
}
//=============================================================================
//                                  END
//=============================================================================
