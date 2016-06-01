/*                ---HANDLING OF ARRAY & MATRIX---
                   --   since November 2014    --
                    -   by bb_AndreaBarbato    -                             */

#define A   0     //Ascending (ita: Crescente)
#define D   1     //Descending (ita: Decrescente)
#define H   0     //Higher (ita: Maggiore)
#define LL   1     //Lower (ita: Minore)

/*Le funzioni seguenti sono in grado di manipolare e analizzare un array, 
queste sono scritte tramite l'aritmetica dei puntatori, invece della classica
macro delle parentesi quadre(array[x]). Così da poter utilizzare anche le 
matrici intere inviate come array, sfruttando i medesimi algoritmi.
Inoltre ciascuna funzione si dividerà in 3 formati: int8, float e int16.
Per comodità ora elencherò solamente le funzioni nel formato int8:

1  stampArray_int8();      StampaRS232 l'Array.
   
2  copyArray_int8();       Copia l'Array in un altro array.
   
3  orderArray_int8();      Ordina l'Array in ordine crescente o decrescente.
   
4  medianArray_int8();     Trova il valore mediano dell'Array.
   
5  medianArrayPLUS_int8(); Salva una serie di valori mediani su un altro array.
   
6  hlArray_int8();         Trova il maggiore e il minore di un Array e ne 
                           restituisce la posizione iesima.
7  partArray_int8();       Copia una parte di un Array in un secondo array.
   
8  mediumArray_int8();     Trova il valore medio dell'Array.
   
9  coefArray_int8();       Moltiplica i valori di un Array per quelli corris-
                           pondenti in i di un altro array.
10 orderArrayPLUS_int8();  Ordina l'Array in ordine cresc o decresc salvando
                           anche la posizione i iniziale in un altro array.
11 inverterArray_int8();   Inverte i valori in un Array.                     */
///////////////////////////////////////////////////////////////////////////////
/* stampArray_int8(); stampArray_float(); stampArray_int16();
   FOR(size)(analisi)
   
   (ita) Invia alla RS232 l'array.
   input: *array_s = puntatore dell'array da ordinare.
          size = grandezza dell'array da ordinare.                           */
/*
void stampArray_int8(int8* array_s, int16 size){
   for(int8 i=0; i<size; i++)
      printf("%u ",*(array_s+i));
}
void stampArray_int16(int16* array_s, int16 size){
   for(int8 i=0; i<size; i++)
      printf("%lu ",*(array_s+i));
}
void stampArray_float(float* array_s, int16 size){
   for(int8 i=0; i<size; i++)
      printf("%f ",*(array_s+i));
}
*/
///////////////////////////////////////////////////////////////////////////////
/* copyArray_int8(); copyArray_float(); copyArray_int16();
   FOR(size)(analisi)   
   (ita) Copia un array in un altro array.
   input: *arr_1 = puntatore dell'array da copiare.
          *arr_c = puntatore dell'array copiato.
          size   = dimensione dell'array copiato.                            */
void copyArray_int8(int8* arr_1, int8* arr_c, int16 size){
   for(int16 i=0; i<size; i++){
      *(arr_c+i)=*(arr_1+i);
   }
}
void copyArray_float(float* arr_1, float* arr_c, int16 size){
   for(int16 i=0; i<size; i++){
      *(arr_c+i)=*(arr_1+i);
   }
}
void copyArray_int16(int16* arr_1, int16* arr_c, int16 size){
   for(int16 i=0; i<size; i++){
      *(arr_c+i)=*(arr_1+i);
   }
}
///////////////////////////////////////////////////////////////////////////////
/* orderArray_int8(); orderArray_int16(); orderArray_float();
   FOR(size^2)(manipolazione) 
   (ita)  Ordina un array in ordine crescente o decrescente.
   input: *array = puntatore dell'array da ordinare.
          size = grandezza dell'array da ordinare.
          type = selettore del tipo di ordinamento(0=Crescente, 1=Decrescente).
          (Si può utilizzare altrimenti, rispettivamente, le lettere A o D per 
          la selezione del tipo).                                            */
