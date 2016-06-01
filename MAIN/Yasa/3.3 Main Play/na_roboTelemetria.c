/* ************************************************************************* */
/* na_roboTelemetria.c                                                       /*
/*                    Rilevamentro e invio (via RS232) dati telemetria robot */
/* v2.0 -> Infrarossi (Palla), Ultrasuoni, Bussola                           */
/* HW => Pic 18F87K22 10MHz su skeda Anxapic80 v3.11 PCB rev1.0              */
/* SW => CCS PCWHD Pic-C v5.020                                              */
/*                                         (C)na Monterotondo (Rm) - Mar '14 */
/* ************************************************************************* */

// ============================================================================
unsigned int8 RS232Tick=0;   //N.ro di interrupt Timer1 per inviare RS232
int1  RS232Send=FALSE;       //Flag abilita invio dati via RS232
// --- Sezione define e variabili per dati da inviare via RS232
//Array dati da inviare - Array con 24 elementi [0..23] di tipo char
//dataSend[elem0,elem1, elem2, ....., elem22, elem23]
//Elemento 0: start   //valore iniziale start stringa
//Elemento 1: CMPS-3  //Centinaia valore bussola 
//Elemento 2: CMPS-2   //Decine valore bussola
//Elemento 3: CMPS-1   //Unità valore bussola
//Elemento 4: IFRP-2   //Decine valore posizione IFR
//Elemento 5: IFRP-1   //Unità valore posizione IFR
//Elemento 6: IFRV-3   //Centinaia valore sensore IFR
//Elemento 7: IFRV-2   //Decine valore sensore IFR
//Elemento 8: IFRV-1   //Unità valore sensore IFR
//Elemento 9: US04-3   //Centinaia valore sensore US04
//Elemento 10: US04-2   //Decine valore sensore US04
//Elemento 11: US04-1   //Unità valore sensore US04
//Elemento 12: US03-3   //Centinaia valore sensore US03
//Elemento 13: US03-2   //Decine valore sensore US03
//Elemento 14: US03-1   //Unità valore sensore US03
//Elemento 15: US02-3   //Centinaia valore sensore US02
//Elemento 16: US02-2   //Decine valore sensore US02
//Elemento 17: US02-1   //Unità valore sensore US02
//Elemento 18: US01-3   //Centinaia valore sensore US01
//Elemento 19: US01-2   //Decine valore sensore US01
//Elemento 20: US01-1   //Unità valore sensore US01
//Elemento 21: stop     //valore finale riconoscimento stringa
//Elemento 22: delimit  //valore delimitazione stringhe successive
//Elemento 23: valore fine stringa
char dataSend[24]; //dataSend[elem0,elem1, elem2, ....., elem22, elem23]
//char start='S', delimit=' ', stop='S';
//char delimit=' ', stop='S'; 
int8 cfr1,cfr2,cfr3;  //Valori da inserire nella stringa da inviare
/* ************************************************************************* */
/* ---------------------------------------- Sezione functions personalizzate */
/* ************************************************************************* */

