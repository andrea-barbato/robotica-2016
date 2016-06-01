//======================= Add by na(C) il 03/02/2014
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

ROUTE ristretIFR(int8 pos){
   switch(pos){   
      Case p15:
      Case p0:
      Case p345:
         return(1);
         break;
      //Case 2:
      Case p330:
      Case p315:
      Case p300:
         return(2);
         break;
      Case p285:   
      Case p270:
         return(3);
         break;
      Case p240:   
      Case p210:
         return(4);
         break;
      Case p180:
         return(5);
         break;
      Case p150:   
      Case p120:
         return(6);
         break;
      Case p90:
      Case p75:
         return(7);
         break;
      Case p60:
      Case p45:
      Case p30:
         return(8);
         break;
   }
}

#define R   3
#define W   1
#define WH  2
#define BL  4

#define UP  1
#define LF  3
#define DW  5
#define RG  7

#define SO  70    //salto orizzontale
#define SV  50    //salto verticale

#define OR  11
#define AO  12

int8 vSpace[3][3];

void clearSpace(void){
   for(int8 i=0; i<9; i++){
      *(vSpace+i)=0;
   }
}

int8 wasd (int8 pos, int8 direzione){
   int1 f=0;
   switch(direzione){
      case UP:
         if(pos>2)
            return(pos-3);
         break;
      case DW:
         if(pos<6)
            return(pos+3);
         break;
      case LF:
         for(int8 i=0; i<9; i+=3)
            if(i==pos)
               f=1;
          if(!f)  return(pos-1);
         break;
      case RG:
         for(int8 j=2; j<9; j+=3)
            if(j==pos)
               f=1;
          if(!f)  return(pos+1);
         break;
   }
   return(9);
}

void mat(int8 z, int8 value){
   if((z>=0)&&(z<9))
      *(vSpace+z)=value;
}

void createRec(void){
   int8 w_f = robo.field.wall.first;
   int8 w_s = robo.field.wall.second;
   int8 wl_f = robo.field.wl.first;
   int8 wl_s = robo.field.wl.second;
   int8 ifr=ristretIFR(robo.perif.infrared.pos);
   int8 x[9]={9,1,0,3,6,7,8,5,2};
   
   clearSpace();
   
   *(vSpace+4)=R;    //piazza robot vSpace[1][1]=R
   
   mat(x[w_f],W);    //piazza wall
   mat(x[w_s],W);
   
   mat(x[ifr],BL);   //piazza ball
   
   mat(x[wl_f],WH);  //piazza white line
   mat(x[wl_s],WH);
}

void createCat(void){
   int8 w_f = robo.field.wall.first;
   int8 w_s = robo.field.wall.second;
   int8 wl_f = robo.field.wl.first;
   int8 wl_s = robo.field.wl.second;
   int8 ifr=ristretIFR(robo.perif.infrared.pos);
   int8 y[9]={9,7,8,5,2,1,0,3,6};
   
   clearSpace();
   
   mat(y[ifr],R);
   
   mat(wasd(y[ifr],w_f),W);
   mat(wasd(y[ifr],w_s),W);
   
   mat(wasd(y[ifr],wl_f),WH);
   mat(wasd(y[ifr],wl_s),WH);
   
   *(vSpace+4)=BL;
}

void createGTC(void){
   signed int16 us_n1 = robo.perif.usNord;
   signed int16 us_s1 = robo.perif.usSud;
   signed int16 us_o1 = robo.perif.usWest;
   signed int16 us_e1 = robo.perif.usEst;
   
   clearSpace();
   
   signed int16 orizz, vert;
   
   switch(robo.field.wl.one){
      case OVEST:
      case NORDOVEST:
      case SUDOVEST:
         orizz=us_o1/SO;
         break;
      case EST:
      case NORDEST:
      case SUDEST:
         orizz=2-(us_e1/SO);
         break;
      default:
         orizz=(us_o1-us_e1)/20+1;
         if(orizz>2) orizz=2;
         if(orizz<0) orizz=0;
         break;
   }
   switch(robo.field.wl.one){
      case NORD:
      case NORDOVEST:
      case NORDEST:
         vert=us_n1/SV;
         break;
      default:
         vert=2-(us_s1/SV);
         break;
   }
   if(vert<0) vert=0;
   if(vert>2) vert=2;
   mat((vert)*3+orizz,R);
}

