//=============================================================================
//                            PLAY MOVEMENT
//=============================================================================
/***********************************************
* autor: Andrea Barbato                        *
* Function: Ruota il robot verso nord con un   *
* errore accettato tra +sfas e -sfas, con      *
*  velocità variabile tramite una proporzione. *
*  VersoPortaP:  Se return(1) no robot Stop    *
*  VersoPortaP2: Se return(1) si robot Stop    *
*  VersoPortaP3: Se return(1) solo la prima    *
*                volta robot stop.             *
*  OutPut: 1= robot Centrato                   *
*          0= robot deCentrato                 *
***********************************************/
int1 VersoPortaP(int8 sfas,int1 ramp){
   unsigned int16 gradi_virtuali = robo.par.gradiVirtuali;
   if((gradi_virtuali>=360-sfas)||(gradi_virtuali<=sfas))  {
      return(TRUE);
   }
   int16 gradi_virt=gradi_virtuali;
   if(gradi_virt>180){
      gradi_virt=360-gradi_virt;
   }
   int16 vel=(gradi_virt*240/180)+60;
   if(gradi_virtuali>180){
      robot_RotOrario(vel,ramp);
   }else{
      robot_RotAntiOrario(vel,ramp);
   }
   return(FALSE);
}
///////////////////////////////////////////////////////////////////////////////
void turnerOrario(int16 speed){
   //Movimento_G(gradi,speed);
}
void turnerAntOrario(int16 speed){
   //Movimento_G(gradi,speed);
}
///////////////////////////////////////////////////////////////////////////////
/*Visualizza sul LCD la direzione in cui va il robot*/
void DebugMovement(int8 direzione1){
   lcd_gotoxy(1,4);
   switch(direzione1){
      case NORD:
         printf(lcd_putc,"NORD     ");
         break;
      case NORDOVEST:
         printf(lcd_putc,"NORDOVEST");
         break;
      case OVEST:
         printf(lcd_putc,"OVEST    ");
         break;
      case SUDOVEST:
         printf(lcd_putc,"SUDOVEST ");
         break;
      case SUD:
         printf(lcd_putc,"SUD      ");
         break;
      case SUDEST:
         printf(lcd_putc,"SUDEST   ");
         break;
      case EST:
         printf(lcd_putc,"EST      ");
         break;
      case NORDEST:
         printf(lcd_putc,"NORDEST  ");
         break;
      case TURN_OR:
         printf(lcd_putc,"TURN_OR  ");
         break;
      case TURN_AO:
         printf(lcd_putc,"TURN_AO  ");
         break;
   }
}
///////////////////////////////////////////////////////////////////////////////
/******************************************************************************
*  Author: Andrea Barbato                                                     *
*  Function: RottaKP(int8 dir, int16 vel)                                     *
*  Description: Effettua un movimento con correzione errore bussola KP        * 
******************************************************************************/
void RottaKP(int8 dir, int16 vel){
   DebugMovement(dir);     //Stampa il movimento effettuato
   if(VersoPortaP(80,1)){  //Se sfasamento maggiore di 80 correggi      
      switch(dir){
         case 0:  
            robot_Stop();
            break;
         case NORD:
            RottaN(vel,1);
            break;
         case NORDOVEST:
            RottaNO(vel,1); 
            break;
         case OVEST:
            RottaO(vel,1);
            break;
         case SUDOVEST:
            RottaSO(vel,1);
            break;
         case SUD:
            RottaS(vel,1);
            break;
         case SUDEST:
            RottaSE(vel,1);
            break;
         case EST:
            RottaE(vel,1);
            break;
         case NORDEST:
            RottaNE(vel,1);
            break;
            
         case TURN_OR:
            turnerOrario(vel);    
            break;
         case TURN_AO:
            turnerAntOrario(vel);
            break;
      }
   }
}
///////////////////////////////////////////////////////////////////////////////
/***********************************************
* autor: Andrea Barbato                        *
* Function: Genera il movimento in base al     *
* valore di direzione(vedi enum)               *
***********************************************/
void Rotta(unsigned int8 direzione, int16 vel, int1 ramp){
   lcd_gotoxy(1,4);
   DebugMovement(direzione);     //Stampa il movimento effettuato
   switch(direzione){
      case 0:  
         robot_Stop();                         break;
      case NORD:
         robot_Avanti(vel,ramp);               break;
      case NORDOVEST:
         robot_AvantiSX(vel,ramp);             break;
      case OVEST:
         robot_TrasversoSX(vel,ramp);          break;
      case SUDOVEST:
         robot_IndietroSX(vel,ramp);           break;
      case SUD:
         robot_Indietro(vel,ramp);             break;
      case SUDEST:
         robot_IndietroDX(vel,ramp);           break;
      case EST:
         robot_TrasversoDX(vel,ramp);          break;
      case NORDEST:
         robot_AvantiDX(vel,ramp);             break;
      case EO:
         if(robo.perif.usEst>robo.perif.usWest)
            robot_TrasversoDX(vel,ramp); 
         else
            robot_TrasversoSX(vel,ramp);
                                               break;
   }
}
///////////////////////////////////////////////////////////////////////////////
/***********************************************
* autor: Andrea Barbato                        *
* Function: Verifica se il robot è rivolto,    *
* con un errore accettato tra i +x/-x, verso   *
* il nord virtuale                             *
***********************************************/
int1 fuoriRotta(int8 sfas){
      int8 gradi=robo.par.gradiVirtuali;
      if((gradi>sfas)||(gradi<360-sfas)) return(TRUE);
      return(FALSE);
}
///////////////////////////////////////////////////////////////////////////////
                                          