void orderArray_int8(int8* array, int16 size, int1 type){
   int8 temp;
   for(int16 i=0; i<(size-1); i++){
      for(int16 j=0; j<(size-1); j++){
         if(type){                     //Descending
            if(*(array+j)<*(array+j+1)){
               temp=*(array+j+1);
               *(array+j+1)=*(array+j);
               *(array+j)=temp;
            }
         }else{                        //Ascending
            if(*(array+j)>*(array+j+1)){
               temp=*(array+j+1);
               *(array+j+1)=*(array+j);
               *(array+j)=temp;
            }
         }
      }
   }
}
void orderArray_float(float* array, int16 size, int1 type){
   float temp;
   for(int16 i=0; i<(size-1); i++){
      for(int16 j=0; j<(size-1); j++){
         if(type){                     //Descending
            if(*(array+j)<*(array+j+1)){
               temp=*(array+j+1);
               *(array+j+1)=*(array+j);
               *(array+j)=temp;
            }
         }else{                        //Ascending
            if(*(array+j)>*(array+j+1)){
               temp=*(array+j+1);
               *(array+j+1)=*(array+j);
               *(array+j)=temp;
            }
         }
      }
   }
}
void orderArray_int16(int16* array, int16 size, int1 type){
   int16 temp;
   for(int16 i=0; i<(size-1); i++){
      for(int16 j=0; j<(size-1); j++){
         if(type){                     //Descending
            if(*(array+j)<*(array+j+1)){
               temp=*(array+j+1);
               *(array+j+1)=*(array+j);
               *(array+j)=temp;
            }
         }else{                        //Ascending
            if(*(array+j)>*(array+j+1)){
               temp=*(array+j+1);
               *(array+j+1)=*(array+j);
               *(array+j)=temp;
            }
         }
      }
   }
}
////////////////////////////////////////////////////////////////////////////^OK
/* medianArray_int8(); medianArray_float(); medianArray_int16();
   FOR(size)(analisi)[all'interno però c'è l'orderArray]
   (ita) Trova il valore mediano dell'array(se la grandezza dell'array è para
   il valore restituito sarà la media tra i due valori mediani).
   input: *array = puntatore dell'array da ordinare.
          size = grandezza dell'array da ordinare.          
   output: valore mediano(se la grandezza dell'array è para il valore 
   restituito sarà la media tra i due valori mediani.                        */
int8 medianArray_int8(int8* arr_1, int16 size_1){
   orderArray_int8(arr_1, size_1, A);  
   int16 pos=size_1>>1;
   if(size_1%2==0){                          //Array paro
      return((*(arr_1+pos)+*(arr_1+pos-1))>>1);
   }else{
      return(*(arr_1+pos));
   }
}
int16 medianArray_int16(int16* arr_1, int16 size_1){
   orderArray_int16(arr_1, size_1, A);
   int16 pos=size_1>>1;
   if(size_1%2==0){                          //Array paro
      return((*(arr_1+pos)+*(arr_1+pos-1))>>1);
   }else{
      return(*(arr_1+pos));
   }
}
float medianArray_float(float* arr_1, int16 size_1){
   orderArray_float(arr_1, size_1, A);
   int16 pos=size_1>>1;
   if(size_1%2==0){                          //Array paro
      return((*(arr_1+pos)+*(arr_1+pos-1))/2);
   }else{
      return(*(arr_1+pos));
   }
}
////////////////////////////////////////////////////////////////////////////^OK
/* medianArrayPLUS_int8(); medianArrayPLUS_float(); medianArrayPLUS_int16();
   FOR(1size)(analisi) 
   (ita) Trova i valori mediani, il numero dei valori mediani è definito dalla
   variabile 'howMany'.
   input: *rAr    = puntatore dell'array che salverà i valori mediani.
          *arr_1  = puntatore dell'array principale.
          size    = dimensione dell'array principale.
          howMany = dimensione dell'array che salverà i valori mediani.      */
