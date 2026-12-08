/* ****************************************************************************
** Utility.c                                                                 **
**                                                                           **
** Libreria di funzioni di utilità per roboSW v2.0                           **
**                                                    (C)bb Monterotondo-Rm  **
**************************************************************************** */

//=============================================================================
//                           GENERAL PURPOSE 
//=============================================================================
/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: Beep                                           
++ Description: Beep Buzzer di sistema
++ Author: na -> Nicola Amoroso                                 
++ Parameters: msec                                             
++ Returned: Void                                               
+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
void Beep2(unsigned int16 msec) 
{
   beepTick = msec / TIMER1_RES;
   BeepOn();
}

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: Led                                                                
++ Description: Led di sistema
++ Author: na -> Nicola Amoroso                                                   
++ Parameters: msec                                                                         
++ Returned: Void                                                                       
+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
void Led2(unsigned int16 msec)
{
   ledTick = msec / TIMER1_RES;
   LedOn();
}

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: Led                                                                
++ Description: onOFF led toggle
++ Author: na -> Nicola Amoroso                                                   
++ Parameters: msec                                                                         
++ Returned: Void                                                                       
+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
void LedToggle()  {
   static int1 onOff=FALSE;
   if(onOff==FALSE) {
      LedOn();
      onOff=TRUE;
   }
   else {
      LedOff();
      onOff=FALSE;
   }
}

//=============================================================================
//                            PRINT ON LCD   
//=============================================================================
void showLCD(void){
   lcd_gotoxy(1,2);
   printf(lcd_putc,"N%u    ",robo.perif.infrared.near);
   //lcd_gotoxy(1,3);
   //printf(lcd_putc,"I%u D%u  N%u  F%u  O%u",robo.perif.infrared.pos,robo.perif.infrared.dist,robo.perif.infrared.near,robo.perif.infrared.far,robo.perif.infrared.outBall);
   //printf(lcd_putc,"Z f%u  s%u  o%u",robo.field.zone.first,robo.field.zone.second,robo.field.zone.one);
   lcd_gotoxy(10,1);
   printf(lcd_putc,"c12: %u   ",c12);   //Rampa motori
   lcd_gotoxy(1,4);
   printf(lcd_putc,"WL f%u  s%u  o%u",robo.field.wl.first, robo.field.wl.second, robo.field.wl.one);
   lcd_gotoxy(1,3);
   printf(lcd_putc,"W f%u  s%u  o%u",robo.field.wall.first,robo.field.wall.second,robo.field.wall.one);
   //printf(lcd_putc,"uN%u        uS%u    ",robo.perif.usNord,robo.perif.usSud);
   //printf(lcd_putc,"uW%u        uE%u    ",robo.perif.usWest,robo.perif.usEst);
}

//=============================================================================
//                               FIELD
//=============================================================================
/***********************************************
* autor: Andrea Barbato                        *
* Function: pesoLato                           *
* Il peso di un lato per toOne: N=1, E=2, S=4, *
* O=7. La somma di due lati diversi e' unica,  *
* quindi dice da sola la combinazione.         *
* flagWl a TRUE per i codici della whiteLine   *
* (N2, E2, S2, O2), a FALSE per WALL & ZONE.   *
***********************************************/
int8 pesoLato(int8 lato, int1 flagWl){
   if(flagWl){
      switch(lato){
         case N2: return(1);
         case E2: return(2);
         case S2: return(4);
         case O2: return(7);
      }
   }else{
      switch(lato){
         case NORD:  return(1);
         case EST:   return(2);
         case SUD:   return(4);
         case OVEST: return(7);
      }
   }
   return(0);
}

