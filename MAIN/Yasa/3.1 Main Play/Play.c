int8 ball;
int1 oBll;
int1 nBll;
int1 fBll;
int16 pnord;

//=============================================================================
//                            GO TO CENTER
//=============================================================================
/***********************************************
* autor: Andrea Barbato                        *
* Function: CentraOrizzontale                  *
* Centramento orizzontale tenendo conto delle  *
* white line, se per esempio viene vista la wl *
* OVEST viene controllato solo l'usOvest per il* 
* centramento, dato che rivolto probabilmente  *
* verso un muro reale                          *    
***********************************************/
int1 CentraOrizzontale(void){
   lcd_gotoxy(1,2);
   printf(lcd_putc,"Centra Oriz");
   int8 wl=robo.field.wl.one;
   int8 uE=robo.perif.usEst;
   int8 uO=robo.perif.usWest;
   signed int8 dlt=uE-uO;
   int16 spd;
   switch(wl){
      default:
         if(abs(dlt)<15)      return(TRUE);
         if(abs(dlt)>45)      spd=ACTION_SPEED2;
         else                 spd=SPEEDMOTOR;
         if(dlt<0)            Rotta(OVEST,spd,0);
         else                 Rotta(EST,spd,0);
         break;
      case NORD:
         if(abs(dlt)<15)      return(TRUE);
         if(abs(dlt)>45)      spd=ACTION_SPEED2;
         else                 spd=SPEEDMOTOR;
         if(dlt<0)            Rotta(SUDOVEST,spd,0);
         else                 Rotta(SUDEST,spd,0);
         break;
      case NORDOVEST:
         if((uO>40)&&(uO<70)) return(TRUE);
         if(uO>25)            spd=SPEEDMOTOR;
         else                 spd=ACTION_SPEED2;
         if(uO<60)            Rotta(SUDEST,spd,0);
         else                 Rotta(SUDOVEST,spd,0);
         break;
      case OVEST:
         if((uO>40)&&(uO<70)) return(TRUE);
         if(uO>25)            spd=SPEEDMOTOR;
         else                 spd=ACTION_SPEED2;
         if(uO<60)            Rotta(EST,spd,0);
         else                 Rotta(OVEST,spd,0);
         break;
      case SUDOVEST:
         if((uO>40)&&(uO<70)) return(TRUE);
         if(uO>25)            spd=SPEEDMOTOR;
         else                 spd=ACTION_SPEED2;
         if(uO<60)            Rotta(NORDEST,spd,0);
         else                 Rotta(NORDOVEST,spd,0);
         break;
      case SUD:
         if(abs(dlt)<15)      return(TRUE);
         if(abs(dlt)>45)      spd=ACTION_SPEED2;
         else                 spd=SPEEDMOTOR;
         if(dlt<0)            Rotta(NORDOVEST,spd,0);
         else                 Rotta(NORDEST,spd,0);
         break;
      case SUDEST:
         if((uE>40)&&(uE<70)) return(TRUE);
         if(uE>25)            spd=SPEEDMOTOR;
         else                 spd=ACTION_SPEED2;
         if(uE<60)            Rotta(NORDOVEST,spd,0);
         else                 Rotta(NORDEST,spd,0);
         break;
      case EST:
         if((uE>40)&&(uE<70)) return(TRUE);
         if(uE>25)            spd=SPEEDMOTOR;
         else                 spd=ACTION_SPEED2;
         if(uE<60)            Rotta(OVEST,spd,0);
         else                 Rotta(EST,spd,0);
         break;
      case NORDEST:
         if((uE>40)&&(uE<70)) return(TRUE);
         if(uE>25)            spd=SPEEDMOTOR;
         else                 spd=ACTION_SPEED2;
         if(uE<60)            Rotta(SUDOVEST,spd,0);
         else                 Rotta(SUDEST,spd,0);
         break;
   }
   return(FALSE);
}
/***********************************************
* autor: Andrea Barbato                        *
* Function: CentraVerticale                    *
* Centramento verticale tenendo conto delle    *
* white line.                                   *   
***********************************************/
int1 CentraVerticale(void){
   lcd_gotoxy(1,2);
   printf(lcd_putc,"Centra Vert");
   int8 wl=robo.field.wl.one;
   int8 uN=robo.perif.usNord;
   int8 uS=robo.perif.usSud;
   int16 spd;
   switch(wl){
      case NORD:
      case NORDOVEST:
      case NORDEST:
         if(uS<=50){
            return(TRUE);
         }
         if(uS>60){   
            spd=ACTION_SPEED;
         }else{ 
            if(uS>40){  
               spd=DEFENCE_SPEED;
            }else{
               spd=SPEEDMOTOR;
            }
         }
         Rotta(SUD,spd,0);
         break;
      case OVEST:
      case EST:
      default:
         if(uS<=50){
            if(uS>=15)
               return(TRUE);
            else
               Rotta(NORD,DEFENCE_SPEED,0);
               return(FALSE);
         }
         if(uS>60){   
            spd=ACTION_SPEED;
         }else{ 
            if(uS>40){  
               spd=DEFENCE_SPEED;
            }else{
               spd=SPEEDMOTOR;
            }
         }
         Rotta(SUD,spd,0);
         break;
      case SUD:
         Rotta(NORD,ACTION_SPEED,0);
         break;
      case SUDEST:
         Rotta(NORDOVEST,ACTION_SPEED,0);
         break;
      case SUDOVEST:
         Rotta(NORDEST,ACTION_SPEED,0);
         break;
   }
   return(FALSE);
}