void medianArrayPLUS_int8(int8* rAr, int8* arr_1, int16 size_1, int16 howMany){    
   orderArray_int8(arr_1, size_1, A);
   int16 pos=(size_1>>1)-(howMany>>1);
   int8 j=0;
   for(int16 i=pos; i<(howMany+pos); i++){
      *(rAr+j)=*(arr_1+i);
      j++;
   }
}
void medianArrayPLUS_float(float* rAr,float* arr_1,int16 size_1,int16 howMany){    
   orderArray_float(arr_1, size_1, A);
   int16 pos=(size_1>>1)-(howMany>>1);
   int8 j=0;
   for(int16 i=pos; i<(howMany+pos); i++){
      *(rAr+j)=*(arr_1+i);
      j++;
   }
}
void medianArrayPLUS_int16(int16* rAr,int16* arr_1,int16 size_1,int16 howMany){    
   orderArray_int16(arr_1, size_1, A);
   int16 pos=(size_1>>1)-(howMany>>1);
   int8 j=0;
   for(int16 i=pos; i<(howMany+pos); i++){
      *(rAr+j)=*(arr_1+i);
      j++;
   }
}
////////////////////////////////////////////////////////////////////////////^OK
/* hlArray_int8(); hlArray_float(); hlArray_int16();
   FOR(1size-1)o(1size)(analisi)
   (ita) Trova il valore massimo o minimo dell'array, e la posizione iesima
   nell'array.
   input: *arr_1 = puntatore all'array. 
          size_1 = dimensione array.
          *pos   = posizione iesima del valore return
          mm     = flag per scegliere se il return sia il valore maggiore(H) o
                   minore(L).  
   output: valore maggiore o minore dell'array.                              */
int8 hlArray_int8(int8* arr_1, int16 size_1, int16* pos, int1 mm){
   *pos=size_1-1;
   int8 temp=*(arr_1+*pos);
   int16 i;
   switch(mm){
      case H: 
         for(i=0; i<size_1-1; i++){
            if(*(arr_1+i)>temp){
               temp=*(arr_1+i);
               *pos=i;
            }
         } 
         break;
      case LL: 
         for(i=0; i<size_1-1; i++){
            if(arr_1[i]<temp){
               temp=arr_1[i];
               *pos=i;
            }
         } break;
   }
   return(temp);
}
float hlArray_float(float* arr_1, int16 size_1, int16* pos, int1 mm){
   *pos=size_1-1;
   int8 temp=*(arr_1+*pos);
   int16 i;
   switch(mm){
      case H: 
         for(i=0; i<size_1-1; i++){
            if(*(arr_1+i)>temp){
               temp=*(arr_1+i);
               *pos=i;
            }
         } 
         break;
      case LL: 
         for(i=0; i<size_1-1; i++){
            if(arr_1[i]<temp){
               temp=arr_1[i];
               *pos=i;
            }
         } break;
   }
   return(temp);
}
int16 hlArray_int16(int16* arr_1, int16 size_1, int16* pos, int1 mm){
   *pos=size_1-1;
   int8 temp=*(arr_1+*pos);
   int16 i;
   switch(mm){
      case H: 
         for(i=0; i<size_1-1; i++){
            if(*(arr_1+i)>temp){
               temp=*(arr_1+i);
               *pos=i;
            }
         } 
         break;
      case LL: 
         for(i=0; i<size_1-1; i++){
            if(arr_1[i]<temp){
               temp=arr_1[i];
               *pos=i;
            }
         } break;
   }
   return(temp);
}
///////////////////////////////////////////////////////////////////////////////
/* partArray_int8(); partArray_float(); partArray_int16();
   //Vincoli: For(1size)(analisi)[arr_p] 
   (ita) Copia una parte di un array su di un altro.
   input: *arr_1  = puntatore all'array principale
          *arr_p  = puntatore su cui copiare la parte dell'array principale.
          startI  = indice di inizio della copia dell'array principale.
          howMany = lunghezza della parte da copiare.                        */
void partArray_int8(int8* arr_1, int8* arr_p, int16 startI, int16 howMany){
   copyArray_int8(arr_1+startI, arr_p, howMany);
}
void partArray_float(float* arr_1, float* arr_p, int16 startI, int16 howMany){
   copyArray_float(arr_1+startI, arr_p, howMany);
}
void partArray_int16(int16* arr_1, int16* arr_p, int16 startI, int16 howMany){
   copyArray_int16(arr_1+startI, arr_p, howMany);
}
///////////////////////////////////////////////////////////////////////////////
/* mediumArray_int8(); mediumArray_float(); mediumArray_int16();
   FOR(1size)(analisi)  
   
   (ita) Trova il valore medio dell'array inviato.
   input: *array = puntatore all'array.
          size   = dimensione dell'array.          
   output: valore medio dell'array.                                          */