int8 resolveRec(void){
   int8 x[10]={9,1,0,3,6,7,8,5,2,1};
   int8 i=ristretIFR(robo.perif.infrared.pos);
   if(i%2){    //Disparo = Palla in orizzontale o verticale rispetto al robot
      switch(i){
         case 1:                 //Avanti o dietro
         case 5:
            return(i);           //Vai Avanti o dietro
         case 3:                 //SX 
            if(*(vSpace+7)==0)   //Se dietro è libero
               return(i+1);      //vai IND-SX
            else                 //se no
               return(i);        //SX (Para)
         case 7:                 //DX
            if(*(vSpace+7)==0)   //Se dietro è libero
               return(i-1);      //Vai IND-DX
            else                 //se no
               return(i);        //Vai DX
      }
   }else{      //Paro = Palla in Diagonale rispetto al robot
      if(*(vSpace+x[i-2+NORD])==0){          //nord libero
         if(*(vSpace+x[i-2+OVEST])==0){      //ovest libero
            if(i-2+NORDOVEST>8) return(i-2+NORDOVEST-8);
            else return(i-2+NORDOVEST);
         }
         else{                               //ovest occupato
            if(i-2+NORD>8) return(i-2+NORD-8);
            else return(i-2+NORD);
         }
      }else{                                //nord occupato
         if(i-2+OVEST>8) return(i-2+OVEST-8);   //ovest
         else return(i-2+OVEST);                //ovest
      }  //i-2+NORD => NORD, OVEST, SUD, EST
   }     //i-2+OVEST=> OVEST, SUD, EST, NORD    con i=2 a i=8   
}
int8 resolveCatc(void){
   int8 y[9]={9,7,8,5,2,1,0,3,6};
   int8 i=ristretIFR(robo.perif.infrared.pos);
   switch(i){
      case NORD:
         return(NORD);
         
      case NORDOVEST:
         if(*(vSpace+wasd(y[i],LF))==0) 
            return(OR);
         else                 //a sinistra hai qualcosa fai il giro inverso
            return(AO);
      case OVEST:
         if(*(vSpace+wasd(y[i],DW))==0) 
            return(OR);
         else                 //se dietro hai qualcosa para
            return(OVEST);
      case SUDOVEST:
         if(*(vSpace+wasd(y[i],DW))==0) 
            return(OR);
         else                 //se dietro hai qualcosa fai il giro inverso
            return(AO);
            
      case NORDEST:
         if(*(vSpace+wasd(y[i],RG))==0) 
            return(AO);
         else                 //se a destra hai qualcosa fai giro inverso
            return(OR);
      case EST:
         if(*(vSpace+wasd(y[i],DW))==0) 
            return(AO);
         else                 //se dietro hai qualcosa para
            return(EST);
      case SUDEST:
         if(*(vSpace+wasd(y[i],DW))==0) 
            return(AO);
         else                 //se dietro hai qualcosa fai giro inverso
            return(OR);
            
      case SUD:
         if(*(vSpace+wasd(y[i],LF))==0) //se a sinistra è libero AntiOrario
            return(AO);
         else{
            if(*(vSpace+wasd(y[i],RG))==2) //se a destra c'è la WL fai AntiOrario
               return(AO);
            else
               return(OR);    //altrimenti fai Orario
         }
   }
}

int8 resolveGTC(void){
   int8 z[9]={NORDOVEST, NORD, NORDEST, OVEST, 9, EST, SUDOVEST, SUD, SUDEST};
   int8 rr=0;
   for(int8 i=0; i<9; i++)
      if(*(vSpace+i)==R)
         rr=z[i];
   switch(rr){
      case 9:
         return(0);
         
      case NORD:
      case NORDOVEST:
      case NORDEST:
         return(SUD);
         
      case OVEST:
         return(EST);
      case EST:
         return(OVEST);
         
      case SUD:
      case SUDOVEST:
      case SUDEST:
         return(NORD);
   }
}

void testRec(void){
   robo.field.wall.first=dataRx();
   robo.field.wall.second=dataRx();
   robo.field.wl.first=dataRx();
   robo.field.wl.second=dataRx();
   robo.perif.infrared.pos=dataRx();   
   
   createRec();

   for(int8 i=0; i<3; i++){
      for(int8 j=0; j<3; j++){
         printf("%u",vSpace[i][j]);    
      }
      printf("\r");
   }
   
   printf("%u ",resolveRec());
}

void testCatc(void){
   robo.field.wall.first=dataRx();
   robo.field.wall.second=dataRx();
   robo.field.wl.first=dataRx();
   robo.field.wl.second=dataRx();
   robo.perif.infrared.pos=dataRx();   
   
   createCat();

   for(int8 i=0; i<3; i++){
      for(int8 j=0; j<3; j++){
         printf("%u",vSpace[i][j]);    
      }
      printf("\r");
   }
   
   printf("%u ",resolveCatc());
}
void testGTC(void){
   robo.perif.usNord=dataRx();
   robo.perif.usSud=dataRx();
   robo.perif.usEst=dataRx();
   robo.perif.usWest=dataRx();
   robo.field.wl.one=dataRx();
   
   createGTC();
    
   for(int8 i=0; i<3; i++){
      for(int8 j=0; j<3; j++){
         printf("%u",vSpace[i][j]);    
      }
      printf("\r");
   }
   
   printf("%u ",resolveGTC());
}


