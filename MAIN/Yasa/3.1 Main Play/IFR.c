//=============================================================================
//                                  IFR   
//=============================================================================


//Ha visto la palla
int1 isBallPresent(int8 pos)  {
   if( pos > 0 && pos < 21)
      return TRUE;
   else
      return FALSE;
}

/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: CardinalIFR                                                               
++ Description: Porta gli infrarossi in una scala 1-12 (divisione ogni 30°)
++ Author: Andrea Barbato                                                  
++ Parameters: robo.perif.infrared.pos                                                                        
++ Returned: robo.perif.infrared.ir                                                                       
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
IrE cardinalIFR(int8 pos){
   switch(pos){   
      Case p15:
      Case p0:
      Case p345:
         return(g0);
         break;
      Case p330:
      Case p315:
         return(g330);
         break;
      Case p300:
      Case p285:
         return(g300);
      Case p270:
         return(g270);
         break;
      Case p240:
         return(g240);
         break;
      Case p210:
         return(g210);
         break;
      Case p180:
         return(g180);
         break;
      Case p150:
         return(g150);
         break;
      Case p120:
         return(g120);
         break;
      Case p90:
         return(g90);
         break;
      Case p75:
      Case p60:
         return(g60);
         break;
      Case p45:
      Case p30:
      //Case 18:
         return(g30);
         break;
   }
}

/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function:   DarkIFR                                               (scala 12)                                                        
++ Description:   Manda a zero l'infrarosso se è dal lato della linea bianca 
                  presa, se ciò succede attiva il flag noBall
++ Author: Andrea Barbato, Alberto Baccarelli                                                 
++ Parameters: robo.field.wl.one            
++ Returned:   robo.perif.infrared.ir  robo.perif.infrared.noBall                                                                        
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
//SBAGLIATA DA MODIFICARE!!
int1 DarkIFR(int8 oneWL, int8* irr){
   switch(oneWL){
      case NORD:
         if((*irr>=g240)||(*irr<=g60)){
            *irr=0;
            return(TRUE);
         }
         break;
      case NORDOVEST:
         if((*irr>=g150)||(*irr<=g300)){
            *irr=0;
            return(TRUE);
         }
         break;
      case OVEST:
         if((*irr>=g150)&&(*irr<=g30)){
            *irr=0;
            return(TRUE);
         }
         break;
      case SUDOVEST:
         if((*irr>=g240)&&(*irr<=g30)){
            *irr=0;
            return(TRUE);
         }
         break;
      case SUD:
         if((*irr>=g240)&&(*irr<=g120)){
            *irr=0;
            return(TRUE);
         }
         break;
      case SUDEST:
         if((*irr>=g330)&&(*irr<=g120)){
            *irr=0;
            return(TRUE);
         }
         break;
      case EST:
         if((*irr>=g330)&&(*irr<=g210)){
            *irr=0;
            return(TRUE);
         }
         break;
      case NORDEST:
         if((*irr>=g60)||(*irr<=g210)){
            *irr=0;
            return(TRUE);
         }
         break;
      case SUDNORD:
      case ESTOVEST:
         *irr=0;
         return(TRUE);
         break;
         
   }
   return(FALSE);
}

/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function:   DarkPos                                                                     
++ Description:   Manda a zero l'infrarosso se è dal lato della linea bianca 
                  presa, se ciò succede attiva il flag noBall
++ Author: Andrea Barbato                                              
++ Parameters: robo.field.wl.one            
++ Returned:   robo.perif.infrared.pos  robo.perif.infrared.noBall                                                                        
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
int1 DarkPOS(int8 oneWL, int8* irr){
   switch(oneWL){
      case NORD:
         if((*irr>=p75)||(*irr<=p285)){
            *irr=0;
            return(TRUE);
         }
         break;
      case NORDOVEST:
         if((*irr>=p150)||(*irr<=p300)){
            *irr=0;
            return(TRUE);
         }
         break;
      case OVEST:
         if((*irr>=p150)&&(*irr<=p30)){
            *irr=0;
            return(TRUE);
         }
         break;
      case SUDOVEST:
         if((*irr>=p240)&&(*irr<=p30)){
            *irr=0;
            return(TRUE);
         }
         break;
      case SUD:
         if((*irr>=p240)&&(*irr<=p120)){
            *irr=0;
            return(TRUE);
         }
         break;
      case SUDEST:
         if((*irr>=p330)&&(*irr<=p120)){
            *irr=0;
            return(TRUE);
         }
         break;
      case EST:
         if((*irr>=p330)&&(*irr<=p210)){
            *irr=0;
            return(TRUE);
         }
         break;
      case NORDEST:
         if((*irr>=p75)||(*irr<=p210)){
            *irr=0;
            return(TRUE);
         }
         break;
      case SUDNORD:
         *irr=0;
         return(TRUE);
         break;
      case ESTOVEST:
         *irr=0;
         return(TRUE);
         break;
   }
   return(FALSE);
}

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: DocI2c -> showIFR                                                                 
++ Description: Aggiorna posizione, distanza della palla e nearFLAG infrarossi
++ Author: na -> Nicola Amoroso -> Andrea Barbato                                                  
++ Parameters: Void                                                                         
++ Returned: Void                                                                       
+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
void  showIFR()   
{  
   int8 i=0, b=5;
   int1 ntemp;
   while( i!=2) {
      i++;
      i2c_start();
      i2c_write(slave+1);
      switch(i)   {
       case  1: robo.perif.infrared.dist=i2c_read(1);//Legge dato con attesa Ack
                robo.perif.infrared.pos=i2c_read(1); //Legge dato con attesa Ack
                ntemp=i2c_read(1);//Legge dato con attesa Ack
                break;
       case  2: b=i2c_read(1);//Legge dato con attesa Ack
                break;   
      }
      //$$1 i2c_stop();
   }
   if(ntemp){
      robo.perif.infrared.near=1;
      StartChrono(CHRONO_NF);
   }
   if(ElapsedTime(CHRONO_NF)>=1000/TIMER1_RES){
      robo.perif.infrared.near=ntemp;
      time[CHRONO_NF] = timerTick+501*TIMER1_RES;
   }
   
   DarkPOS(robo.field.wl.one,&robo.perif.infrared.pos);
   
   field.ir[0]=robo.perif.infrared.pos;
   field.ir[1]=robo.perif.infrared.near;
}