int8 mediumArray_int8(int8* array, int16 size){
   int32 temp=0;
   for(int16 i=0; i<size; i++)
      temp=temp+*(array+i);      
   return(temp/size);
}
float mediumArray_float(float* array, int16 size){
   float temp=0;
   for(int16 i=0; i<size; i++)
      temp=temp+*(array+i);      
   return(temp/size);
}
int16 mediumArray_int16(int16* array, int16 size){
   int32 temp=0;
   for(int16 i=0; i<size; i++)
      temp=temp+*(array+i);      
   return(temp/size);
}
///////////////////////////////////////////////////////////////////////////////
/*Protocollo Run, l'utilizzo di questo protocollo darà la possibilità di 
diminuire notevolmente la complessità dell'algoritmo, utilizzando un solo FOR
per diverse azioni. Esempio: Per eseguire una media e sapere il maggiore di
un array, si necessiterà di due for della grandezza size(array[size]). Con 
questo protocollo si utilizzerà un solo For per entrambi, dimezzando, in questo
caso, la complessità dell'algoritmo.
Per questo definiremo le funzioni con dei vincoli:
FOR(size)(tipo di scansione)
Size sarà la complessità dell'algoritmo, 2 for uguali concatenati saranno 
il corrispondente di 2size, mentre un solo for sarà size, due for annidati
saranno definiti invece con size^2.
Il tipo di scansione invece definisce l'andamento degli indirizzi dell'array
la tipologia Analisi, significherà che gli indirizzi servono e rimangono 
statici, per eseguire tale funzione. Manipolazione invece significherà che
gli indirizzi varieranno nel corso della funzione.
Questi criteri ci aiuteranno a definire quelle funzioni che possono convivere 
in un unico For senza danneggiarsi a vicenda.
Per esempio: ponendo nello stesso For la funzione di "ordinamento di un array"
con la "media"(anche se riuscissimo a far fronte alla differenza di size)
uniremmo due tipologie di for differenti, la "media" infatti richiede una i
statica, l'ordinamento invece sposta i valori nell'array, potremmo quindi 
incontrare due volte il valore appena spostatosi rovinando la media.
Questo si potrebbe risolvere con un artificio da generare nelle singole 
funzioni di manipolazione.
Per inserire queste funzioni in un solo For dovranno essere moddate quelle
originali, saranno queste contrassegnate con la lettera 'R' ad inizio 
funzione.                                                                    */
///////////////////////////////////////////////////////////////////////////////
/* coefArray_int8(); coefArray_float(); coefArray_int16();
   FOR(size)(manipolazione)
   (ita) Modifica l'array inviato tramite un secondo array di coeficente, che 
   moltiplicherà i propri valori per la corrispondente posizione iesima:
   array[0]=array[0]*coef[0];
   input: *array = puntatore dell'array principale.
          *coef  = puntatore dell'array di coeficente.
          size   = dimensione degli array.                                   */
void coefArray_int8(int8* array, int8* coef, int16 size){
   for(int16 i=0; i<size; i++)
      *(array+i)*=*(coef+i);
}
void coefArray_float(float* array, float* coef, int16 size){
   for(int16 i=0; i<size; i++)
      *(array+i)*=*(coef+i);
}
void coefArray_int16(int16* array, int16* coef, int16 size){
   for(int16 i=0; i<size; i++)
      *(array+i)*=*(coef+i);
}
///////////////////////////////////////////////////////////////////////////////
/* orderArrayPLUS_int8(); orderArrayPLUS_float(); orderArrayPLUS_int16();
   FOR(size^2)(manipolazione)
   (ita) Ordina l'array in senso crescente(A) o decrescente(D) e con un array 
   di supporto salva la posizione iniziale dei valori nell'array.
   input: *array = puntatore all'array da ordinare.
          *ind   = puntatore all'array di supporto.
          size   = dimensione dell'array.
          type   = tipo di ordinamento: crescente(A), decrescente(D).        */
