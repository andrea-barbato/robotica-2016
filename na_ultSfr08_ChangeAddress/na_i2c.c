/*******************************************************************************
***                           Routine di gestione bus I2C                    ***
*******************************************************************************/
/* _______________________ Funzioni Set e read/write ________________________ */
/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: Init_I2C                                              ++
++ Comment: Inizializza bus I2C                                    ++
++ Author: na -> Nicola Amoroso                                    ++
++ Parameter: Void                                                 ++
++ Return: Void                                                    ++
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
// --- Init I2C Bus
void init_I2C(void){
  output_float(brd_SCL);
  output_float(brd_SDA);
}
// --- End Init modulo/i I2C
/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: I2C_ready                                             ++
++ Comment: Acknowledged per il device indirizzato                 ++
++ Author: na -> Nicola Amoroso                                    ++
++ Parameter: Void                                                 ++
++ Return: Boolean                                                 ++
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
// --- Acknowledged per il device considerato
int1 I2C_ready(int8 addr_dev) {
  int1 ack;
  i2c_start();
  ack=i2c_write(addr_dev);  //Se il comando è possibile
  i2c_stop();               //allora il device è pronto
  return (!ack);
}
/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: write_I2C_sram                                        ++
++ Comment1: Scrive nella locazione 'address' il valore 'data'     ++
++ Comment2: su device 'addr_rtc'                                  ++
++ Author: na -> Nicola Amoroso                                    ++
++ Parameter: Address, Data                                        ++
++ Return: Void                                                    ++
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
// --- Scrive la locazione 'address' con valore 'data' su device addr_dev
void write_I2C_sram(int8 addr_dev, int8 address, int8 data){
  while (!I2C_ready());  //Attendi device pronto
  i2c_start();
  i2c_write(addr_dev);
  i2c_write(address);
  i2c_write(data);
  i2c_stop();
}
/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: read_I2C_sram                                         ++
++ Comment1: Legge la locazione 'address' su device 'addr_rtc'     ++
++ Author: na -> Nicola Amoroso                                    ++
++ Parameter: Address                                              ++
++ Return: Void                                                    ++
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
// --- Legge la locazione 'address' su device addr_dev
int8 read_I2C_sram(int8 addr_dev, int8 address){
  int8 data;
  while (!I2C_ready());  //Attendi device pronto
  i2c_start();
  i2c_write(addr_dev);
  i2c_write(address);
  i2c_start();
  i2c_write(addr_dev+1);
  data=i2c_read(0);
  i2c_stop();
  return (data);
}
