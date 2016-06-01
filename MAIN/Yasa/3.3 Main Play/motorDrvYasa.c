/* ========================================================================= */
/*                                                                           */
/*   motorDrvRobo4Mot.c                            Update to 20 Feb 2015     */
/*                                                                           */
/*   Description: Driver movimento motori Robot 4 ruote                      */
/*                                                                           */
/*                                                  (C)na Monterotondo-Rm    */
/* ========================================================================= */

///////////////// Motor SPEED - Duty-Cycle PWM Motor Control ///////////////////
#DEFINE ACTION_SPEED  500
#DEFINE ACTION_SPEED1 500
#DEFINE ACTION_SPEED2 500
#DEFINE BLOCK         800
#DEFINE DEFENCE_SPEED 300
#DEFINE SPEEDMOTOR    350
#DEFINE CONO          250
#DEFINE CONO_PLAY      80
#DEFINE CONO_2        160
#DEFINE STOP            0 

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
///////////////////////////////////////////////////////////////RAMPA///////////
int8 postMOV=0, postMOV1=0;
int8 c12=0;
#DEFINE RT  12  //Tempo totale di salita della rampa
#DEFINE SC12 2  //Valore di partenza della rampa  
//E' attivabile una rampa per rendere graduale la crescita al valore voluto
//Decidendo in quanti tempi arriva a quel punto(ogni tempo 26 ms)
///////////////////////////////////////////////////////////////////////////////
/*Porta la bussola da 0 a 360 a: -179 - 0 - 180*/
signed int16 delta(int16 x){
   signed int16 x1=x;
   if(x1>180)
      return(x1-360);
   return(x1);
}


/*MOVIMENTI SINGOLI MOTORI*/
//Se speed=positivo(+) rotazione oraria, else antioraria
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
/*costanti di correzione motori, moltiplicatori che compensano la differenza
  di potenza di diversi motori                                               */
#define M1  1
#define M2  1.3
#define M3  1
#define M4  1

signed int16 versPort=0;
signed int16 valutaVP(int8 zone){
   switch(zone){
      case NORDOVEST:
         return(-35);
      case NORDEST:
         return(35);
      default:
         return(0);
   }
}

void RottaN(int16 speed,int1 rampa){
   postMOV1=NORD;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=SUD)
         startChrono(CHRONO_MOV);
      postMOV=SUD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT*2) c12=RT*2;
      speed=speed/(RT*2)*c12; 
   }
   //*/
   
   float KP=2.45;
   KP=KP/(RT*2)*c12;

   signed int16 err=(versPort+delta(field.bussola))*KP;
   output_j(
      motor1((-speed+err)*M1) | motor4((speed+err)*M4) |
      motor2((-speed+err)*M2) | motor3((speed+err)*M3)
      );
}
void RottaNO(int16 speed,int1 rampa){
   postMOV1=NORDOVEST;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=SUD)
         startChrono(CHRONO_MOV);
      postMOV=SUD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/(RT)*c12; 
   }
   //*/
   
   float KP=2.45;
   KP=KP/(RT)*c12;

   signed int16 err=(delta(field.bussola))*KP;
   output_j(
      motor1((0+err)*M1)      | motor4((speed+err)*M4) |
      motor2((-speed+err)*M2) | motor3((0+err)*M3)
      );
}
void RottaO(int16 speed,int1 rampa){
   postMOV1=OVEST;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=SUD)
         startChrono(CHRONO_MOV);
      postMOV=SUD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT*2) c12=RT*2;
      speed=speed/(RT*2)*c12; 
   }
   //*/
   
   float KP=2.45;
   KP=KP/(RT*2)*c12; 
   
   signed int16 err=(delta(field.bussola))*KP;
   output_j(
      motor1((speed+err)*M1)  | motor4((speed+err)*M4) |
      motor2((-speed+err)*M2) | motor3((-speed+err)*M3)
      );
}
void RottaSO(int16 speed,int1 rampa){
   postMOV1=SUDOVEST;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=SUD)
         startChrono(CHRONO_MOV);
      postMOV=SUD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/(RT)*c12; 
   }
   //*/
   
   float KP=2.45;
   KP=KP/(RT)*c12;
   
   signed int16 err=(delta(field.bussola))*KP;
   output_j(
      motor1((speed+err)*M1) | motor4((0+err)*M4) |
      motor2((0+err)*M2)     | motor3((-speed+err)*M3)
      );
}
void RottaS(int16 speed,int1 rampa){
   postMOV1=SUD;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=SUD)
         startChrono(CHRONO_MOV);
      postMOV=SUD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT*2) c12=RT*2;
      speed=speed/(RT*2)*c12; 
   }
   //*/
   
   float KP=2.45;
   KP=KP/(RT*2)*c12;

   signed int16 err=(delta(field.bussola))*KP;
   output_j(
      motor1((speed+err)*M1) | motor4((-speed+err)*M4) |
      motor2((speed+err)*M2) | motor3((-speed+err)*M3)
      );
}
void RottaSE(int16 speed,int1 rampa){
   postMOV1=SUDEST;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=SUD)
         startChrono(CHRONO_MOV);
      postMOV=SUD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/(RT)*c12; 
   }
   //*/
   
   float KP=2.45;
   KP=KP/(RT)*c12;

   signed int16 err=(delta(field.bussola))*KP;
   output_j(
      motor1((0+err)*M1)     | motor4((-speed+err)*M4) |
      motor2((speed+err)*M2) | motor3((0+err)*M3)
      );
}
void RottaE(int16 speed,int1 rampa){
   postMOV1=EST;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=SUD)
         startChrono(CHRONO_MOV);
      postMOV=SUD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT*2) c12=RT*2;
      speed=speed/(RT*2)*c12; 
   }
   //*/
   
   float KP=2.45;
   KP=KP/(RT*2)*c12;
   
   signed int16 err=(delta(field.bussola))*KP;
   output_j(
      motor1((-speed+err)*M1) | motor4((-speed+err)*M4) |
      motor2((speed+err)*M2)  | motor3((speed+err)*M3)
      );
}
void RottaNE(int16 speed,int1 rampa){
   postMOV1=NORDEST;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=SUD)
         startChrono(CHRONO_MOV);
      postMOV=SUD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/(RT)*c12; 
   }
   //*/
   
   float KP=2.45;
   KP=KP/(RT)*c12;

   signed int16 err=(delta(field.bussola))*KP;
   output_j(
      motor1((-speed+err)*M1) | motor4((0+err)*M4) |
      motor2((0+err)*M2)      | motor3((speed+err)*M3)
      );
}