void orderArrayPLUS_int8(int8* array, int16* ind, int16 size, int1 type){
   for(int16 i=0; i<size; i++)
      *(ind+i)=i;
   size--;
   int8 temp; 
   int16 tempI;
   for(i=0; i<size; i++){
      for(int16 j=0; j<size; j++){
         if(!type){                        //Ascending
            if(*(array+j)>*(array+j+1)){
               temp=*(array+j+1);
               tempI=*(ind+j+1);
               *(array+j+1)=*(array+j);
               *(ind+j+1)=*(ind+j);
               *(array+j)=temp;
               *(ind+j)=tempI;
            }
         }else{                        //Descending
            if(*(array+j)<*(array+j+1)){
               temp=*(array+j+1);
               tempI=*(ind+j+1);
               *(array+j+1)=*(array+j);
               *(ind+j+1)=*(ind+j);
               *(array+j)=temp;
               *(ind+j)=tempI;
            }
         }
      }
   }
}
void orderArrayPLUS_float(float* array, int16* ind, int16 size, int1 type){
   for(int16 i=0; i<size; i++)
      *(ind+i)=i;
   size--;
   float temp; 
   int16 tempI;
   for(i=0; i<size; i++){
      for(int16 j=0; j<size; j++){
         if(!type){                        //Ascending
            if(*(array+j)>*(array+j+1)){
               temp=*(array+j+1);
               tempI=*(ind+j+1);
               *(array+j+1)=*(array+j);
               *(ind+j+1)=*(ind+j);
               *(array+j)=temp;
               *(ind+j)=tempI;
            }
         }else{                        //Descending
            if(*(array+j)<*(array+j+1)){
               temp=*(array+j+1);
               tempI=*(ind+j+1);
               *(array+j+1)=*(array+j);
               *(ind+j+1)=*(ind+j);
               *(array+j)=temp;
               *(ind+j)=tempI;
            }
         }
      }
   }
}
void orderArrayPLUS_int16(int16* array, int16* ind, int16 size, int1 type){
   for(int16 i=0; i<size; i++)
      *(ind+i)=i;
   size--;
   int16 temp; 
   int16 tempI;
   for(i=0; i<size; i++){
      for(int16 j=0; j<size; j++){
         if(!type){                        //Ascending
            if(*(array+j)>*(array+j+1)){
               temp=*(array+j+1);
               tempI=*(ind+j+1);
               *(array+j+1)=*(array+j);
               *(ind+j+1)=*(ind+j);
               *(array+j)=temp;
               *(ind+j)=tempI;
            }
         }else{                        //Descending
            if(*(array+j)<*(array+j+1)){
               temp=*(array+j+1);
               tempI=*(ind+j+1);
               *(array+j+1)=*(array+j);
               *(ind+j+1)=*(ind+j);
               *(array+j)=temp;
               *(ind+j)=tempI;
            }
         }
      }
   }
}
///////////////////////////////////////////////////////////////////////////////
/* inverterArray_int16(); inverterArray_float(); inverterArray_int16();
   FOR(size/2)(manipolazione)
   (ita) Inverte i valori nell'array (array[0]->array[size-1])
   input: *array = puntatore all'array.
          size   = dimensione dell'array.                                    */
void inverterArray_int8(int8* array, int16 size){
   int8 temp;
   for(int8 i=0; i<size>>1; i++){
      temp=*(array+i);
      *(array+i)=*(array+size-i-1);
      *(array+size-i-1)=temp;
   }
}
void inverterArray_float(float* array, int16 size){
   float temp;
   for(int8 i=0; i<size>>1; i++){
      temp=*(array+i);
      *(array+i)=*(array+size-i-1);
      *(array+size-i-1)=temp;
   }
}
void inverterArray_int16(int16* array, int16 size){
   int16 temp;
   for(int8 i=0; i<size>>1; i++){
      temp=*(array+i);
      *(array+i)=*(array+size-i-1);
      *(array+size-i-1)=temp;
   }
}
///////////////////////////////////////////////////////////////////////////////
/*Le seguenti funzioni invece manipolano o analizzano una matrice, nei casi in
cui non è utilizzata come blocco intero, scomponendo quindi le righe formando
Yarray. Anche queste utilizzano l'artmetica dei puntatori per spostarsi nella
matrice, e anche queste si dividono in 3 formati: int8 float int16  

12   stampDatAr_int8();       stampaRS232 la DataArray nella sua forma.

13   copyDatAr_int8();        Copia una DataArray in un altra DataArray (eliminabile?)
   
14   orderDatAr_int8();       Ordina una DataArray
   
15   medianDatAr_int8();      Trova i valori mediani 
   
16   medianDatArPLUS_int8();  Trova una serie di valori mediani.
   
   ..loading..                                                               */ 
 //////////////////////////////////////////////////////////////////////////////
/* stampDatAr_int8(); stampDatAr_int8(); stampDatAr_int8();
   FOR(sizeY)(sizeX)(Analisi)
   (ita) invia alla RS232 tramite il printf la DatAr, presenta un \r per ogni
   riga.
   input: *matrix = puntatore della matrice.
          sizeY   = dimensione asse Y della matrice.
          sizeX   = dimensione asse X della matrice.                         */
