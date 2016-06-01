/* ****************************************************************************
** global.c                                                                  **
**                                                                           **
** Costanti,Macro,Variabili globali                                          **
**                                                    (C)na Monterotondo-Rm  **
**************************************************************************** */




enum roboSTATE  {
   STATE_IDLE,
   STATE_GOTO_CENTER,
   STATE_READY,
   STATE_PLAY
};

/*ENUM FONDAMENTALI PER LA GESTIONE DELLE VARIABILI E DEI MOVIMENTI          */
enum ROUTE  {
   NORD=1,
   NORDOVEST,
   OVEST,
   SUDOVEST,
   SUD,
   SUDEST,
   EST,
   NORDEST,
   SUDNORD,
   ESTOVEST,
};

enum MOV{
   AV=1,
   AS,
   SX,
   IS,
   IN,
   ID,
   DX,
   AD,
   EO
};

/*enum Y_MATflag  {
   WL,
   WALL,
   ZONE
};*/

enum X_MATflag  {
   N,
   O,
   S,
   E
};

//Enum di decodifica dei segnali inviati dallo white line slave
enum WhiteLineE {
   N2=1,
   O2=4,
   S2=2,
   E2=3
};

//Enum di decodifica IR in scala 1 - 12
enum IrE{
   g0=1,
   g30,
   g60,
   g90,
   g120,
   g150,
   g180,
   g210,
   g240,
   g270,
   g300,
   g330
};
//Enum di decodifica IR in scala 1 - 12
enum PosE{
   p0=1,
   p15=18,
   p30=17,
   p45=16,
   p60=15,
   p75=14,
   p90=13,
   p120=12,
   p150=11,
   p180=10,
   p210=9,
   p240=8,
   p270=7,
   p285=6,
   p300=5,
   p315=4,
   p330=3,
   p345=2,
};

//======================= Add by na(C) il 03/02/2014
//struct Nicolete  {
struct Robot  {                       //Struttura principale
   struct Param {                   //Struttura annidata in principale
      unsigned int16 gradiVirtuali; //gradi del robot rispetto alla porta. 
      unsigned int16 gradiReali;    //gradi letti dalla bussola
      unsigned int16 gradiPorta;    //posizione in gradi della porta rispetto
   }par;                            //ai gradi reali.
   struct RoboPerif  {              //Struttura annidata in principale
      int8 usNord, usSud, usEst, usWest, Compass;
      struct PerifInfrared  {       //Struttura doppio annidamento
         int8 dist;                 //distanza letta dall'ir
         int8 pos;                  //IR Reali
         int8 ir;                   //IR 1-12
         int1 far;                  //Palla lontana(Y/N)
         int1 near;                 //Palla vicina(Y/N)
         int1 outBall;              //Palla fuori(Y/N)   
      }infrared;
   }perif;
   struct RoboField {
      struct timevar{
         int8 first;    //Su first e second salva rispettivamente il primo e 
         int8 second;   //il secondo dato arrivato, mentre su one salva la 
         int8 one;      //combinazione dei due(f=NORD, s=OVEST, one=NORDOVEST).
      }wl,wall,zone;    //tranne per Zone che salva f=NORD o SUD e s= Ov o Est
   }field;
}robo;
//======================= End Add by bb(C) il 01/02/2015

void azzeraField(void){
   robo.field.zone.first=0;
   robo.field.zone.second=0;
   robo.field.zone.one=0;
   
   robo.field.wall.first=0;
   robo.field.wall.second=0;
   robo.field.wall.one=0;
   
   robo.field.wl.first=0;
   robo.field.wl.second=0;
   robo.field.wl.one=0;
   
   robo.perif.usNord=0;
   robo.perif.usEst=0;
   robo.perif.usSud=0;
   robo.perif.usWest=0;
}


/*struct FLAG{
   struct {
      int8 white[4];
      int8 wall[4];
   }obstacle;
   struct {
      int8 zon[4];
   }zone;
}matField;*/

//=============================================================================
//                                  COSTANTI
//=============================================================================

//OverFlow timer1
#define TIMER1_RES   26.6     // msec
#define NEARW        30 
#define MID          85       //Home: 85  //Regular: 100
#define CENTRE       95       //Home: 85  //Regular: 70
#define FARb         100 
//=============================================================================
//                                  MACRO
//=============================================================================
#define BeepOn()   output_high(BUZZER)
#define BeepOff()  output_low(BUZZER)

#define LedOn()    output_high(LED)
#define LedOff()   output_low(LED)

#define beep()   { BeepOn(); delay_ms(80); BeepOff(); }
#define doblebeep()  { beep(); delay_ms(100); beep(); delay_ms(80);  }



//=============================================================================
//                           Variabili  globali
//=============================================================================

int1 flagWL=FALSE;         //Flag per l'interrupt su RB3(WhiteLine)
int1 flagCM=FALSE;         //Flag per switch dei movimenti composti. Utilizzato
                           //insieme a CHRONO_CM
int8 tempWL=0;

unsigned int16  beepTick;
unsigned int16  ledTick;
int1   robotReady;  //FALSE non pronto  -   TRUE pronto
//=============================================================================
//                                  END
//=============================================================================
