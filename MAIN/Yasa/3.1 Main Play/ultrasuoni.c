/* ****************************************************************************
** Ultrasuoni.c                                                              **
**                                                                           **
** Libreria di gestione ultrasuoni                                           **
**                                                    (C)na Monterotondo-Rm  **
**************************************************************************** */

/*___________________________________funzioni________________________________*/

/* ______________________ Funzioni Set e read/write ________________________ */
// --- Init modulo/i I2C
void init_I2C(){
  output_float(brd_SCL);
  output_float(brd_SDA);
}
// --- End Init modulo/i I2C

// --- Acknowledged per il device considerato
BOOLEAN srf08_ready(int8 addr_dev) {
  int1 ack;
  i2c_start();
  ack=i2c_write(addr_dev);  //Se il comando è possibile
  i2c_stop();               //allora il device è pronto
  return (!ack);
}
// --- End Acknowledged per il device considerato

// --- Sequenza di inizio rilevamento posizione ostacolo in cm
/* Il valore rilevato sarà disponibile nei registri 0x02 (High byte)
   e 0x03 (Low byte) dell'SRF08. Nel registro 0x01 è invece disponibile il
   valore rilevato dal Light Sensor; con questa procedura si attiva anche il
   rilevamento di questo sensore.
  N.B. => Con addr_dev=0x00, la procedura di init è valida per tutti i moduli
          SRF08 collegati sul bus I2C                                        */
void init_ranging(int8 addr_dev) {
  while (!srf08_ready(addr_dev));  //Attendi device pronto
  i2c_start();
  i2c_write(addr_dev);
  i2c_write(0x00);  //Indirizzo registro di comando SRF08
  i2c_write(0x51);  //Comando per rilevamento in cm
  i2c_stop();
}
// --- End Sequenza di inizio rilevamento posizione ostacolo in cm

// --- Scrive la locazione 'address' con valore 'data' su device addr_dev
void write_srf08_sram(int8 addr_dev, int8 address, int8 data){
  while (!srf08_ready(addr_dev));  //Attendi device pronto
  i2c_start();
  i2c_write(addr_dev);
  i2c_write(address);
  i2c_write(data);
  i2c_stop();
}
// --- End Scrive la locazione 'address' con valore 'data' su device addr_dev

// --- Legge la locazione 'address' su device addr_dev
int8 read_srf08_sram(int8 addr_dev, int8 address){
  int8 data;
  while (!srf08_ready(addr_dev));  //Attendi device pronto
  i2c_start();
  i2c_write(addr_dev);
  i2c_write(address);
  i2c_start();
  addr_dev=addr_dev+1;
  i2c_write(addr_dev);
  data=i2c_read(0);
  i2c_stop();
  return (data);
}
// --- End Legge la locazione 'address' su device addr_dev

// --- Init Range Register
/*  Il valore del Range Register definisce la "portata di rilevamento". Il
    massimo valore rivelato è => ((Range Register * 43mm) + 43mm).
    Impostando il Range Register con 45 (0x2D) si avrà => Max rilevamento  =
    45 * 43 + 43 = 1978 mm; in questo caso il tempo di rilevamento è quasi di
    12 ms                                                                     */
// Per init il Range Register basta scrivere il valore di Range nella locazione
// 0x02 del sistema SRF08
void range_sonar(int8 addr_dev, int8 range_limit) {
  while (!srf08_ready(addr_dev));  //Attendi device pronto
  i2c_start();
  i2c_write(addr_dev);
  i2c_write(0x02);
  i2c_write(range_limit);
  i2c_stop();
}
// --- End Init Range Register

// --- Init Analog Gain
/*  Il valore del Gain Register definisce il guadagno Maximo degli stadi
    analogici.                                                                */
// Per init il Gain Register basta scrivere il valore di Gain nella locazione
// 0x01 del sistema SRF08
void gain_sonar(int8 addr_dev, int8 gain_limit) {
  while (!srf08_ready(addr_dev));  //Attendi device pronto
  i2c_start();
  i2c_write(addr_dev);
  i2c_write(0x01);
  i2c_write(gain_limit);
  i2c_stop();
}
// --- End Init Analog Gain

// --- readUS08
// Legge e 'ritorna' il valore rilevato dal device di indirizzo addr_dev
int16 readUS(int8 addr_dev) { //addr_dev=us_nord, us_sud, ecc.
  unsigned int8 rangehigh;
  unsigned int16 range;  
  rangehigh=read_srf08_sram(addr_dev, 0x02);  //Legge valore high posizione
  range=rangehigh*256;    //Shift left 8 bit
  range=range+(read_srf08_sram(addr_dev, 0x03)); //Vi aggiunge valore low
  return (range);    //
}
// --- End readUS08

// --- init_us
// Inizializza i sensori ultrasuoni
void init_us() {
   range_sonar(US_S, 0x30);   //Dev 1 - 2 mt circa
   gain_sonar(US_S, 0x10);    //Dev 1 - 12 ms circa
   delay_ms(5);
   range_sonar(US_E, 0x30);   //Dev 1 - 2 mt circa
   gain_sonar(US_E, 0x10);    //Dev 1 - 12 ms circa
   delay_ms(5);
   range_sonar(US_N, 0x30);   //Dev 1 - 2 mt circa
   gain_sonar(US_N, 0x10);    //Dev 1 - 12 ms circa
   delay_ms(5);
   range_sonar(US_W, 0x30);   //Dev 1 - 2 mt circa
   gain_sonar(US_W, 0x10);    //Dev 1 - 12 ms circa
   delay_ms(5);
}
// --- End init_us

//=============================================================================
//                            ULTRA-SOUND   
//=============================================================================
/***********************************************
* autor: Rupinder Singh                        *
* Function: Acquisizione dati Ultrasuoni       *
***********************************************/
void showUS(void){
   robo.perif.usNord = readUS(US_N);
   robo.perif.usSud = readUS(US_S);
   robo.perif.usEst = readUS(US_E);
   robo.perif.usWest = readUS(US_W);
   
   field.wa[0]=robo.perif.usNord;
   field.wa[1]=robo.perif.usWest;
   field.wa[2]=robo.perif.usSud;
   field.wa[3]=robo.perif.usEst;
}