/***********************************************
* autor: Andrea Barbato                        *
* Function: toOne                              *
* Salva su un'unica variabile le due variabili *
* temporali, cosi' da renderle piu' leggibili: *
* somma i pesi dei due lati (pesoLato) e dalla *
* somma ricava la combinazione.                *
* attivare il flag per toOne della whiteLine,  *
* a FALSE per WALL & ZONE                      *
***********************************************/
int8 toOne(int8* pfirst, int8* psecond, int1 flagWl){
   switch(pesoLato(*pfirst, flagWl) + pesoLato(*psecond, flagWl)){
      case 1:  return(NORD);        // n
      case 2:  return(EST);         // e
      case 4:  return(SUD);         // s
      case 7:  return(OVEST);       // o
      case 3:  return(NORDEST);     // n+e
      case 5:  return(SUDNORD);     // n+s
      case 8:  return(NORDOVEST);   // n+o
      case 6:  return(SUDEST);      // s+e
      case 11: return(SUDOVEST);    // s+o
      case 9:  return(ESTOVEST);    // e+o
   }
   return(0);                       // nessun lato
}
/***********************************************
* autor: Andrea Barbato                        *
* Function: loadField                          * 
* riempie le variabili temporali .first .second*
* di whiteLine Wall & Zone                     *
***********************************************/
void loadField(void){
   robotReady=0;
   //load WALL
   if(!robo.field.wall.first){                  //Se first vuoto
      if(!robo.field.wall.second){              //e second vuoto:
         if(robo.perif.usNord<NEARW){           //riempi first
            robo.field.wall.first=NORD;       
            startChrono(CHRONO_WLL1);
         }
         if(robo.perif.usSud<NEARW){            
            robo.field.wall.first=SUD;
            startChrono(CHRONO_WLL1);
         }
         if(robo.perif.usEst<NEARW){              
            robo.field.wall.first=EST;
            startChrono(CHRONO_WLL1);
         }
         if(robo.perif.usWest<NEARW){            
            robo.field.wall.first=OVEST;
            startChrono(CHRONO_WLL1);
         }                                            
      }else{                           //Se first è vuoto e second è pieno                                     
         robo.field.wall.first=robo.field.wall.second;//porta second in first.
         robo.field.wall.second=0;
         time[CHRONO_WLL1]=time[CHRONO_WLL2];   //Inverti il timer
         StartChrono(CHRONO_WLL2);              //reset timer WLL2 
      }
   }else{                                       //Se first è pieno 
      switch(robo.field.wall.first){            //verifica solo se resettare
            case NORD:                          //il timer.
               if(robo.perif.usNord<NEARW){          
                  startChrono(CHRONO_WLL1);
               }
               break;
            case SUD:
               if(robo.perif.usSud<NEARW){          
                  startChrono(CHRONO_WLL1);
               }
               break;
            case EST:
               if(robo.perif.usEst<NEARW){          
                  startChrono(CHRONO_WLL1);
               }
               break;
            case OVEST:
               if(robo.perif.usWest<NEARW){          
                  startChrono(CHRONO_WLL1);
               }
               break;   
         }
      if(!robo.field.wall.second){              //e second è vuoto
         if((robo.perif.usNord<NEARW)&&(robo.field.wall.first!=NORD)){              
            robo.field.wall.second=NORD;        //verifica anche che non sia
            startChrono(CHRONO_WLL2);           //il valore già salvato su 
         }                                      //first.
         if((robo.perif.usSud<NEARW)&&(robo.field.wall.first!=SUD)){            
            robo.field.wall.second=SUD;
            startChrono(CHRONO_WLL2);
         }
         if((robo.perif.usEst<NEARW)&&(robo.field.wall.first!=EST)){              
            robo.field.wall.second=EST;
            startChrono(CHRONO_WLL2);
         }
         if((robo.perif.usWest<NEARW)&&(robo.field.wall.first!=OVEST)){            
            robo.field.wall.second=OVEST;
            startChrono(CHRONO_WLL2);
         }
      }else{                                    //se entrambi sono pieni
         switch(robo.field.wall.second){        //verifica reset timer second
            case NORD:
               if(robo.perif.usNord<NEARW){          
                  startChrono(CHRONO_WLL2);
               }
               break;
            case SUD:
               if(robo.perif.usSud<NEARW){          
                  startChrono(CHRONO_WLL2);
               }
               break;
            case EST:
               if(robo.perif.usEst<NEARW){          
                  startChrono(CHRONO_WLL2);
               }
               break;
            case OVEST:
               if(robo.perif.usWest<NEARW){          
                  startChrono(CHRONO_WLL2);
               }
               break;   
         }
      }
   }
   switch(robo.field.wl.first){      //Verifica annullamento tramite WL
      case N2: 
         if(robo.field.wall.first==NORD){
            robo.field.wall.first=0;
            startChrono(CHRONO_WLL1);
         }else{
            if(robo.field.wall.second==NORD){
               robo.field.wall.second=0;
               startChrono(CHRONO_WLL2);
            }
         }
         break;
      case S2: 
         if(robo.field.wall.first==SUD){
            robo.field.wall.first=0;
            startChrono(CHRONO_WLL1);
         }else{
            if(robo.field.wall.second==SUD){
               robo.field.wall.second=0;
               startChrono(CHRONO_WLL2);
            }
         }
         break;
      case E2: 
         if(robo.field.wall.first==EST){
            robo.field.wall.first=0;
            startChrono(CHRONO_WLL1);
         }else{
            if(robo.field.wall.second==EST){
               robo.field.wall.second=0;
               startChrono(CHRONO_WLL2);
            }
         }
         break;   
      case O2: 
         if(robo.field.wall.first==OVEST){
            robo.field.wall.first=0;
            startChrono(CHRONO_WLL1);
         }else{
            if(robo.field.wall.second==OVEST){
               robo.field.wall.second=0;
               startChrono(CHRONO_WLL2);
            }
         }
         break;
   }
   switch(robo.field.wl.second){      //Verifica annullamento tramite WL
      case N2: 
         if(robo.field.wall.first==NORD){
            robo.field.wall.first=0;
            startChrono(CHRONO_WLL1);
         }else{
            if(robo.field.wall.second==NORD){
               robo.field.wall.second=0;
               startChrono(CHRONO_WLL2);
            }
         }
         break;
      case S2: 
         if(robo.field.wall.first==SUD){
            robo.field.wall.first=0;
            startChrono(CHRONO_WLL1);
         }else{
            if(robo.field.wall.second==SUD){
               robo.field.wall.second=0;
               startChrono(CHRONO_WLL2);
            }
         }
         break;
      case E2: 
         if(robo.field.wall.first==EST){
            robo.field.wall.first=0;
            startChrono(CHRONO_WLL1);
         }else{
            if(robo.field.wall.second==EST){
               robo.field.wall.second=0;
               startChrono(CHRONO_WLL2);
            }
         }
         break;   
      case O2: 
         if(robo.field.wall.first==OVEST){
            robo.field.wall.first=0;
            startChrono(CHRONO_WLL1);
         }else{
            if(robo.field.wall.second==OVEST){
               robo.field.wall.second=0;
               startChrono(CHRONO_WLL2);
            }
         }
         break;
   }
   robo.field.wall.one=toOne(&robo.field.wall.first, &robo.field.wall.second, 0);
   ////////////////////////////////////////////////////////////////////end WALL
   //load ZONE
   int16 uNORD=robo.perif.usNord, uSUD=robo.perif.usSud;
   if(uNORD>uSUD) uSUD=0;
   else  uNORD=0;
   
   if((uNORD>MID)||(robo.field.wl.first==S2)){
      robo.field.zone.first=SUD;
      startChrono(CHRONO_ZONE1);
   }
   if((uSUD>MID)||(robo.field.wl.first==N2)){
      robo.field.zone.first=NORD;
      startChrono(CHRONO_ZONE1);
   }
   if((robo.perif.usWest>CENTRE)||(robo.field.wl.first==E2)){
      robo.field.zone.second=EST;
      startChrono(CHRONO_ZONE2);
   }
   if((robo.perif.usEst>CENTRE)||(robo.field.wl.first==O2)){
      robo.field.zone.second=OVEST;
      startChrono(CHRONO_ZONE2);
   }
   robo.field.zone.one=toOne(&robo.field.zone.first, &robo.field.zone.second, 0);
   ////////////////////////////////////////////////////////////////////end ZONE
   if(robo.perif.infrared.dist>65) robo.perif.infrared.far=TRUE;
   else  robo.perif.infrared.far=FALSE;
   
   field.wa[0]=robo.field.wall.first;
   field.wa[1]=robo.field.wall.second;
   field.zone=robo.field.zone.one;
}