/***********************************************
* autor: Andrea Barbato                        *
* Function: CentraVertOrizz                    *
* Somma delle due funzioni precedenti          *   
***********************************************/
int1 CentraVertOriz1(void){
   int8 wl=robo.field.wl.one;
   int8 uN=robo.perif.usNord;
   int8 uS=robo.perif.usSud;
   int8 uE=robo.perif.usEst;
   int8 uO=robo.perif.usWest;
   signed int8 dlt=uE-uO;
   int16 spd;
   
   switch(wl){
      default:
      case NORD:
         if(abs(dlt)<=20)  return(TRUE);
         if(abs(dlt)>=70)  spd=ACTION_SPEED;
         else              spd=ACTION_SPEED2;
         if(uS>70){
            if(dlt>0)      Rotta(SUDEST,spd,0);
            else           Rotta(SUDOVEST,spd,0);
         }else{
            if(dlt>0)      Rotta(EST,spd,0);
            else           Rotta(OVEST,spd,0);
         }
         break;
      
      case SUDNORD:
      case SUD:
         if(abs(dlt)<=20)  return(TRUE);
         if(abs(dlt)>=70)  spd=ACTION_SPEED;
         else              spd=ACTION_SPEED2;
         if(uS>70){
            if(dlt>0)      Rotta(SUDEST,spd,0);
            else           Rotta(SUDOVEST,spd,0);
         }else{
            if(uS>55){   
               if(dlt>0)      Rotta(EST,spd,0);
               else           Rotta(OVEST,spd,0);
            }else{
               if(dlt>0)      Rotta(NORDEST,spd,0);
               else           Rotta(NORDOVEST,spd,0);
            }
         }
         break;
         
      case NORDOVEST:
      case OVEST:
      case SUDOVEST:
         if(uO>=65){
            if(uO<=90)  return(TRUE);
            else{
               if(uS>70)   Rotta(SUDOVEST,ACTION_SPEED2,0);
               else{
                  if((uS<50)&&(uN>50))
                     Rotta(NORDOVEST,ACTION_SPEED2,0);
                  else 
                     Rotta(OVEST,ACTION_SPEED2,0);
               }   
            }
            return(FALSE);
         }
         if(uO>50)         spd=ACTION_SPEED2;
         else              spd=ACTION_SPEED;
         if(uS>70)         Rotta(SUDEST,spd,0);
         else{
            if((uS<50)&&(uN>50))
               if(uE<15)   Rotta(NORD,spd,0);
               else        Rotta(NORDEST,spd,0);
            else 
               Rotta(EST,spd,0);
         }
         break;
         
      case NORDEST:   
      case EST:
      case SUDEST:
         if(uE>=65){
            if(uE<=90)  return(TRUE);
            else{
               if(uS>70)   Rotta(SUDEST,ACTION_SPEED2,0);
               else{
                  if((uS<50)&&(uN>50))
                     Rotta(NORDEST,ACTION_SPEED2,0);
                  else 
                     Rotta(EST,ACTION_SPEED2,0);
               }   
            }
            return(FALSE);
         }
         if(uE>50)         spd=ACTION_SPEED2;
         else              spd=ACTION_SPEED;
         if(uS>70)         Rotta(SUDOVEST,spd,0);
         else{
            if((uS<50)&&(uN>50))
               if(uO<15)   Rotta(NORD,spd,0);
               else        Rotta(NORDOVEST,spd,0);
            else 
               Rotta(OVEST,spd,0);
         }
         break;
   }
   return(FALSE);
}