/* ************************************************************************* */
/* --- Invio la stringa opportunamente creata                                */
/* author: na                                                                */
/* parametri: void                                                           */
/* return: void                                                              */
/* ************************************************************************* */
void sendString() {
  printf("%s",dataSend); //Invia la stringa opportuna
}
/* ************************************************************************* */
/* --- Crea tre (o due) distinte cifre, centinaia, decine, unità (o decine,  */
/* --- unità) dal valore ricevuto come parametro                             */
/* author: na                                                                */
/* parametri: char, int8                                                     */
/* return: void                                                              */
/* ************************************************************************* */
void makeCifra(int8 tipo, int8 val)  {
  if(tipo)  {
// --- Suddivido val in tre bytes
    if(val>99) {
      cfr3=val/100;  //Il valore della divisione - Centinaia
      val=val%100;   //Il resto della divisione
    } else  cfr3=0;
    if(val>9)   {
      cfr2=val/10;   //Il valore della divisione - Decine
      val=val%10;    //Il resto della divisione
    } else cfr2=0;
    if(val>0)   {
      cfr1=val;      //Il resto della divisione - Le unità
    } else cfr1=0;
  } else  {
    cfr3=0;
// --- Suddivido val in due bytes
    if(val>9)   {    
      cfr2=val/10;   //Il valore della divisione - Decine
      val=val%10;    //Il resto della divisione
    } else cfr2=0;
    if(val>0)   {
      cfr1=val;      //Il resto della divisione - Le unità
    } else cfr1=0; 
  }
}
// ============ Stringa da inviare - Array con struttura definita =============
//Array dati da inviare - Array con 24 elementi [0..23] di tipo char
//dataSend[elem0,elem1, elem2, ....., elem22, elem23]
//Elemento 0: start   //valore iniziale start stringa
//Elemento 1: CMPS-3  //Centinaia valore bussola 
//Elemento 2: CMPS-2   //Decine valore bussola
//Elemento 3: CMPS-1   //Unità valore bussola
//Elemento 4: IFRP-2   //Decine valore posizione IFR
//Elemento 5: IFRP-1   //Unità valore posizione IFR
//Elemento 6: IFRV-3   //Centinaia valore sensore IFR
//Elemento 7: IFRV-2   //Decine valore sensore IFR
//Elemento 8: IFRV-1   //Unità valore sensore IFR
//Elemento 9: US04-3   //Centinaia valore sensore US04
//Elemento 10: US04-2   //Decine valore sensore US04
//Elemento 11: US04-1   //Unità valore sensore US04
//Elemento 12: US03-3   //Centinaia valore sensore US03
//Elemento 13: US03-2   //Decine valore sensore US03
//Elemento 14: US03-1   //Unità valore sensore US03
//Elemento 15: US02-3   //Centinaia valore sensore US02
//Elemento 16: US02-2   //Decine valore sensore US02
//Elemento 17: US02-1   //Unità valore sensore US02
//Elemento 18: US01-3   //Centinaia valore sensore US01
//Elemento 19: US01-2   //Decine valore sensore US01
//Elemento 20: US01-1   //Unità valore sensore US01
//Elemento 21: stop     //valore finale riconoscimento stringa
//Elemento 22: delimit  //valore delimitazione stringhe successive
//Elemento 23: valore fine stringa
/* ************************************************************************* */
/* --- Crea la stringa da inviare via RS232 dal valore numerico rilevato     */
/* author: na                                                                */
/* parametri: int8, int8 (Posizione del dato e valore inserire nella stringa)*/
/* return: void                                                              */
/* ************************************************************************* */
void makeString(int8 posDato, int8 valore)  {
//  int8 val=0; //Contiene in valore da scomporre in cifre)
  switch(posDato) {
//Valore dato bussola
    case 1: makeCifra(1, valore); //Scompongo valore in singole cifre
    //Aggiorno la stringa da inviare
            dataSend[3]=cfr1+48;  //Centinaia dato bussola
            dataSend[2]=cfr2+48;  //Decine dato bussola
            dataSend[1]=cfr3+48;  //Unità dato bussola
            break;
//Valore dato posizione infrarossi
    case 2: makeCifra(0, valore); //Scompongo valore in singole cifre
    //Aggiorno la stringa da inviare
            dataSend[5]=cfr1+48;  //Decine dato
            dataSend[4]=cfr2+48;  //Unità dato
            break;
//Valore dato sensore infrarossi
    case 3: makeCifra(1, valore); //Scompongo valore in singole cifre
    //Aggiorno la stringa da inviare
            dataSend[8]=cfr1+48;  //Centinaia dato
            dataSend[7]=cfr2+48;  //Decine dato
            dataSend[6]=cfr3+48;  //Unità dato
            break;
//Valore dato sensore ultrasuoni 4
    case 4: makeCifra(1, valore); //Scompongo valore in singole cifre
    //Aggiorno la stringa da inviare
            dataSend[11]=cfr1+48;  //Centinaia dato
            dataSend[10]=cfr2+48;  //Decine dato
            dataSend[9]=cfr3+48;   //Unità dato
            break; 
//Valore dato sensore ultrasuoni 3
    case 5: makeCifra(1, valore); //Scompongo valore in singole cifre
    //Aggiorno la stringa da inviare
            dataSend[14]=cfr1+48;  //Centinaia dato
            dataSend[13]=cfr2+48;  //Decine dato
            dataSend[12]=cfr3+48;   //Unità dato
            break; 
//Valore dato sensore ultrasuoni 2
    case 6: makeCifra(1, valore); //Scompongo valore in singole cifre
    //Aggiorno la stringa da inviare
            dataSend[17]=cfr1+48;  //Centinaia dato
            dataSend[16]=cfr2+48;  //Decine dato
            dataSend[15]=cfr3+48;   //Unità dato
            break;
//Valore dato sensore ultrasuoni 1
    case 7: makeCifra(1, valore); //Scompongo valore in singole cifre
    //Aggiorno la stringa da inviare
            dataSend[20]=cfr1+48;  //Centinaia dato
            dataSend[19]=cfr2+48;  //Decine dato
            dataSend[18]=cfr3+48;   //Unità dato
            break;
//Completo e invio la stringa
//    case 8: dataSend[0]=start;      //Carattere per riconoscimento
    case 8: dataSend[0]='S';      //Carattere per riconoscimento
            dataSend[21]='S';      //Carattere per riconoscimento
            dataSend[22]=' ';   //Carattere delimitatore
            dataSend[23]='\0';      //Carattere null -> fine stringa
            sendString();           //Invio la stringa definita
            break; 
    default: break;        
  }
  delay_ms(1);
}


void RS232MakeSend(void)   { 
//Scompone valori da inviare in caratteri e aggiorna la stringa, da inviare, 
//nella posizione opportuna
//1. Ultrasuoni
   makeString(7,robo.perif.usNord.data);
   makeString(6,robo.perif.usSud.data);
   makeString(5,robo.perif.usEst.data);
   makeString(4,robo.perif.usWest.data);
//2. Compass
   makeString(1,robo.perif.Compass.data);
//3. IFR Pos
   makeString(2,robo.perif.infrared.pos);
//4. IFR Distanza palla
   makeString(3,robo.perif.infrared.dist);
//Completo la stringa e invio
   makeString(8,10);
}

//=============================================================================
//                            TELEMETRIA  
//=============================================================================
/*
void showTelemetri(void){
   RS232Tick++;
   if(RS232Tick > 9) {   //Sono passati 500 ms circa?
      RS232Tick=0;
      RS232Send=TRUE;       //Abilita invio dati via RS232
   }
}

void showTelemetriM(void){
   if(RS232Send) {
      RS232Send=FALSE;  //Per successivo invio
                        //Componi e invia la stringa seriale
      RS232MakeSend();
   }  
}
*/