/***********************************************
* autor: Andrea Barbato                        *
* Function: timingField                        *
* Verifica l'azzeramento delle variabili       *              
* temporali WALL e ZONE                        *
***********************************************/
void timingField(void){
   //WALL
   if(ElapsedTime(CHRONO_WLL1)>=(750/TIMER1_RES)){
      robo.field.wall.first=0;
      startChrono(CHRONO_WLL1);
      if(robo.field.wall.second){
         robo.field.wall.first=robo.field.wall.second;
         robo.field.wall.second=0;
         time[CHRONO_WLL1]=time[CHRONO_WLL2];
         startChrono(CHRONO_WLL2);
      }
   }
   if(ElapsedTime(CHRONO_WLL2)>=(750/TIMER1_RES)){
      robo.field.wall.second=0;
      startChrono(CHRONO_WLL2);
   }
   //ZONE
   if(ElapsedTime(CHRONO_ZONE1)>=(2000/TIMER1_RES)){
      robo.field.zone.first=0;
      startChrono(CHRONO_ZONE1);
   }
   if(ElapsedTime(CHRONO_ZONE2)>=(2000/TIMER1_RES)){
      robo.field.zone.second=0;
      startChrono(CHRONO_ZONE2);
   }
   
   field.wa[0]=robo.field.wall.first;
   field.wa[1]=robo.field.wall.second;
   field.zone=robo.field.zone.one;
}

//=============================================================================
//                            WHITE LINE   
//=============================================================================
/***********************************************
* autor: Andrea Barbato                        *
* Function: timingField                        *
* Verifica l'azzeramento delle variabili       *              
* temporali whiteLine                          *
***********************************************/
void showTimerWL(void){
   if(ElapsedTime(CHRONO_WL1)>=(2500/TIMER1_RES)){    //Per 2.5s tiene il
      robo.field.wl.first=0;                          //dato della WL.
      StartChrono(CHRONO_WL1);
      if(robo.field.wl.second){
         robo.field.wl.first=robo.field.wl.second;
         robo.field.wl.second=0;
         time[CHRONO_WL1]=time[CHRONO_WL2];
         StartChrono(CHRONO_WL2);
      }
   }
   if(ElapsedTime(CHRONO_WL2)>=(2500/TIMER1_RES)){
      robo.field.wl.second=0;
      StartChrono(CHRONO_WL2);
   }
   
   field.wl[0]=robo.field.wl.first;
   field.wl[1]=robo.field.wl.first;
}

//=============================================================================
//                            END   
//=============================================================================