int1 CentraVertOriz2(void){
   int8 wl=robo.field.wl.one;
   //int8 uN=robo.perif.usNord;
   int8 uS=robo.perif.usSud;
   int8 uE=robo.perif.usEst;
   int8 uO=robo.perif.usWest;
   //signed int8 dlt=uE-uO;
   //int16 spd;
   switch(wl){
      default:
         if((uS>=16)&&(uS<=35))  return(TRUE);
         if(uS<16)               Rotta(NORD, ACTION_SPEED2,0);
         if(uS>25){
            if(uS<50)            Rotta(SUD, ACTION_SPEED2,0);
            else                 Rotta(SUD, ACTION_SPEED,0);
         }
         break;
      case SUDNORD:
      case SUDOVEST:
      case SUD:
      case SUDEST:
         if((uS>=55)&&(uS<=75))  return(TRUE);
         if(uS<55)               Rotta(NORD,ACTION_SPEED2,0);
         if(uS>75)               Rotta(SUD,ACTION_SPEED2,0);
         break;
   }
   return(FALSE);
}

/***********************************************
* autor: Andrea Barbato                        *
* Function: limitePosteriore                   *
* Verifica di non essere attaccato alla porta  * 
***********************************************/
int1 limitePosteriore(void){
   lcd_gotoxy(1,2);
   printf(lcd_putc,"Centra Post");
   int8 wl=robo.field.wl.one;
   int8 uS=robo.perif.usSud;
   int8 uN=robo.perif.usNord;
   switch(wl){
      case NORD:
      case NORDOVEST:
      case NORDEST:
         if(uS>35)
            Movimento(SUD,ACTION_SPEED2,0);
         else
            return(TRUE);
         break;
      case SUD:
      case SUDEST:
      case SUDOVEST:
         if(uN>35)
            Movimento(NORD,ACTION_SPEED2,0);
         else
            return(TRUE);
         break;
   }
   if(uS<35)   Movimento(NORD,DEFENCE_SPEED,0);
   else  return(TRUE);
   return(FALSE);
}

/***********************************************
* autor: Andrea Barbato                        *
* Function: Centramento                        *
* Esegue le funzioni precedenti                * 
***********************************************/
int1 Centramento(void){
   if(VersoPortaP2(35)){
      if(limitePosteriore()){
         //if(CentraOrizzontale()){
            //if(CentraVerticale()){
         if(CentraVertOriz1())
            if(CentraVertOriz2())
               return(TRUE);
            //}
         //}
      }
   }
   return(FALSE);
}

void loadNORDplay(void){
   switch(robo.field.zone.one){
      case NORDOVEST:
         pnord=330;
         break;
      case NORDEST:
         pnord=30;
         break;
      default:
         pnord=0;
         break;
      /*
      case NORD:
         pnord=330;
         break;
      case SUD:
         pnord=30;
         break;
      case EST:
         pnord=0;
         break;
      case OVEST:
         pnord=330;
         break;
      case SUDEST:
         pnord=30;
         break;
      case SUDOVEST:
         pnord=0;
         break;
      */
   }
}

void loadBall(void){
   ball=robo.perif.infrared.ir;
   oBll=robo.perif.infrared.outBall;
   nBll=robo.perif.infrared.near;
   fBll=robo.perif.infrared.far;
}

/*const int8 IcatchBall[12]={   NORD,                //g0
                              OVEST,               //g30
                              SUDOVEST,            //g60
                              SUD,                 //g90
                              SUD,                 //g120
                              SUDEST,              //g150
                              EST,                 //g180
                              SUDOVEST,            //g210
                              SUD,                 //g240
                              SUD,                 //g270
                              SUDEST,              //g300
                              EST,                 //g330
                           };
const int8 IrecovBall[12]={   NORD,                //g0
                              NORDOVEST,           //g30
                              NORDOVEST,           //g60
                              SUDOVEST,            //g90
                              SUDOVEST,            //g120
                              SUD,                 //g150
                              SUD,                 //g180
                              SUD,                 //g210
                              SUDEST,              //g240
                              SUDEST,              //g270
                              NORDEST,             //g300
                              NORDEST,             //g330
                           };*/
                           