/*
void stampDatAr_int8(int8* matrix, int16 sizeY, int16 sizeX){
   for(int16 y=0; y<sizeX*sizeY; y+=sizeX){
      stampArray_int8(matrix+y, sizeX);
      printf("\r");
   }
}
void stampDatAr_float(float* matrix, int16 sizeY, int16 sizeX){
   for(int16 y=0; y<sizeX*sizeY; y+=sizeX){
      stampArray_float(matrix+y, sizeX);
      printf("\r");
   }
}
void stampDatAr_int16(int16* matrix, int16 sizeY, int16 sizeX){
   for(int16 y=0; y<sizeX*sizeY; y+=sizeX){
      stampArray_int16(matrix+y, sizeX);
      printf("\r");
   }
}
*/
///////////////////////////////////////////////////////////////////////////////
/* copyDatAr_int8(); copyDatAr_float(); copyDatAr_int16();
   FOR(sizeY)(sizeX)(Analisi)
   (ita) Copia la DatAr in un'altra DatAr.
   input: *matrix   = puntatore alla matrice(DatAr) da copiare.
          *matrix_c = puntatore alla matrice(DatAr) in cui verrà copiata la 
                      matrice principale.
          sizeY     = dimensione Y della matrice.
          sizeX     = dimensione X della matrice.                            */
void copyDatAr_int8(int8* matrix, int8* matrix_c, int16 sizeY, int16 sizeX){
   for(int16 y=0; y<sizeX*sizeY; y+=sizeX)
      copyArray_int8(matrix+y, matrix_c+y, sizeX);
}
void copyDatAr_float(float* matrix, float* matrix_c, int16 sizeY,int16 sizeX){
   for(int16 y=0; y<sizeX*sizeY; y+=sizeX)
      copyArray_float(matrix+y, matrix_c+y, sizeX);
}
void copyDatAr_int16(int16* matrix, int16* matrix_c, int16 sizeY,int16 sizeX){
   for(int16 y=0; y<sizeX*sizeY; y+=sizeX)
      copyArray_int16(matrix+y, matrix_c+y, sizeX);
}
///////////////////////////////////////////////////////////////////////////////
/* orderDatAr_int8(); orderDatAr_float(); orderDatAr_int16();
   FOR(sizeX^2*sizeY)(Manipolazione)
   (ita) ordina una DatAr in ordine crescente(A) o decrescente(D).
   input: *matrix = puntatore della matrice(DatAr).
          sizeY   = dimensione Y della matrice.
          sizeX   = dimensione X della matrice.
          type_1  = flag di selezione del tipo di ordinamento(Crescente=A 
                    Decrescente=D).                                          */
void orderDatAr_int8(int8* matrix, int16 sizeY, int16 sizeX, int1 type_1){
   for(int16 y=0; y<sizeY*sizeX; y+=sizeX)
      orderArray_int8(matrix+y,sizeX,type_1);
}
void orderDatAr_float(float* matrix, int16 sizeY, int16 sizeX, int1 type_1){
   for(int16 y=0; y<sizeX*sizeY; y+=sizeX)
      orderArray_float(matrix+y,sizeX,type_1);
}
void orderDatAr_int16(int16* matrix, int16 sizeY, int16 sizeX, int1 type_1){
   for(int16 y=0; y<sizeX*sizeY; y+=sizeX)
      orderArray_int16(matrix+y,sizeX,type_1);
}
///////////////////////////////////////////////////////////////////////////////
/* medianDatAr_int8(); medianDatAr_float(); medianDatAr_int16();
   FOR(sizeY*sizeX)(Analisi)
   (ita) Trova i valori mediani di una DatAr e li salva in un array(returnM). 
   input: *returnM = puntatore all'array che conterrà i valori mediani di ogni
          singola riga.
          *matrix  = puntatore alla DatAr da analizzare.
          sizeY    = dimensione Y della DatAr.
          sizeX    = dimensione X della DatAr.                               */
