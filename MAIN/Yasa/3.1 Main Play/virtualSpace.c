/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: CardinalIFR                                                               
++ Description: Porta gli infrarossi in una scala 1-8 (divisione ogni 45°)
++ Author: Andrea Barbato                                                  
++ Parameters: robo.perif.infrared.pos                                                                        
++ Returned: robo.perif.infrared.ir                                                                       
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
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
         return(8);
         break;
      Case p285:   
      Case p270:
         return(7);
         break;
      Case p240:   
      Case p210:
         return(6);
         break;
      Case p180:
         return(5);
         break;
      Case p150:   
      Case p120:
         return(4);
         break;
      Case p90:
      Case p75:
         return(3);
         break;
      Case p60:
      Case p45:
      Case p30:
         return(2);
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
#define SV  40    //salto verticale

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

int8 modWL(int8 wl){
   switch(wl){
      case 1:  return(1);
      case 2:  return(5); 
      case 3:  return(7);
      case 4:  return(3);
   }
}

void createRec(void){
   int8 w_f = robo.field.wall.first;
   int8 w_s = robo.field.wall.second;
   int8 wl_f = modWL(robo.field.wl.first);
   int8 wl_s = modWL(robo.field.wl.second);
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
   int8 wl_f = modWL(robo.field.wl.first);
   int8 wl_s = modWL(robo.field.wl.second);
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
         orizz=(us_o1-us_e1)/25+1;
         if(orizz>2) orizz=2;
         if(orizz<0) orizz=0;
         lcd_gotoxy(15,2);
         printf
         (lcd_putc,"%ld  ",us_o1-us_e1);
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
            return(OVEST);  //OR
         else                 //a sinistra hai qualcosa fai il giro inverso
            return(OVEST);  //AO
      case OVEST:
         if(*(vSpace+wasd(y[i],DW))==0) 
            return(SUDOVEST);    //OR
         else                 //se dietro hai qualcosa para
            return(SUDOVEST);    //OVEST  
      case SUDOVEST:
         if(*(vSpace+wasd(y[i],DW))==0) 
            return(SUD);   //OR
         else                 //se dietro hai qualcosa fai il giro inverso
            return(SUD);   //AO
            
      case NORDEST:
         if(*(vSpace+wasd(y[i],RG))==0) 
            return(EST);   //AO
         else                 //se a destra hai qualcosa fai giro inverso
            return(EST);   //OR
      case EST:
         if(*(vSpace+wasd(y[i],DW))==0) 
            return(SUDEST);   //AO
         else                 //se dietro hai qualcosa para
            return(SUDEST);    //EST
      case SUDEST:
         if(*(vSpace+wasd(y[i],DW))==0) 
            return(SUD);   //AO
         else                 //se dietro hai qualcosa fai giro inverso
            return(SUD);   //OR
            
      case SUD:
         if(*(vSpace+wasd(y[i],LF))==0) //se a sinistra è libero AntiOrario
            return(OVEST);   //AO
         else{
            if(*(vSpace+wasd(y[i],RG))==2) //se a destra c'è la WL fai AntiOrario
               return(OVEST);    //AO
            else
               return(EST);    //altrimenti fai Orario //OR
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
        return(SUD);
      case NORDOVEST:
        return(SUDEST);
      case NORDEST:
         return(SUDOVEST);
         
      case OVEST:
         return(EST);
      case EST:
         return(OVEST);
         
      case SUD:
        return(NORD);
      case SUDOVEST:
        return(NORDOVEST);
      case SUDEST:
         return(NORDOVEST);
   }
}

void testRec(void){  
   
   createRec();
   lcd_gotoxy(1,1);
   for(int8 i=0; i<3; i++){
      for(int8 j=0; j<3; j++){
         printf(lcd_putc,"%u ",vSpace[i][j]);    
      }
      printf(lcd_putc,"\n");
   }
   RottaKP(resolveRec(),ACTION_SPEED);   
}

void testCatc(void){
   
   createCat();

   lcd_gotoxy(1,1);
   for(int8 i=0; i<3; i++){
      for(int8 j=0; j<3; j++){
         printf(lcd_putc,"%u ",vSpace[i][j]);    
      }
      printf(lcd_putc,"\n");
   }
   lcd_gotoxy(1,4);
   RottaKP(resolveCatc(),ACTION_SPEED);     
}

void testGTC(void){
   
   createGTC();
    
   lcd_gotoxy(1,1);
   for(int8 i=0; i<3; i++){
      for(int8 j=0; j<3; j++){
         printf(lcd_putc,"%u ",vSpace[i][j]);    
      }
      printf(lcd_putc,"\n");
   }
   lcd_gotoxy(1,4);
   RottaKP(resolveGTC(),ACTION_SPEED);       
}

void chooseState(void){  
   lcd_gotoxy(15,1);
   printf(lcd_putc,"%u",robo.perif.infrared.pos);
   if(robo.perif.infrared.pos!=0){                  //Palla giocabile
      if(robo.perif.infrared.near){                  //Palla vicina
         testCatc();
      }else{                     //Palla lontana
         testRec();
      }                       //
      
   }else{                     //Palla non giocabile
      testGTC();
   }                          //
}