//WHITE LINE               X    N    NO   O    SO   S    SE   E    NE   //IR            
const int8 Mrecov[12][9]={ AV,  0,   0,   AD,  AD,  AV,  AS,  AS,  0,   //g0
                           AS,  0,   0,   0,   0,   SX,  SX,  SX,  0,   //g30
                           SX,  0,   0,   0,   0,   SX,  SX,  SX,  0,   //g60   
                           IS,  IN,  0,   0,   0,   SX,  SX,  IS,  IS,  //g90
                           IS,  IN,  0,   0,   0,   0,   0,   IN,  SX,  //g120   
                           IN,  IN,  0,   0,   0,   0,   0,   SX,  SX,  //g150
                           IN,  IN,  DX,  DX,  0,   0,   0,   SX,  SX,  //g180
                           IN,  IN,  DX,  ID,  0,   0,   0,   0,   0,   //g210
                           ID,  IN,  DX,  ID,  0,   0,   0,   0,   0,   //g240
                           ID,  IN,  ID,  ID,  DX,  DX,  0,   0,   0,   //g270
                           AD,  0,   0,   ID,  DX,  DX,  0,   0,   0,   //g300
                           AD,  0,   0,   DX,  DX,  DX,  0,   0,   0,   //g330
                           };
//WHITE LINE               X    N    NO   O    SO   S    SE   E    NE   //IR
const int8 WSrecov[12][9]={AV,  0,   0,   0,   AV,  AV,  AV,  AV,  0,   //g0
                           AS,  0,   0,   0,   0,   SX,  SX,  SX,  0,   //g30
                           AS,  0,   0,   0,   0,   SX,  SX,  SX,  0,   //g60   
                           SX,  SX,  0,   0,   0,   SX,  SX,  SX,  SX,  //g90
                           SX,  SX,  0,   0,   0,   0,   0,   SX,  SX,  //g120   
                           SX,  SX,  0,   0,   0,   0,   0,   SX,  SX,  //g150
                           0,   0,   0,   0,   0,   0,   0,   0,   0,   //g180
                           DX,  DX,  DX,  DX,  0,   0,   0,   0,   0,   //g210
                           DX,  DX,  DX,  DX,  0,   0,   0,   0,   0,   //g240
                           DX,  DX,  DX,  DX,  DX,  DX,  0,   0,   0,   //g270
                           AD,  0,   0,   DX,  DX,  DX,  0,   0,   0,   //g300
                           AD,  0,   0,   DX,  DX,  DX,  0,   0,   0,   //g330
                           };
//WHITE LINE               X    N    NO   O    SO   S    SE   E    NE   //IR            
const int8 Mcatch[12][9]={ AV,  0,   0,   AD,  AD,  AV,  AS,  AS,  0,   //g0
                           SX,  0,   0,   0,   0,   SX,  AS,  SX,  0,   //g30
                           IS,  0,   0,   0,   0,   SX,  AS,  SX,  0,   //g60   
                           IN,  IN,  0,   0,   0,   SX,  SX,  IN,  IN,  //g90
                           IN,  IN,  0,   0,   0,   0,   0,   IN,  IN,  //g120   
                           ID,  IN,  0,   0,   0,   0,   0,   SX,  IN,  //g150
                           EO,  IN,  IN,  DX,  0,   0,   0,   SX,  IN,  //g180
                           IS,  IN,  IN,  DX,  0,   0,   0,   0,   0,   //g210
                           IN,  IN,  IN,  IN,  0,   0,   0,   0,   0,   //g240
                           IN,  IN,  IN,  ID,  DX,  DX,  0,   0,   0,   //g270
                           ID,  0,   0,   DX,  AD,  DX,  0,   0,   0,   //g300
                           DX,  0,   0,   DX,  AD,  DX,  0,   0,   0,   //g330
                           };
//WHITE LINE               X    N    NO   O    SO   S    SE   E    NE   //IR
const int8 WScatch[12][9]={AV,  0,   0,   AV,  AV,  AV,  AV,  AV,  0,   //g0
                           SX,  0,   0,   0,   0,   SX,  SX,  SX,  0,   //g30
                           SX,  0,   0,   0,   0,   SX,  SX,  SX,  0,   //g60  
                           SX,  SX,  0,   0,   0,   SX,  SX,  SX,  SX,  //g90
                           SX,  SX,  0,   0,   0,   0,   0,   SX,  SX,  //g120   
                           SX,  SX,  0,   0,   0,   0,   0,   SX,  SX,  //g150
                           0,   0,   0,   0,   0,   0,   0,   0,   0,   //g180
                           DX,  DX,  DX,  DX,  0,   0,   0,   0,   0,   //g210
                           DX,  DX,  DX,  DX,  0,   0,   0,   0,   0,   //g240
                           DX,  DX,  DX,  DX,  DX,  DX,  0,   0,   0,   //g270
                           DX,  0,   0,   DX,  DX,  DX,  0,   0,   0,   //g300
                           DX,  0,   0,   DX,  DX,  DX,  0,   0,   0,   //g330
                           };
