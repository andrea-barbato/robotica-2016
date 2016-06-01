/* ****************************************************************************
** compass.c                                                                 **
**                                                                           **
** Libreria di funzioni per la gestione della bussola eletronica             **
**                                                    (C)na Monterotondo-Rm  **
**************************************************************************** */

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: compass_calibration                                      ++
++ Comment1: Scrive nella locazione 'addr_calibrate' il valore '0xFF' ++
++ Comment2: su device 'addr_cmps'                                    ++
++ Author: na -> Singh Rupinder                                       ++
++ Return: Void                                                       ++
+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
//-->scrive nella locazione di memoria 'addr_calibrate'della bussola 0xFF 
void compass_calibration (void)
{
   write_I2C_device(addr_cmps,addr_calibrate,0xFF);
}   


/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
++ Function: read_cmps                                                ++
++ Comment1: legge la locazione 'addr_read_c'                         ++
++ Comment2: su device 'addr_cmps'                                    ++
++ Author: na -> Singh Rupinder                                       ++
++ Return: degree                                                     ++
+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
//legge il valore int8 nella locazione 0x01 e lo converte in gardi
unsigned int8 read_cmps(void)
{
    unsigned int8 value;
    
   value=read_I2C_device(addr_cmps,addr_read_C);
 
   return (value);
}
//=============================================================================
//                            COMPASS   
//=============================================================================
/***********************************************
* autor:Rupinder Singh                         *
* Function:sfasamento della busssola di n gradi* 
* pari al valore del nord letto dalla bussola  *
***********************************************/
unsigned int16 sfasa_cmps(unsigned int16 nord2,unsigned int16 degree)
{
   
   unsigned int16 v_degree;
   
   if(nord2>degree) v_degree=360-(nord2-degree);
   else  v_degree=degree-nord2;
   
   return(v_degree);
}

void showCompass(void){
   robo.perif.Compass = read_cmps();
   robo.par.gradiReali    = robo.perif.Compass*1.41;
   robo.par.gradiVirtuali = sfasa_cmps(robo.par.gradiPorta, 
                                       robo. par.gradiReali);
   field.bussola=robo.par.gradiVirtuali;
}

int16 reciCompass(int16 compass){   //Reciproco del valore in gradi(es:180=270)
   if(compass) return(360-compass);
   return(0);
}


