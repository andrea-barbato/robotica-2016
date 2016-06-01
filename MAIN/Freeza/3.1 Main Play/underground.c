#include <math.h>
#include "global.c"              //Dati e variabili di sistema
#include "I2C.c"                 //Library comunicazione I2c
#include "compass.c"             //Library comunicazione Bussola
#include "nabb_lcd4x20D2Free.c"    //Library driver display LCD
#include "motorDrvFreeza.c"        //Library driver movimenti robot 4 motori
/*
#include "motorDrvMary.c"        //Library driver movimenti robot 4 motori
#include "motorDrvLivius.c"        //Library driver movimenti robot 4 motori
#include "motorDrvNikolete.c"        //Library driver movimenti robot 4 motori
*/
#include "ultrasuoni.c"          //Library driver sensori ultrasuoni SFR08
#include "IFR.c"                 //Library gestione Infrarossi
//Includere solo quando si abilita telemetria robot
//#include "na_roboTelemetria.c"   //Telemetria robot via RS232 BlueTooth
//////////////////////////////////
#include "utility.c"             //Library utility di sistema anxaPic80 v3.11