//WHITE LINE               X    N    NO   O    SO   S    SE   E    NE   //IR
const int8 Mstd[12][9]={   AV,  0,   0,   AD,  AD,  AV,  AS,  AS,  0,   //g0
                           SX,  0,   0,   0,   0,   SX,  SX,  SX,  0,   //g30
                           IS,  0,   0,   0,   0,   SX,  SX,  IS,  0,   //g60   
                           IN,  IN,  0,   0,   0,   SX,  SX,  IN,  IN,  //g90
                           IN,  IN,  0,   0,   0,   0,   0,   IN,  IN,  //g120   
                           IN,  IN,  0,   0,   0,   0,   0,   SX,  IS,  //g150
                           EO,  EO,  ID,  DX,  0,   0,   0,   SX,  IS,  //g180
                           IN,  IN,  ID,  DX,  0,   0,   0,   0,   0,   //g210
                           IN,  IN,  IN,  IN,  0,   0,   0,   0,   0,   //g240
                           IN,  IN,  IN,  IN,  DX,  DX,  0,   0,   0,   //g270
                           ID,  0,   0,   ID,  DX,  DX,  0,   0,   0,   //g300
                           DX,  0,   0,   DX,  DX,  DX,  0,   0,   0,   //g330
                           };
//WHITE LINE               X    N    NO   O    SO   S    SE   E    NE   //IR
const int8 WSstd[12][9]={  AV,  0,   0,   AV,  AV,  AV,  AV,  AV,  0,   //g0
                           SX,  0,   0,   0,   0,   SX,  SX,  SX,  0,   //g30
                           SX,  0,   0,   0,   0,   SX,  SX,  SX,  0,   //g60  
                           SX,  SX,  0,   0,   0,   SX,  SX,  SX,  SX,  //g90
                           SX,  SX,  0,   0,   0,   0,   0,   SX,  SX,  //g120   
                           SX,  SX,  0,   0,   0,   0,   0,   SX,  SX,  //g150
                           0,   0,   0,   0,   0,   0,   0,   0,   0,   //g180
                           DX,  DX,  DX,  DX,  0,   0,   0,   0,   0,   //g210
                           DX,  DX,  DX,  DX,  0,   0,   0,   0,   0,   //g240
                           DX,  DX,  DX,  DX,  DX,  DX,  0,   0,   0,   //g270
                           DX,  0,   0,   DX,  DX,  DX,  0,   0,   0,   //g300
                           DX,  0,   0,   DX,  DX,  DX,  0,   0,   0,   //g330
                           };
      
void stdflagWS(void){
   if(robo.perif.usSud<50){
      RottaOl(WSstd[robo.perif.infrared.ir-1][robo.field.wl.one],ACTION_SPEED);
   }else{
      RottaOl(Mstd[robo.perif.infrared.ir-1][robo.field.wl.one],ACTION_SPEED);
   }
}
void recflagWS(void){
   if(robo.perif.usSud<50){
      RottaOl(WSrecov[robo.perif.infrared.ir-1][robo.field.wl.one],ACTION_SPEED);
   }else{
      RottaOl(Mrecov[robo.perif.infrared.ir-1][robo.field.wl.one],ACTION_SPEED);
   }
}
void catcflagWS(void){
   if(robo.perif.usSud<50){
      RottaOl(WScatch[robo.perif.infrared.ir-1][robo.field.wl.one],ACTION_SPEED);
   }else{
      RottaOl(Mcatch[robo.perif.infrared.ir-1][robo.field.wl.one],ACTION_SPEED);
   }
}

void catchBall(void){
   if(VersoPortaP(90,1)) 
      catcflagWS();  
}
void recoveryBall(void){
   if(VersoPortaP(90,1)) 
      recflagWS();
}
void GotoPull(void){
   Centramento();
}
void GotoCenter(void){
   Centramento();
}






/*//NO NEAR FLAG
void chooseState(void){  
   if(ball){                  //Palla giocabile
      stdFlagWS();
   }else{                     //Palla non giocabile
      GotoCenter();
   }                          //
}*/

/*NO DARK IFR
void chooseState(void){
   if(!robo.field.wl.one){       
      if(ball){
         if(nBll){                  //
            if(ball==g0){
               gotogol();
            }else{
               catchBall();
            }
         }else{                     //
            recoveryBall();
         }                       //
      }else{
         if(oBll){  
            GotoPull();
         }
         else{
            GotoCenter();
         }
      }
   }else{
      GotoCenter();
   }
}*/