void medianDatAr_int8(int8* returnM, int8* matrix, int16 sizeY, int16 sizeX){
   for(int16 y=0; y<sizeX*sizeY; y+=sizeX)
      returnM[y/sizeX]=medianArray_int8(matrix+y,sizeX);
}
void medianDatAr_float(float* returnM, float* matrix,int16 sizeY,int16 sizeX){
   for(int16 y=0; y<sizeX*sizeY; y+=sizeX)
      returnM[y/sizeX]=medianArray_float(matrix+y,sizeX);
}
void medianDatAr_int16(int16* returnM, int16* matrix,int16 sizeY,int16 sizeX){
   for(int16 y=0; y<sizeX*sizeY; y+=sizeX)
      returnM[y/sizeX]=medianArray_int16(matrix+y,sizeX);
}
///////////////////////////////////////////////////////////////////////////////
/* medianDatArPLUS_int8(); medianDatArPLUS_float(); medianDatArPLUS_int16();
   FOR(sizeY*sizeX)(Analisi)
   (ita) Trova una serie di valori mediani da una DatAr, determinati da 
   howManyX, per ogni singola riga, e li salva nella matrice returnM.
   input: *returnM = puntatore alla matrice che salverà la serie di valori 
          mediani.
          *matrix  = puntatore alla DatAr da analizzare.
          sizeY    = dimensione Y della matrice.
          sizeX    = dimensione X della matrice.
          howManyX = dimensione della serie di valori mediani.               */
void medianDatArPLUS_int8(int8* returnM,int8* matrix,int16 sizeY,int16 sizeX,
                                                               int16 howManyX){
   int16 i=0;
   for(int16 y=0; y<sizeX*sizeY; y+=sizeX){
      i=y/sizeX;
      medianArrayPLUS_int8(returnM+i*howManyX, matrix+y, sizeX, howManyX);
   }
}
void medianDatArPLUS_float(float* returnM,float* matrix,int16 sizeY,int16 sizeX,
                                                               int16 howManyX){
   int16 i=0;
   for(int16 y=0; y<sizeX*sizeY; y+=sizeX){
      i=y/sizeX;
      medianArrayPLUS_float(returnM+i*howManyX, matrix+y, sizeX, howManyX);
   }
}
void medianDatArPLUS_int16(int16* returnM,int16* matrix,int16 sizeY,int16 sizeX,
                                                               int16 howManyX){
   int16 i=0;
   for(int16 y=0; y<sizeX*sizeY; y+=sizeX){
      i=y/sizeX;
      medianArrayPLUS_int16(returnM+i*howManyX, matrix+y, sizeX, howManyX);
   }
}
///////////////////////////////////////////////////////////////////////////////
/*Infine quest'ultime ci permettono di scomporre una matrice binaria(anche se
è disponibile addirittura il formato int32 con comportamento k<=0 = 0 k>0 = 1)
in un array salvando i valori in binario della riga(o colonna) selezionata
matrix[y][x] ->DecomposerX_int8()-> array[x]=2^y (2 ^ y = valore massimo + 1)
matrix[y][x] ->DecomposerY_int8()-> array[y]=2^y (""")                       
Queste funzioni si prestano alla gestione delle matrici led, tramite queste
potremo scrivere sopra una matrice virtuale e riscontrarne i cambiamenti all'
esterno: scrittura, videogames, effetti vari, ecc.                           */
///////////////////////////////////////////////////////////////////////////////
/* DecomposerY_int8(); DecomposerY_int16(); Decomposer_int32();
   FOR(sizeX*sizeY)(Analisi)
   (ita) Scompone le colonne di una matrice binaria(x<=0 = LOW x>0 = HIGH) in 
   un singolo valore decimale(uno per colonna), con type=0 il valore in alto è 
   quello più significativo, con type=1 il valore in alto è il meno 
   significativo.
   input: *array  = puntatore all'array che salverà i vari valori decimali nati
                    dalla scomposizione delle colonne.
          *matrix = puntatore della matrice da scomporre.
          sY      = dimensione Y della matrice.
          sX      = dimensione X della matrice.
          type    = flag di selezione del valore più significativo.          */
