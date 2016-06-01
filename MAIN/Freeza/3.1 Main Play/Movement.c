//=============================================================================
//                            PLAY MOVEMENT
//=============================================================================
signed int16 delta(int16 x){
   signed int16 x1=x;
   if(x1>180)
      return(x1-360);
   return(x1);
}
///////////////SINGLE MOTOR COMMAND////////////////////////////////////////////
//Motore Anteriore Sinistro
#DEFINE M1O         0x04   //Motore SX INDIETRO  (RJ0=0-RJ2=1)PortJ 0000 0100
#DEFINE M1A         0x05   //Motore SX AVANTI    (RJ0=1-RJ2=1)PortJ 0000 0101
//Motore Posteriore Sinistro         //////////////////////////////////////////
#DEFINE M2O         0x04   //Motore SX INDIETRO  (RJ1=0-RJ2=1)PortJ 0000 0100
#DEFINE M2A         0x06   //Motore SX AVANTI    (RJ1=1-RJ2=1)PortJ 0000 0110
//Motore Posteriore Destro                              
#DEFINE M3A         0x20   //Motore DX INDIETRO  (RJ3=0-RJ5=1)PortJ 0010 0000
#DEFINE M3O         0x28   //Motore DX AVANTI    (RJ3=1-RJ5=1)PortJ 0010 1000
//Motore Anteriore Destro                              
#DEFINE M4A         0x20   //Motore DX INDIETRO  (RJ4=0-RJ5=1)PortJ 0010 0000
#DEFINE M4O         0x30   //Motore DX AVANTI    (RJ4=1-RJ5=1)PortJ 0011 0000
                                     ////////////////////////////////////////// 
/*
      /M1       M4\           
       
            
            
      \M2       M3/
*/

/*MOVIMENTI SINGOLI MOTORI*/
int16 motor1(signed int16 speed){
   set_pwm9_duty(abs(speed));   //Motore Ant SX
   if(speed>0)
      return(M1O);
   return(M1A);
}
int16 motor2(signed int16 speed){
   set_pwm10_duty(abs(speed));  //Motore Post SX
   if(speed>0)
      return(M2O);
   return(M2A);
}
int16 motor3(signed int16 speed){
   set_pwm7_duty(abs(speed));   //Motore Ant SX
   if(speed>0)
      return(M3O);
   return(M3A);
}
int16 motor4(signed int16 speed){
   set_pwm8_duty(abs(speed));   //Motore Ant DX
   if(speed>0)
      return(M4O);
   return(M4A);
}

/*MOVIMENTI ROBOT*/

void RottaN(int16 speed){
   
   float KP=1.5;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1(-speed+err) | motor4(speed+err) |
      motor2(-speed+err) | motor3(speed+err)
      );
}
void RottaNO(int16 speed){
   
   float KP=4;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1(0+err) | motor4(speed+err) |
      motor2(-speed+err) | motor3(0+err)
      );
}
void RottaO(int16 speed){
   
   float KP=4;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1(speed+err) | motor4(speed+err) |
      motor2(-speed+err) | motor3(-speed+err)
      );
}
void RottaSO(int16 speed){
   
   float KP=4;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1(speed+err) | motor4(0+err) |
      motor2(0+err) | motor3(-speed+err)
      );
}
void RottaS(int16 speed){
   
   float KP=4;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1(speed+err) | motor4(-speed+err) |
      motor2(speed+err) | motor3(-speed+err)
      );
}
void RottaSE(int16 speed){
   
   float KP=4;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1(0+err) | motor4(-speed+err) |
      motor2(speed+err) | motor3(0+err)
      );
}
void RottaE(int16 speed){
   
   float KP=4;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1(-speed+err) | motor4(-speed+err) |
      motor2(speed+err) | motor3(speed+err)
      );
}
void RottaNE(int16 speed){
   
   float KP=4;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1(-speed+err) | motor4(0+err) |
      motor2(0+err) | motor3(speed+err)
      );
}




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
