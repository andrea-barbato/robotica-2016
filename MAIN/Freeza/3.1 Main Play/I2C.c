/* *****************************************************************************
** I2C.c                                                                      **
**                                                                            **
** Libreria di gestione bus I2C                                               **
**                                                    (C)na Monterotondo-Rm   **
***************************************************************************** */


/******************************************************************************
*                         DEFINE PER  I2C                                     *
******************************************************************************/
#define  brd_SCL    PIN_C3
#define  brd_SDA    PIN_C4



/* _______________________ Funzioni Set e read/write ________________________ */
/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: Init_I2C                                              ++
++ Comment: Inizializza bus I2C                                    ++
++ Author: -> Singh Rupinder                                       ++
++ Parameter: Void                                                 ++
++ Return: Void                                                    ++
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
// --- Init I2C Bus
void i2c_init(void)
{
  output_float(brd_SCL);
  output_float(brd_SDA);
}
// --- End Init modulo/i I2C

/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: I2C_ready                                             ++
++ Comment: Acknowledged per il device indirizzato                 ++
++ Author: -> Singh Rupinder                                    ++
++ Parameter: addr_device--->indirizzo del device                  ++
++ Return: Boolean                                                 ++
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
// --- Acknowledged per il device considerato
int1 I2C_ready(int8 addr_device) 
{
  int1 ack;
  i2c_start();
  ack=i2c_write(addr_device);  //Se il comando è possibile
  i2c_stop();               //allora il device è pronto
  return (!ack);
}



/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: write_I2C_sram                                        ++
++ Comment1: Scrive nella locazione 'address' il valore 'data'     ++
++ Comment2: su device 'addr_device'                               ++
++ Author: na -> Singh Rupinder                                    ++
++ Parameter: Address, Data                                        ++
++ Return: Void                                                    ++
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
// --- Scrive la locazione 'address' con valore 'data' su device addr_cmps
void write_i2c_device(int8 addr_device,int8 address, int8 data)
{
  while (!I2C_ready(addr_device));  //Attendi device pronto
  i2c_start();
  i2c_write(addr_device);
  i2c_write(address);
  i2c_write(data);
  i2c_stop();
}


/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: read_I2C_sram                                         ++
++ Comment1: Legge la locazione 'address' su device 'addr_device'  ++
++ Author: na -> Singh Rupinder                                    ++
++ Parameter: Address  addr_device                                 ++
++ Return: Void                                                    ++
++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
// --- Legge la locazione 'address' su device addr_cmps
int8 read_i2c_device(int8 addr_device,int8 address)
{
  int8 data;
  while (!I2C_ready(addr_device));  //Attendi device pronto
  i2c_start();
  i2c_write(addr_device);
  i2c_write(address);
  i2c_start();
  i2c_write(addr_device+1);
  data=i2c_read(0);
  i2c_stop();
  return (data);
}

/*******************************************************************************
***                   FINISH  Routine di gestione bus I2C                    ***
*******************************************************************************/