/*****************************************************************************\
//Movimenti intermedi di smussatura cerchio
//Questi due movimenti sono gli intermedi tra indietro destra e indietro,
//è bastato regolare la speed dei motori che variavano in questo intervallo.
//Si nota infatti come la velocità dei motori ind-dx & av-sx passi da 0
//(robot_IndietroDX) a speed(robot_Indietro) quindi si regolano semplicemente 
//i pwm in questo intervallo:
//0 -> 1/3 speed -> 2/3 speed -> speed   
******************************************************************************/

//Intermedio tra Indietro DX e Indietro
//con den=3
//num = 0 Indietro DX
//num = 1 intermedio più vicino a Indietro DX
//num = 2 intermedio più vicino a Indietro
//num = 3 Indietro
void robot_indDX_ind1(int16 speed, float x, int1 rampa){
   postMOV1=0;
   //Rampa
   if(rampa){
      if(postMOV1!=0)
         startChrono(CHRONO_MOV);
      postMOV=SUD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //*/
   
   float KP=2.45;
   KP=KP/(RT)*c12;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1((speed*x+err)*M1) | motor4((-speed+err)*M4) |
      motor2((speed+err)*M2)   | motor3((-speed*x+err)*M3)
      );
}

//Intermedio tra Indietro DX e Trasverso DX
//  con den=3
//  num = 0 Indietro DX
//  num = 1 intermedio più vicino a Indietro DX
//  num = 2 intermedio più vicino a Trasverso DX
//  num = 3 Trasverso DX
void robot_indDX_DX1(int16 speed, float x, int1 rampa){
   postMOV1=0;
   //Rampa
   if(rampa){
      if(postMOV1!=0)
         startChrono(CHRONO_MOV);
      postMOV=EST;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //
   
   float KP=2.45;
   KP=KP/(RT)*c12;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1((-speed*x+err)*M1) | motor4((-speed+err)*M4) |
      motor2((speed+err)*M2)    | motor3((speed*x+err)*M3)
      ); 
}

//Intermedio tra Indietro SX e Trasverso SX
//con den=3
//num = 0 Indietro SX
//num = 1 intermedio più vicino a Indietro SX
//num = 2 intermedio più vicino a Trasverso SX
//num = 3 Trasverso SX
void robot_avDX_DX1(int16 speed, float x, int1 rampa) {
   postMOV1=0;
   //Rampa
   if(rampa){
      if(postMOV1!=0)
         startChrono(CHRONO_MOV);
      postMOV=NORD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //*/
   
   float KP=2.45;
   KP=KP/(RT)*c12;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1((-speed+err)*M1)     | motor4((-speed*x+err)*M4) |
      motor2((speed*x+err)*M2)    | motor3((speed+err)*M3)
      );
}

//Intermedio tra Indietro SX e Trasverso SX
//con den=3
//num = 0 Indietro SX
//num = 1 intermedio più vicino a Indietro SX
//num = 2 intermedio più vicino a Trasverso SX
//num = 3 Trasverso SX
void robot_avDX_av1(int16 speed, float x, int1 rampa) {
   postMOV1=0;
   //Rampa
   if(rampa){
      if(postMOV1!=0)
         startChrono(CHRONO_MOV);
      postMOV=NORD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //*/
   
   float KP=2.45;
   KP=KP/(RT)*c12;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1((-speed+err)*M1)     | motor4((speed*x+err)*M4) |
      motor2((-speed*x+err)*M2)   | motor3((speed+err)*M3)
      );
}

//Intermedio tra Indietro SX e Trasverso SX
//con den=3
//num = 0 Indietro SX
//num = 1 intermedio più vicino a Indietro SX
//num = 2 intermedio più vicino a Trasverso SX
//num = 3 Trasverso SX
void robot_indSX_SX1(int16 speed, float x, int1 rampa){
   postMOV1=0;
   //Rampa
   if(rampa){
      if(postMOV1!=0)
         startChrono(CHRONO_MOV);
      postMOV=EST;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //*/
   
   float KP=2.45;
   KP=KP/(RT)*c12;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1((speed+err)*M1)     | motor4((speed*x+err)*M4) |
      motor2((-speed*x+err)*M2)  | motor3((-speed+err)*M3)
      );
}

//Intermedio tra Indietro SX e Trasverso SX
//con den=3
//num = 0 Indietro SX
//num = 1 intermedio più vicino a Indietro SX
//num = 2 intermedio più vicino a Trasverso SX
//num = 3 INDIETRO 
void robot_indSX_ind1(int16 speed, float x, int1 rampa){
   postMOV1=0;
   //Rampa
   if(rampa){
      if(postMOV1!=0)
         startChrono(CHRONO_MOV);
      postMOV=EST;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //*/
   
   float KP=2.45;
   KP=KP/(RT)*c12;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1((speed+err)*M1)     | motor4((-speed*x+err)*M4) |
      motor2((speed*x+err)*M2)   | motor3((-speed+err)*M3)
      );
}