void DecomposerY_int8(int8* array, int8* matrix, int16 sY, int16 sX,int8 type){
   signed int16 x,y;
   for(x=0; x<sX; x++){
      *(array+x)=0;
      switch(type){
         case 0:  //Primo in alto = Valore più significativo
         for(y=x; y<sX*sY; y+=sX){
            *(array+x)=*(array+x)<<1;
            if(*(matrix+y)>0)
               *(array+x)=*(array+x)+1;
         } break;
         case 1:  //Ultimo in basso = Valore più significativo
         for(y=sX*(sY-1)+x; y>=0; y-=sX){
            *(array+x)=*(array+x)<<1;
            if(*(matrix+y)>0)
               *(array+x)=*(array+x)+1;
         } break;
      }
   }
}
void DecomposerY_int16(int16* array,int16* matrix,int16 sY,int16 sX,int8 type){
   signed int16 x,y;
   for(x=0; x<sX; x++){
      *(array+x)=0;
      switch(type){
         case 0:  //Primo in alto = Valore più significativo
         for(y=x; y<sX*sY; y+=sX){
            *(array+x)=*(array+x)<<1;
            if(*(matrix+y)>0)
               *(array+x)=*(array+x)+1;
         } break;
         case 1:  //Ultimo in basso = Valore più significativo
         for(y=sX*(sY-1)+x; y>=0; y-=sX){
            *(array+x)=*(array+x)<<1;
            if(*(matrix+y)>0)
               *(array+x)=*(array+x)+1;
         } break;
      }
   }
}
void DecomposerY_int32(int32* array,int32* matrix,int32 sY,int32 sX,int8 type){
   signed int32 x,y;
   for(x=0; x<sX; x++){
      *(array+x)=0;
      switch(type){
         case 0:  //Primo in alto = Valore più significativo
         for(y=x; y<sX*sY; y+=sX){
            *(array+x)=*(array+x)<<1;
            if(*(matrix+y)>0)
               *(array+x)=*(array+x)+1;
         } break;
         case 1:  //Ultimo in basso = Valore più significativo
         for(y=sX*(sY-1)+x; y>=0; y-=sX){
            *(array+x)=*(array+x)<<1;
            if(*(matrix+y)>0)
               *(array+x)=*(array+x)+1;
         } break;
      }
   }
}
///////////////////////////////////////////////////////////////////////////////
/* DecomposerX_int8(); DecomposerX_int16();
   FOR(sizeX*sizeY)(Analisi)
   (ita) Scompone le righe di una matrice binaria(x<=0 = LOW x>0 = HIGH) in 
   un singolo valore decimale(uno per riga), con type=0 il valore a sinistra è 
   quello più significativo, con type=1 il valore a sinistra è il meno 
   significativo.                                                            
   input: *array  = puntatore all'array che salverà i vari valori decimali nati
                    dalla scomposizione delle righe.
          *matrix = puntatore della matrice da scomporre.
          sY      = dimensione Y della matrice.
          sX      = dimensione X della matrice.
          type    = flag di selezione del valore più significativo.          */
void DecomposerX_int8(int8* array,int8* matrix, int16 sY, int16 sX, int1 type){
   signed int16 x, y;
   for(y=0; y<sX*sY; y+=sX){
      *(array+(y/sX))=0;
      switch(type){
         case 0:  //primo a sinistra = Valore più significativo
         for(x=y; x<sX*(y/sX+1); x++){
            *(array+(y/sX))=*(array+(y/sX))<<1;
            if(*(matrix+x)>0)
               *(array+(y/sX))=*(array+(y/sX))+1;
         } break;
         case 1:  //ultimo a destra = Valore più significativo
         for(x=y+sX-1; x>=y; x--){
            *(array+(y/sX))=*(array+(y/sX))<<1;
            if(*(matrix+x)>0)
               *(array+(y/sX))=*(array+(y/sX))+1;
         } break;
      }
   }
}
void xx(int8* array,int8* matrix, int16 sY, int16 sX, int1 type){
   signed int16 x, y, s;
   for(y=0; y<sX*sY; y+=sX){
      *(array+(y/sX))=0;
         for(x=y; x<sX*(y/sX+1); x++){
            s=y/8+(x-y)/8;
            *(array+s*(y/sX))=*(array+(y/sX))<<1;
            if(*(matrix+x)>0)
               *(array+(y/sX))=*(array+(y/sX))+1;
         }
   }
}

void DecomposerX_int16(int16* array,int16* matrix,int16 sY,int16 sX,int1 type){
   signed int16 x, y;
   for(y=0; y<sX*sY; y+=sX){
      *(array+(y/sX))=0;
      switch(type){
         case 0:  //primo a sinistra = Valore più significativo
         for(x=y; x<sX*(y/sX+1); x++){
            *(array+(y/sX))=*(array+(y/sX))<<1;
            if(*(matrix+x)>0)
               *(array+(y/sX))=*(array+(y/sX))+1;
         } break;
         case 1:  //ultimo a destra = Valore più significativo
         for(x=y+sX-1; x>=y; x--){
            *(array+(y/sX))=*(array+(y/sX))<<1;
            if(*(matrix+x)>0)
               *(array+(y/sX))=*(array+(y/sX))+1;
         } break;
      }
   }
}