//Intermedio tra Avanti SX e Trasverso SX
//con den=3
//num = 0 Avanti SX
//num = 1 intermedio più vicino a Avanti SX
//num = 2 intermedio più vicino a Trasverso SX
//num = 3 Trasverso SX
void robot_avSX_SX1(int16 speed, float x, int1 rampa){
   postMOV1=0;
   //Rampa
   if(rampa){
      if(postMOV1!=0)
         startChrono(CHRONO_MOV);
      postMOV=EST;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //*/
   
   float KP=2.45;
   KP=KP/(RT)*c12;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1((speed*x+err)*M1)  | motor4((speed+err)*M4) |
      motor2((-speed+err)*M2)   | motor3((-speed*x+err)*M3)
      );  
}

//Intermedio tra Avanti SX e Trasverso SX
//con den=3
//num = 0 Avanti SX
//num = 1 intermedio più vicino a Avanti SX
//num = 2 intermedio più vicino a Avanti
//num = 3 Avanti
void robot_avSX_av1(int16 speed, float x, int1 rampa){
   postMOV1=0;
   //Rampa
   if(rampa){
      if(postMOV1!=0)
         startChrono(CHRONO_MOV);
      postMOV=NORD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //*/
   
   float KP=2.45;
   KP=KP/(RT)*c12;

   signed int16 err=delta(field.bussola)*KP;
   output_j(
      motor1((-speed*x+err)*M1) | motor4((speed+err)*M4) |
      motor2((-speed+err)*M2)   | motor3((speed*x+err)*M3)
      );
}
///////////////////////////////////////////////////////////////////////////////
void Movimento_G(int16 gradi, int16 speed, int1 rampa){
   float rap_f=(float)gradi/360*8;
   int8 rap=(int8)rap_f;
   int16 sottr=(int16)rap*45;
   float x=(float)(gradi-sottr)/45;
   if(!(rap%2))   x=1-x;
   switch(rap){
      case 0: robot_avSX_av1(speed,x,rampa);     break;
      case 1: robot_avSX_SX1(speed,x,rampa);     break;
      case 2: robot_indSX_SX1(speed,x,rampa);    break;
      case 3: robot_indSX_ind1(speed,x,rampa);   break;
      case 4: robot_indDX_ind1(speed,x,rampa);   break;
      case 5: robot_indDX_DX1(speed,x,rampa);    break;
      case 6: robot_avDX_DX1(speed,x,rampa);     break;
      case 7: robot_avDX_av1(speed,x,rampa);     break;
   }
}
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
//////////////////////////// I 4 MOTORI del Robot /////////////////////////////
// MASX          1 //Motore Anteriore SX - Verso definito da RJ0 -- PWM 9
// MPSX          2 //Motore Posteriore SX - Verso definito da RJ1 -- PWM 10
// Enable Driver outputs per MADX e MASX livello logico RJ2 H (Alto-1)
// MPDX          3 //Motore Posteriore DX - Verso definito da RJ3 -- PWM 7
// MADX          4 //Motore Anteriore DX - Verso definito da RJ4 -- PWM 8
// Enable Driver outputs per MPDx e MADX livello logico RJ5 H (Alto-1)
///////////////////////////////////////////////////////////////////////////////
////////////////////////// INIZIALIZATION MOTOR BUS ///////////////////////////
//#DEFINE INIT_MOTOR    0x00 // Motori fermi (PortJ verso rotazione mot)
///////////////////////////////////////////////////////////////////////////////
///////////////SINGLE MOTOR COMMAND////////////////////////////////////////////
//Motore Anteriore Sinistro
#DEFINE MASXI         0x04   //Motore SX INDIETRO  (RJ0=0-RJ2=1)PortJ 0000 0100
#DEFINE MASXA         0x05   //Motore SX AVANTI    (RJ0=1-RJ2=1)PortJ 0000 0101
//Motore Posteriore Sinistro         //////////////////////////////////////////
#DEFINE MPSXI         0x04   //Motore SX INDIETRO  (RJ1=0-RJ2=1)PortJ 0000 0100
#DEFINE MPSXA         0x06   //Motore SX AVANTI    (RJ1=1-RJ2=1)PortJ 0000 0110
//Motore Posteriore Destro                              
#DEFINE MPDXI         0x20   //Motore DX INDIETRO  (RJ3=0-RJ5=1)PortJ 0010 0000
#DEFINE MPDXA         0x28   //Motore DX AVANTI    (RJ3=1-RJ5=1)PortJ 0010 1000
//Motore Anteriore Destro                              
#DEFINE MADXI         0x20   //Motore DX INDIETRO  (RJ4=0-RJ5=1)PortJ 0010 0000
#DEFINE MADXA         0x30   //Motore DX AVANTI    (RJ4=1-RJ5=1)PortJ 0011 0000
                                     ////////////////////////////////////////// 
///////////////////////////////////////////////////////////////////////////////
/* ******************** Movimenti base Singoli motori ********************** */
//Motore Anteriore SX avanti
void masx_Avanti(int16 speed) {
  output_j(MASXA);  //Motore SX avanti
  set_pwm10_duty(0);      
  set_pwm9_duty(speed);   //Motore Ant SX
  set_pwm8_duty(0);       
  set_pwm7_duty(0);       
}
//Motore Anteriore SX indietro
void masx_Indietro(int16 speed) {
  output_j(MPSXI);  //Motore SX indietro
  set_pwm10_duty(0);  
  set_pwm9_duty(speed);   //Motore Ant SX
  set_pwm8_duty(0);       
  set_pwm7_duty(0);       
}
//Motore Posteriore SX avanti
void mpsx_Avanti(int16 speed) {
  output_j(MPSXA);  //Motore Ant SX avanti
  set_pwm10_duty(speed);  //Motore Ant SX
  set_pwm9_duty(0);   
  set_pwm8_duty(0);       
  set_pwm7_duty(0);       
}
//Motore Posteriore SX indietro
void mpsx_Indietro(int16 speed) {
  output_j(MPSXI);  //Motore Post SX indietro
  set_pwm10_duty(speed);  //Motore Post SX
  set_pwm9_duty(0);   
  set_pwm8_duty(0);       
  set_pwm7_duty(0);       
}
//Motore Posteriore DX avanti
void mpdx_Avanti(int16 speed) {
  output_j(MPDXA);  //Motore Pos DX avanti
  set_pwm9_duty(0);  
  set_pwm10_duty(0);   
  set_pwm8_duty(0);  
  set_pwm7_duty(speed);      //Motore Pos DX
}
//Motore Posteriore DX indietro
void mpdx_Indietro(int16 speed) {
  output_j(MPDXI);  //Motore Pos DX indietro
  set_pwm9_duty(0);  
  set_pwm10_duty(0);   
  set_pwm8_duty(0);  
  set_pwm7_duty(speed);      //Motore Pos DX
}
//Motore Anteriore DX avanti
void madx_Avanti(int16 speed) {
  output_j(MADXA);   //Motore Ant DX avanti
  set_pwm9_duty(0); 
  set_pwm10_duty(0); 
  set_pwm8_duty(speed);  //Motore Ant DX
  set_pwm7_duty(0);  
}
//Motore Anteriore DX indietro
void madx_Indietro(int16 speed) {
  output_j(MADXI);    //Motore Ant DX indietro
  set_pwm9_duty(0);   
  set_pwm10_duty(0);  
  set_pwm8_duty(speed);   //Motore Ant DX
  set_pwm7_duty(0);   
}
//Motori fermi
void robot_Stop(void) {
   postMOV=0;
   output_j(0x00);  //Enable outputs Driver Low - outputs motori non abilitati
   set_pwm10_duty(0);  
   set_pwm9_duty(0);   
   set_pwm8_duty(0);
   set_pwm7_duty(0);
}
/* ************************ Movimenti base robot *************************** */
/*Rampa: La rampa si attiva tramite il flag rampa, questa verifica attraverso 
postMov se l'ultima direzione eseguita è la stessa che si sta per eseguire,
se no: parte un cronometro il quale arriverà massimo a RT, il valore del 
cronometro (+SC12) sarà il numeratore(denominatore RT), con il quale ad ogni
overflow si alzerà il valore della velocità. 
se sì: il cronometro non viene resettato e quindi si attua il procedimento 
sopra descritto.
Ciò per ottenere una rampa per arrivare al valore di speed dei motori voluto */
//Robot avanti
void robot_Avanti(int16 speed, int1 rampa) {
   output_j(MASXA | MADXA | MPSXA | MPDXA);  //Motori avanti
   //postMOV1=NORD;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=NORD)
         StartChrono(CHRONO_MOV);
      postMOV=NORD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>2*RT) c12=2*RT;
      speed=speed/(RT*2)*c12;
   }
   //*/
   int16 speed1=(float)speed*1.25;
//  output_j(0x3F);  //Motori avanti
   set_pwm10_duty(speed1);  //Motore Post SX
   set_pwm9_duty(speed);   //Motore Ant SX
   set_pwm8_duty(speed);   //Motore Ant DX
   set_pwm7_duty(speed);   //Motore Post DX
}
//Robot indietro
void robot_Indietro(int16 speed, int1 rampa) {
   postMOV1=SUD;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=SUD)
         startChrono(CHRONO_MOV);
      postMOV=SUD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT*2) c12=RT*2;
      speed=speed/(RT*2)*c12; 
   }
   //*/
   output_j(MASXI|MADXI|MPSXI|MPDXI);  //Motori Indietro
   int16 speed1=(float)speed*1.25;
   set_pwm10_duty(speed1);  //Motore Post SX
   set_pwm9_duty(speed);   //Motore Ant SX
   set_pwm8_duty(speed);   //Motore Ant DX
   set_pwm7_duty(speed);   //Motore Post DX
}
//Robot trasverso Destro - Movimento robot 90° DX
void robot_TrasversoDX(int16 speed, int1 rampa) {
   postMOV1=EST;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=EST)
         startChrono(CHRONO_MOV);
      postMOV=EST;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT*2) c12=RT*2;
      speed=speed/(RT*2)*c12; 
   }
   //*/
   output_j(MASXA | MPDXA | MADXI | MPSXI);  //Mov trasverso DX
   int16 speed1=(float)speed*1.25;
   set_pwm10_duty(speed1);  //Motore Post SX
   set_pwm9_duty(speed);   //Motore Ant SX
   set_pwm8_duty(speed);   //Motore Ant DX
   set_pwm7_duty(speed);   //Motore Post DX
}
//Robot trasverso sinistro - Movimento robot 90° SX
void robot_TrasversoSX(int16 speed, int1 rampa) {
   postMOV1=OVEST;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=OVEST)
         startChrono(CHRONO_MOV);
      postMOV=OVEST;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT*2) c12=RT*2;
      speed=speed/(RT*2)*c12; 
   }
   //*/
  output_j(MADXA | MPSXA| MASXI| MPDXI);  //Mov trasverso SX
  int16 speed1=(float)speed*1.25;
  set_pwm10_duty(speed1);  //Motore Post SX
  set_pwm9_duty(speed);   //Motore Ant SX
  set_pwm8_duty(speed);   //Motore Ant DX
  set_pwm7_duty(speed);   //Motore Post DX
}
//Robot avanti Destro - Movimento robot 45° DX
void robot_AvantiDX(int16 speed, int1 rampa) {
   postMOV1=NORDEST;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=NORDEST)
         startChrono(CHRONO_MOV);
      postMOV=NORDEST;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //*/
  output_j(MASXA | MPDXA);  //Mov avanti DX
  set_pwm10_duty(0);        //Motore Post SX
  set_pwm9_duty(speed);     //Motore Ant SX
  set_pwm8_duty(0);         //Motore Ant DX
  set_pwm7_duty(speed);     //Motore Post DX
}
//Robot indietro sinistro - Movimento robot 45° SX
void robot_IndietroSX(int16 speed, int1 rampa) {
   postMOV1=SUDOVEST;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=SUDOVEST)
         startChrono(CHRONO_MOV);
      postMOV=SUDOVEST;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //*/
  int16 speed1=(float)speed*1.15;
  output_j(MASXI | MPDXI);  //Mov indietro SX
  set_pwm10_duty(0);        //Motore Post SX
  set_pwm9_duty(speed);     //Motore Ant SX
  set_pwm8_duty(0);         //Motore Ant DX
  set_pwm7_duty(speed1);     //Motore Post DX
}
//Robot avanti Sinistro - Movimento robot 45° SX
void robot_AvantiSX(int16 speed, int1 rampa) {
   postMOV1=NORDOVEST;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=NORDOVEST)
         startChrono(CHRONO_MOV);
      postMOV=NORDOVEST;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //*/
  int16 speed1=(float)speed*1.35; 
  output_j(MPSXA | MADXA);  //Mov avanti DX
  set_pwm10_duty(speed1);        //Motore Post SX
  set_pwm9_duty(0);     //Motore Ant SX
  set_pwm8_duty(speed);         //Motore Ant DX
  set_pwm7_duty(0);     //Motore Post DX
}
//Robot indietro destro - Movimento robot 45° DX
void robot_IndietroDX(int16 speed, int1 rampa) {
   postMOV1=SUDEST;
   //Rampa
   if(rampa==TRUE){
      if(postMOV!=SUDEST)
         startChrono(CHRONO_MOV);
      postMOV=SUDEST;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //*/
   output_j(MPSXI | MADXI);  //Mov indietro DX
   int16 speed1=(float)speed*1.25;
   set_pwm10_duty(speed1);        //Motore Post SX
   set_pwm9_duty(0);              //Motore Ant SX
   set_pwm8_duty(speed);          //Motore Ant DX
   set_pwm7_duty(0);              //Motore Post DX
}
//Robot rotaione oraria - Movimento rotatorio orario del robot
void robot_RotOrario(int16 speed,int1 rampa) {
   postMOV1=9;
   //Rampa
   if(rampa==TRUE){
      if(postMOV1!=9)
         startChrono(CHRONO_MOV);
      postMOV=9;   
      c12=ElapsedTime(CHRONO_MOV)+7;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //
   output_j(MASXA | MADXI | MPDXI | MPSXA);  //Mov orario robot
   int16 speed1=(float)speed*1.25;
   set_pwm10_duty(speed1);        //Motore Post SX
   set_pwm9_duty(speed);          //Motore Ant SX
   set_pwm8_duty(speed);          //Motore Ant DX
   set_pwm7_duty(speed);          //Motore Post DX
}
//Robot rotaione antioraria - Movimento rotatorio antiorario del robot
void robot_RotAntiOrario(int16 speed,int1 rampa) {
   postMOV1=10;
   //Rampa
   if(rampa==TRUE){
      if(postMOV1!=10)
         startChrono(CHRONO_MOV);
      postMOV=10;   
      c12=ElapsedTime(CHRONO_MOV)+7;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //
   output_j(MASXI | MPSXI | MPDXA | MADXA);  //Mov antiorario robot
   int16 speed1=(float)speed*1.25;
   set_pwm10_duty(speed1);        //Motore Post SX
   set_pwm9_duty(speed);          //Motore Ant SX
   set_pwm8_duty(speed);          //Motore Ant DX
   set_pwm7_duty(speed);          //Motore Post DX
}


                                      




/*
void robot_indDX_ind(int16 speed, int8 num, int8 den){
   //Rampa
   if(postMOV!=SUD)
      startChrono(CHRONO_MOV);
   postMOV=SUD;   
   c12=ElapsedTime(CHRONO_MOV)+1;
   if(c12>12) c12=12;
   speed=speed/12*c12; 
   //
   output_j(MASXI|MADXI|MPSXI|MPDXI);  //Motori Indietro
   int16 speed1=(float)speed*1.085; 
   set_pwm10_duty(speed1);        //Motore Post SX
   set_pwm9_duty(speed/den*num);  //Motore Ant SX
   set_pwm8_duty(speed);          //Motore Ant DX
   set_pwm7_duty(speed/den*num);  //Motore Post DX   
}
//Intermedio tra Indietro DX e Trasverso DX
//  con den=3
//  num = 0 Indietro DX
//  num = 1 intermedio più vicino a Indietro DX
//  num = 2 intermedio più vicino a Trasverso DX
//  num = 3 Trasverso DX

void robot_indDX_DX(int16 speed, int8 num, int8 den){
   //Rampa
   if(postMOV!=EST)
      startChrono(CHRONO_MOV);
   postMOV=EST;   
   c12=ElapsedTime(CHRONO_MOV)+1;
   if(c12>12) c12=12;
   speed=speed/12*c12; 
   //
   output_j(MASXA | MPDXA | MADXI | MPSXI);  //Mov trasverso DX
   int16 speed1=(float)speed*1.085; 
   set_pwm10_duty(speed1);        //Motore Post SX
   set_pwm9_duty(speed/den*num);  //Motore Ant SX
   set_pwm8_duty(speed);          //Motore Ant DX
   set_pwm7_duty(speed/den*num);  //Motore Post DX   
}
//Intermedio tra Avanti DX e Trasverso DX
//con den=3
//num = 0 Avanti DX
//num = 1 intermedio più vicino a Avanti DX
//num = 2 intermedio più vicino a Trasverso DX
//num = 3 Trasverso DX

void robot_avDX_DX(int16 speed, int8 num, int8 den) {
   //Rampa
   if(postMOV!=EST)
      startChrono(CHRONO_MOV);
   postMOV=EST;   
   c12=ElapsedTime(CHRONO_MOV)+1;
   if(c12>12) c12=12;
   speed=speed/12*c12; 
   //
  int16 speed1=(float)speed*1.085; 
  output_j(MASXA | MPDXA | MADXI | MPSXI);  //Mov trasverso DX
  set_pwm10_duty(speed1/den*num); //Motore Post SX
  set_pwm9_duty(speed);          //Motore Ant SX
  set_pwm8_duty(speed/den*num);  //Motore Ant DX
  set_pwm7_duty(speed);          //Motore Post DX
}
//Intermedio tra Avanti DX e Avanti
//con den=3
//num = 0 Avanti DX
//num = 1 intermedio più vicino a Avanti DX
//num = 2 intermedio più vicino a Avanti
//num = 3 Avanti

void robot_avDX_av(int16 speed, int8 num, int8 den) {
   //Rampa
   if(postMOV!=NORD)
      startChrono(CHRONO_MOV);
   postMOV=NORD;   
   c12=ElapsedTime(CHRONO_MOV)+1;
   if(c12>12) c12=12;
   speed=speed/12*c12; 
   //
   int16 speed1=(float)speed*1.085;
  output_j(MASXA | MADXA | MPSXA | MPDXA);  //Motori avanti
  set_pwm10_duty(speed1/den*num); //Motore Post SX
  set_pwm9_duty(speed);          //Motore Ant SX
  set_pwm8_duty(speed/den*num);  //Motore Ant DX
  set_pwm7_duty(speed);          //Motore Post DX
}
//Robot movimenti intermedi di smussatura cerchio
//Questi due movimenti sono gli intermedi tra indietro sinistra e indietro,
//è bastato regolare la speed dei motori che variavano in questo intervallo.
//Si nota infatti come la velocità dei motori ind-sx & av-dx passi da 0
//(robot_IndietroDX) a speed(robot_Indietro) quindi si regolano semplicemente 
//i pwm in questo intervallo:
//0 -> 1/3 speed -> 2/3 speed -> speed                                         
//con den=3
//num = 0 Indietro SX
//num = 1 intermedio più vicino a Indietro SX
//num = 2 intermedio più vicino a Indietro
//num = 3 Indietro

void robot_indSX_ind(int16 speed, int8 num, int8 den){
   //Rampa
   if(postMOV!=SUD)
      startChrono(CHRONO_MOV);
   postMOV=SUD;   
   c12=ElapsedTime(CHRONO_MOV)+1;
   if(c12>12) c12=12;
   speed=speed/12*c12; 
   //
   output_j(MASXI|MADXI|MPSXI|MPDXI);  //Motori Indietro
   int16 speed1=(float)speed*1.085; 
   set_pwm10_duty(speed1/den*num);  //Motore Post SX
   set_pwm9_duty(speed);            //Motore Ant SX
   set_pwm8_duty(speed/den*num);    //Motore Ant DX
   set_pwm7_duty(speed);            //Motore Post DX      
}
//Intermedio tra Indietro SX e Trasverso SX
//con den=3
//num = 0 Indietro SX
//num = 1 intermedio più vicino a Indietro SX
//num = 2 intermedio più vicino a Trasverso SX
//num = 3 Trasverso SX

void robot_indSX_SX(int16 speed, int8 num, int8 den){
   //Rampa
   if(postMOV!=EST)
      startChrono(CHRONO_MOV);
   postMOV=EST;   
   c12=ElapsedTime(CHRONO_MOV)+1;
   if(c12>12) c12=12;
   speed=speed/12*c12; 
   //
   output_j(MADXA | MPSXA| MASXI| MPDXI);  //Mov trasverso SX
   int16 speed1=(float)speed*1.085; 
   set_pwm10_duty(speed1/den*num);  //Motore Post SX
   set_pwm9_duty(speed);            //Motore Ant SX
   set_pwm8_duty(speed/den*num);    //Motore Ant DX
   set_pwm7_duty(speed);            //Motore Post DX   
}
//Intermedio tra Avanti SX e Trasverso SX
//con den=3
//num = 0 Avanti SX
//num = 1 intermedio più vicino a Avanti SX
//num = 2 intermedio più vicino a Trasverso SX
//num = 3 Trasverso SX

void robot_avSX_SX(int16 speed, int8 num, int8 den){
   //Rampa
   if(postMOV!=EST)
      startChrono(CHRONO_MOV);
   postMOV=EST;   
   c12=ElapsedTime(CHRONO_MOV)+1;
   if(c12>12) c12=12;
   speed=speed/12*c12; 
   //
   output_j(MADXA | MPSXA| MASXI| MPDXI);  //Mov trasverso SX
   int16 speed1=(float)speed*1.085; 
   set_pwm10_duty(speed1);       //Motore Post SX
   set_pwm9_duty(speed/den*num); //Motore Ant SX
   set_pwm8_duty(speed);         //Motore Ant DX
   set_pwm7_duty(speed/den*num); //Motore Post DX   
}
//Intermedio tra Avanti SX e Trasverso SX
//con den=3
//num = 0 Avanti SX
//num = 1 intermedio più vicino a Avanti SX
//num = 2 intermedio più vicino a Avanti
//num = 3 Avanti

void robot_avSX_av(int16 speed, int8 num, int8 den){
   //Rampa
   if(postMOV!=NORD)
      startChrono(CHRONO_MOV);
   postMOV=NORD;   
   c12=ElapsedTime(CHRONO_MOV)+1;
   if(c12>12) c12=12;
   speed=speed/12*c12; 
   //
   output_j(MASXA | MADXA | MPSXA | MPDXA);  //Motori avanti
   int16 speed1=(float)speed*1.085; 
   set_pwm10_duty(speed1);       //Motore Post SX
   set_pwm9_duty(speed/den*num); //Motore Ant SX
   set_pwm8_duty(speed);         //Motore Ant DX
   set_pwm7_duty(speed/den*num); //Motore Post DX   
}
QUI SOPRA STESSE FUNZIONI MA CON NUM/DEN INVECE DI *X*/

//Movimenti intermedi di smussatura cerchio
//Questi due movimenti sono gli intermedi tra indietro destra e indietro,
//è bastato regolare la speed dei motori che variavano in questo intervallo.
//Si nota infatti come la velocità dei motori ind-dx & av-sx passi da 0
//(robot_IndietroDX) a speed(robot_Indietro) quindi si regolano semplicemente 
//i pwm in questo intervallo:
//0 -> 1/3 speed -> 2/3 speed -> speed                                         

/*
//Intermedio tra Indietro DX e Indietro
//con den=3
//num = 0 Indietro DX
//num = 1 intermedio più vicino a Indietro DX
//num = 2 intermedio più vicino a Indietro
//num = 3 Indietro

void robot_indDX_ind(int16 speed, float x, int1 rampa){
   //Rampa
   if(rampa){
      if(postMOV!=SUD)
         startChrono(CHRONO_MOV);
      postMOV=SUD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //
   output_j(MASXI|MADXI|MPSXI|MPDXI);  //Motori Indietro
   int16 speed1=(float)speed*1.25; 
   set_pwm10_duty(speed1);        //Motore Post SX
   set_pwm9_duty((int16)((float)speed*x));  //Motore Ant SX
   set_pwm8_duty(speed);          //Motore Ant DX
   set_pwm7_duty((int16)((float)speed*x));  //Motore Post DX   
}
//Intermedio tra Indietro DX e Trasverso DX
//  con den=3
//  num = 0 Indietro DX
//  num = 1 intermedio più vicino a Indietro DX
//  num = 2 intermedio più vicino a Trasverso DX
//  num = 3 Trasverso DX

void robot_indDX_DX(int16 speed, float x, int1 rampa){
   //Rampa
   if(rampa){
      if(postMOV!=EST)
         startChrono(CHRONO_MOV);
      postMOV=EST;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //
   output_j(MASXA | MPDXA | MADXI | MPSXI);  //Mov trasverso DX
   int16 speed1=(float)speed*1.25; 
   set_pwm10_duty(speed1);        //Motore Post SX
   set_pwm9_duty((int16)((float)speed*x));  //Motore Ant SX
   set_pwm8_duty(speed);          //Motore Ant DX
   set_pwm7_duty((int16)((float)speed*x));  //Motore Post DX   
}
//Intermedio tra Avanti DX e Trasverso DX
//con den=3
//num = 0 Avanti DX
//num = 1 intermedio più vicino a Avanti DX
//num = 2 intermedio più vicino a Trasverso DX
//num = 3 Trasverso DX

void robot_avDX_DX(int16 speed, float x, int1 rampa) {
   //Rampa
   if(rampa){
      if(postMOV!=EST)
         startChrono(CHRONO_MOV);
      postMOV=EST;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //
   int16 speed1=(float)speed*1.25; 
   output_j(MASXA | MPDXA | MADXI | MPSXI);  //Mov trasverso DX
   set_pwm10_duty((int16)((float)speed1*x)); //Motore Post SX
   set_pwm9_duty(speed);          //Motore Ant SX
   set_pwm8_duty((int16)((float)speed*x));  //Motore Ant DX
   set_pwm7_duty(speed);          //Motore Post DX
}
//Intermedio tra Avanti DX e Avanti
//con den=3
//num = 0 Avanti DX
//num = 1 intermedio più vicino a Avanti DX
//num = 2 intermedio più vicino a Avanti
//num = 3 Avanti

void robot_avDX_av(int16 speed, float x, int1 rampa) {
   //Rampa
   if(rampa){
      if(postMOV!=NORD)
         startChrono(CHRONO_MOV);
      postMOV=NORD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //
   int16 speed1=(float)speed*1.25;
   output_j(MASXA | MADXA | MPSXA | MPDXA);  //Motori avanti
   set_pwm10_duty((int16)((float)speed1*x)); //Motore Post SX
   set_pwm9_duty(speed);          //Motore Ant SX
   set_pwm8_duty((int16)((float)speed*x));  //Motore Ant DX
   set_pwm7_duty(speed);          //Motore Post DX
   lcd_gotoxy(1,4);
   printf(lcd_putc,"%f",x);
}
//Robot movimenti intermedi di smussatura cerchio
//Questi due movimenti sono gli intermedi tra indietro sinistra e indietro,
//è bastato regolare la speed dei motori che variavano in questo intervallo.
//Si nota infatti come la velocità dei motori ind-sx & av-dx passi da 0
//(robot_IndietroDX) a speed(robot_Indietro) quindi si regolano semplicemente 
//i pwm in questo intervallo:
//0 -> 1/3 speed -> 2/3 speed -> speed                                         
//con den=3
//num = 0 Indietro SX
//num = 1 intermedio più vicino a Indietro SX
//num = 2 intermedio più vicino a Indietro
//num = 3 Indietro

void robot_indSX_ind(int16 speed, float x, int1 rampa){
   //Rampa
   if(rampa){
      if(postMOV!=SUD)
         startChrono(CHRONO_MOV);
      postMOV=SUD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //
   output_j(MASXI|MADXI|MPSXI|MPDXI);  //Motori Indietro
   int16 speed1=(float)speed*1.25; 
   set_pwm10_duty((int16)((float)speed1*x));  //Motore Post SX
   set_pwm9_duty(speed);            //Motore Ant SX
   set_pwm8_duty((int16)((float)speed*x));    //Motore Ant DX
   set_pwm7_duty(speed);            //Motore Post DX      
}
//Intermedio tra Indietro SX e Trasverso SX
//con den=3
//num = 0 Indietro SX
//num = 1 intermedio più vicino a Indietro SX
//num = 2 intermedio più vicino a Trasverso SX
//num = 3 Trasverso SX

void robot_indSX_SX(int16 speed, float x, int1 rampa){
   //Rampa
   if(rampa){
      if(postMOV1!=EST)
         startChrono(CHRONO_MOV);
      postMOV=EST;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //
   output_j(MADXA | MPSXA| MASXI| MPDXI);  //Mov trasverso SX
   int16 speed1=(float)speed*1.25; 
   set_pwm10_duty((int16)((float)speed1*x));  //Motore Post SX
   set_pwm9_duty(speed);            //Motore Ant SX
   set_pwm8_duty((int16)((float)speed*x));    //Motore Ant DX
   set_pwm7_duty(speed);            //Motore Post DX   
}
//Intermedio tra Avanti SX e Trasverso SX
//con den=3
//num = 0 Avanti SX
//num = 1 intermedio più vicino a Avanti SX
//num = 2 intermedio più vicino a Trasverso SX
//num = 3 Trasverso SX

void robot_avSX_SX(int16 speed, float x, int1 rampa){
   //Rampa
   if(rampa){
      if(postMOV!=EST)
         startChrono(CHRONO_MOV);
      postMOV=EST;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //
   output_j(MADXA | MPSXA| MASXI| MPDXI);  //Mov trasverso SX
   int16 speed1=(float)speed*1.25; 
   set_pwm10_duty(speed1);       //Motore Post SX
   set_pwm9_duty((int16)((float)speed*x)); //Motore Ant SX
   set_pwm8_duty(speed);         //Motore Ant DX
   set_pwm7_duty((int16)((float)speed*x)); //Motore Post DX   
}
//Intermedio tra Avanti SX e Trasverso SX
//con den=3
//num = 0 Avanti SX
//num = 1 intermedio più vicino a Avanti SX
//num = 2 intermedio più vicino a Avanti
//num = 3 Avanti

void robot_avSX_av(int16 speed, float x, int1 rampa){
   postMOV1=0;
   //Rampa
   if(rampa){
      if(postMOV!=NORD)
         startChrono(CHRONO_MOV);
      postMOV=NORD;   
      c12=ElapsedTime(CHRONO_MOV)+SC12;
      if(c12>RT) c12=RT;
      speed=speed/RT*c12; 
   }
   //
   output_j(MASXA | MADXA | MPSXA | MPDXA);  //Motori avanti
   int16 speed1=(float)speed*1.25; 
   set_pwm10_duty(speed1);       //Motore Post SX
   set_pwm9_duty((int16)((float)speed*x));       //Motore Ant SX
   set_pwm8_duty(speed);         //Motore Ant DX
   set_pwm7_duty((int16)((float)speed*x));       //Motore Post DX   
}/*




/*
void Movimento_G(int16 gradi, int16 speed, int1 rampa){
   //lcd_putc("\f");
   float rap_f=(float)gradi/360*8;
   //lcd_gotoxy(1,1);
   //printf(lcd_putc,"%f",rap_f);
   int8 rap=(int8)rap_f;
   //lcd_gotoxy(10,1);
   //printf(lcd_putc,"%u",rap);
   int16 sottr=(int16)rap*45;
   //lcd_gotoxy(1,2);
   //printf(lcd_putc,"%lu",sottr);
   float x=(float)(gradi-sottr)/45;
   //lcd_gotoxy(1,3);
   //printf(lcd_putc,"%f",x);
   if(!(rap%2))   x=1-x;
   //lcd_gotoxy(1,4);
   //printf(lcd_putc,"%f",x);
   switch(rap){
      case 0: robot_avSX_av(speed,x,rampa);     break;
      case 1: robot_avSX_SX(speed,x,rampa);     break;
      case 2: robot_indSX_SX(speed,x,rampa);    break;
      case 3: robot_indSX_ind(speed,x,rampa);   break;
      case 4: robot_indDX_ind(speed,x,rampa);   break;
      case 5: robot_indDX_DX(speed,x,rampa);    break;
      case 6: robot_avDX_DX(speed,x,rampa);     break;
      case 7: robot_avDX_av(speed,x,rampa);     break;
   }
}*/
