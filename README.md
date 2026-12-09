# robotica-2016

Italiano · [English](README.en.md)

Firmware dei robot da calcio costruiti alle superiori nel 2016. Ogni robot cerca una palla che emette
infrarossi, la raggiunge e la porta verso la porta avversaria senza uscire dal campo, che è delimitato da linee
bianche. La scheda principale, un PIC18F87K22, comanda quattro motori e legge su un bus I²C la
bussola, quattro sensori a ultrasuoni SRF08 e una scheda slave che trova la palla; un'altra scheda slave le
segnala quando il robot passa su una linea bianca. Il codice è in C per il compilatore CCS; gran parte dei
circuiti si può simulare in Proteus ISIS. Un sensore c'è anche in versione Arduino.

## Come è fatto un robot

| Scheda | Microcontrollore | Collegamento | Cosa fa |
|---|---|---|---|
| principale (`MAIN/`) | PIC18F87K22, quarzo 10 MHz, scheda AnxaPic80 v3.11 | master del bus I²C | gioca: legge i sensori, decide la mossa, comanda i motori; ha display LCD 4x20, buzzer (RD2), LED (RD3) e un pulsante (RB0) |
| palla a infrarossi (`Ball infrared/`) | PIC18F46K22, oscillatore interno 8 MHz | slave I²C, indirizzo 0x10 | legge fino a 18 sensori IR sugli ingressi analogici e dice in che direzione è la palla |
| linea bianca (`White line/`) | PIC16F688, oscillatore interno 8 MHz | due fili di codice e un impulso di interrupt verso il main | legge quattro sensori Fairchild QRD1114, uno per lato, e dice quale ha visto la linea |
| near flag (`Near Flag/`) | PIC16F716 (quarzo 10 MHz) oppure Arduino | un'uscita digitale letta dallo slave IR sul pin RD0 | dice se la palla è vicina |
| bussola | - | I²C, indirizzo 0xC0 | orientamento del robot rispetto alla porta avversaria |
| 4 ultrasuoni SRF08 | - | I²C | distanza da muri e bordi davanti, dietro e ai lati |
| 4 motori | - | PWM e PORTJ del main | movimento in otto direzioni e rotazione |

Nel codice i lati del robot si chiamano NORD (davanti, verso la porta avversaria), SUD, EST e OVEST.

### Bus I²C

Il main è master in modalità Fast, con SDA su RC4 e SCL su RC3.

| Dispositivo | Yasa (`ys_Config.h`) | Freeza (`fz_Config.h`) |
|---|---|---|
| slave palla a infrarossi | 0x10 | 0x10 |
| bussola | 0xC0 | 0xC0 |
| ultrasuono NORD (davanti) | 0xE0 | 0xE8 |
| ultrasuono OVEST | 0xE2 | 0xEC |
| ultrasuono SUD (dietro) | 0xE4 | 0xE0 |
| ultrasuono EST | 0xE6 | 0xE4 |

Gli SRF08 misurano in centimetri: il main li fa partire tutti insieme con un comando all'indirizzo 0x00 e
poi legge i registri 0x02-0x03 di ciascuno. La bussola dà la direzione nel registro 0x01 come un byte da 0 a
255, che il codice moltiplica per 1,41 per avere i gradi; il registro 0x0F serve alla calibrazione.

### Slave palla a infrarossi

Lo slave legge di continuo tutti i sensori (media di 8 letture dell'ADC per sensore) e tiene il valore più
basso: più è basso, più il segnale della palla è forte. Se è sotto la soglia (230 all'avvio) la palla è nella
posizione di quel sensore, altrimenti la posizione è 0. Con 18 sensori le posizioni vanno da 1 a 18: la 1 è a
0° (davanti), le altre seguono l'enum `PosE` di `global.c`, un sensore ogni 15° nella metà davanti e uno ogni
30° in quella dietro.

| Il master | Byte | Significato |
|---|---|---|
| legge | 1° | intensità del sensore più forte |
| legge | 2° | posizione della palla, 1-18; 0 se nessun sensore è sotto la soglia |
| legge | 3° | near flag, 1 se la palla è vicina (solo in `2.Prototipe`; nei test al suo posto c'è l'indirizzo) |
| scrive | 1 byte | nuova soglia |

Il programma principale non cambia la soglia (la funzione che la invia è commentata); lo fa il master di prova
in `Ball infrared/1.Test/18F87K22_1_Master`, leggendola dall'ingresso analogico AN0.

### Slave linea bianca

Quando un sensore vede la linea, lo slave mette un codice di due bit sui pin RC2 e RC3 e poi abbassa RC0 per
1 ms. Sul main l'impulso arriva su RB3 (interrupt INT3): il main legge RE1 e RE0, aggiunge 1 e ottiene un
valore da 1 a 4, che decodifica con l'enum `WhiteLineE`.

| Sensore (pin dello slave) | Lato | RC2 | RC3 | Valore nel main | Nome nel main |
|---|---|---|---|---|---|
| A (RA0) | NORD | 0 | 0 | 1 | `N2` |
| B (RA1) | EST | 1 | 0 | 3 | `E2` |
| C (RA2) | SUD | 0 | 1 | 2 | `S2` |
| D (RA4) | OVEST | 1 | 1 | 4 | `O2` |

I valori tornano se RC2 dello slave è collegato a RE1 del main e RC3 a RE0: il cablaggio non è scritto nel
codice. Dalla v2.0, se due sensori sono attivi insieme lo slave manda due codici uno dopo l'altro.

### Programma principale

Il main (`roboSW.c`) lavora con due interrupt e un ciclo:

- **Timer1, circa ogni 26 ms**: aggiorna bussola e infrarossi; ogni quattro giri (circa 100 ms) legge gli
  ultrasuoni e aggiorna muri e zona del campo; azzera i dati vecchi (linea bianca dopo 2,5 s, muri dopo
  0,75 s, zona dopo 0,1 s); spegne buzzer e LED a tempo.
- **INT3**: arriva un codice dalla linea bianca. Il main tiene gli ultimi due lati diversi visti e li unisce
  in un solo valore con `toOne()` (in `utility.c`): ogni lato ha un peso, N=1, E=2, S=4, O=7, e la somma di
  due lati diversi è unica (3 NORDEST, 5 SUDNORD, 8 NORDOVEST, 6 SUDEST, 11 SUDOVEST, 9 ESTOVEST). La stessa
  funzione serve per i muri (ultrasuono sotto i 30 cm) e per la zona. Le posizioni IR dal lato della linea
  vengono azzerate: la palla di là è fuori.
- **Ciclo principale**: `chooseState()` (in `virtualSpace.c`) costruisce una griglia 3x3 attorno al robot con
  robot, muri, linee bianche e palla, e sceglie fra tre comportamenti:

| Situazione | Comportamento | Cosa fa |
|---|---|---|
| palla vista e vicina (near flag) | catch | gira attorno alla palla per mettersi dietro e andare verso la porta |
| palla vista ma lontana | recovery | va verso la palla scegliendo una direzione libera da muri e linee |
| palla non vista | go to center | dalle distanze degli ultrasuoni capisce dove si trova e torna al centro |

In Yasa ogni movimento passa da `RottaKP()` (in `Movement.c`): otto direzioni con una rampa di accelerazione
e una correzione proporzionale dalla bussola, per restare girati verso la porta avversaria; se il robot è
ruotato di più di 80°, prima si raddrizza. In Freeza passa da `Rotta()`, con la rampa ma senza la correzione
della bussola. La griglia 3x3 compare anche sul display.

I quattro motori hanno il PWM su CCP9 (anteriore sinistro), CCP10 (posteriore sinistro), CCP7 (posteriore
destro) e CCP8 (anteriore destro); il verso su RJ0, RJ1, RJ3, RJ4 e l'abilitazione dei driver su RJ2 (sinistra)
e RJ5 (destra).

Tenendo premuto RB0 all'accensione parte un test guidato dal display: si punta il robot verso la porta
avversaria e si salva la direzione della bussola nella EEPROM (indirizzo 0x00), poi si controllano
ultrasuoni, infrarossi e motori.

| File di `MAIN/<robot>/<versione>` | Cosa contiene |
|---|---|
| `roboSW.c` | `main()`, interrupt di Timer1 e INT3, inizializzazione |
| `roboSW.h` | PIC, fuse, clock 10 MHz, I²C master |
| `ys_Config.h`, `fz_Config.h` | pin di LED e buzzer, indirizzi I²C, cronometri software |
| `global.c` | enum di direzioni e posizioni IR, struttura `robo` con lo stato del robot |
| `smartMemory.c` | struttura `field` con i dati mostrati sul display |
| `underground.c` | include le librerie di basso livello |
| `I2C.c`, `compass.c`, `ultrasuoni.c`, `IFR.c` | bus I²C, bussola, SRF08, slave IR |
| `utility.c` | buzzer e LED, display, `toOne()`, aggiornamento di muri, zona e linea bianca |
| `motorDrvYasa.c`, `motorDrvFreeza.c` | driver dei quattro motori |
| `Movement.c` | movimenti di gioco e orientamento verso la porta |
| `virtualSpace.c` | griglia 3x3 e scelta del comportamento |
| `roboTest_v01.c` | test all'accensione |
| `na_roboTelemetria.c` | telemetria su RS232; il suo `#include` è commentato |
| `Play.c` | logica di gioco precedente (centramento con gli ultrasuoni); `roboSW.c` non la include |

| Versione | Robot | Note |
|---|---|---|
| `MAIN/Freeza/3.1 Main Play` | Freeza | configurazione `fz_Config.h`, driver `motorDrvFreeza.c` |
| `MAIN/Yasa/3.1 Main Play` | Yasa | configurazione `ys_Config.h`, driver `motorDrvYasa.c` |
| `MAIN/Yasa/3.3 Main Play` | Yasa | la più recente (19-02-2016), con il driver dei motori ampliato |

## Cartelle

| Cartella | Cosa contiene |
|---|---|
| `Ball infrared/1.Test/18F87K22_1_Master` | master di prova su PIC18F87K22: mostra intensità e posizione sul display; con un interrupt su RB0 legge una nuova soglia da AN0 e la manda allo slave |
| `Ball infrared/1.Test/ALL SEND` | slave che manda a turno il valore di ogni sensore e master che li scrive sulla seriale RS232 (115200 baud) |
| `Ball infrared/1.Test/bb_18f46k22 Slave_*` | prime versioni dello slave IR |
| `Ball infrared/2.Prototipe/<robot>` | lo slave IR di ciascun robot: `Livius`, `Mary`, `Nikolete`, `Yasa` |
| `Ball infrared/Near flag` | due schemi Proteus di un near flag fatto con l'operazionale LM324 e porte logiche, senza microcontrollore |
| `White line/S White line v1.0` | prima versione: slave su PIC16F688 (`na_whiteLine-pic16F688`), programma di prova su PIC18F87K22 che mostra il codice ricevuto sul display (`na_pic18F87k22Code-v2.0`), schema Proteus |
| `White line/S White line v2.0` | slave su PIC16F688 che con due sensori attivi manda due codici |
| `White line/S White line v3.0` | slave riscritto per quattro sensori (`Slave_wl_4sens`), schema Proteus |
| `White line/S White line v4.0` | come la v3.0, ma controlla gli ingressi anche fuori dall'interrupt; schema Proteus |
| `MAIN` | programma principale di Freeza e Yasa, descritto sopra |
| `Near Flag/PIC16F716` | `nearflag.c`: legge quattro ingressi analogici (AN0-AN3) con una media di 8 letture; se il più basso è sotto 123 alza RB0 |
| `Near Flag/Arduino/nearFlagArduino` | la stessa idea su Arduino: ingressi A0-A3, soglia 470 (circa 2,3 V), uscita sul pin 13 |
| `na_ultSfr08_ChangeAddress` | su PIC18F87K22 cambia l'indirizzo I²C di un SRF08, da `old_addr` (0xE8) a `new_addr` (0xE0): per averne quattro sullo stesso bus serve un indirizzo diverso per ognuno; i due valori si cambiano nel sorgente prima di compilare |
| `testVT` | prova su PIC18F458 della logica della griglia 3x3 (comportamento recovery): dal terminale seriale (RS232, 9600 baud) si scrivono, un numero per riga, i due muri, i due lati di linea bianca e la posizione della palla, e il PIC risponde con la griglia e la direzione scelta |
| `.github/workflows` | controllo automatico (gitleaks) che nel repository non finiscano segreti |

Ogni progetto ha il sorgente (`.c`, `.h`), il progetto CCS (`.ccspjt`, a volte anche `.pjt`), il firmware
compilato (`.hex`) e, dove c'è, lo schema Proteus (`.DSN` o `.dsn`, con il `.PWI` dell'area di lavoro).

I nomi delle cartelle dello slave IR dicono la variante:

| Parte del nome | Significato |
|---|---|
| `8ifr`, `12ifr`, `18ifr` | numero di sensori IR usati |
| `Filtro3` | ogni sensore della metà davanti fa la media con i due vicini |
| `- +1` | il near flag arriva da un diciannovesimo ingresso analogico invece che dal pin RD0 (così anche in `Livius`) |
| `_array` | usa la libreria di array `bb_ham.c` e scarta minimo e massimo su 10 letture |

Fra un robot e l'altro cambiano soprattutto i coefficienti di sensibilità dei singoli sensori (`Coef_Pos()`).

Alcuni file sono rimasti come erano nell'archivio originale:

- i file con `(1)` nel nome sono copie identiche dell'originale (`roboSW(1).hex`, `compass(1).c`, ...); le
  cartelle e gli schemi con `- Copia` sono varianti di prova;
- `ys_Config.h` nella cartella di Freeza e `lv_Config.h` in quelle di Yasa non entrano nella compilazione;
- `underground.c` include `motorDrvMary.c`, `motorDrvLivius.c` e `motorDrvNikolete.c` solo in un commento:
  quei file non servono;
- i `roboSW.ccspjt` nelle cartelle `bb_18f46k22 Slave_18ifr_Filtro3` di `2.Prototipe` puntano a una cartella
  che qui non c'è; `Ball infrared/1.Test/IFR.PWI` non ha il suo schema.

## Simulazione in Proteus

1. Aprire lo schema (`.DSN` o `.dsn`) in Proteus ISIS.
2. Negli schemi i PIC puntano a file `.cof` (l'uscita di debug di CCS) che non sono nel repository: fare doppio
   clic sul PIC e scegliere come *Program File* il `.hex` indicato qui sotto. In alternativa, compilando con
   CCS si ottiene anche il `.cof`; dove nome e percorso coincidono, lo schema lo trova da solo.
3. Le frequenze di clock dei PIC sono già impostate negli schemi. Avviare la simulazione.

| Schema | Cosa simula | `.hex` da caricare |
|---|---|---|
| `Ball infrared/1.Test/18F87K22_1_Master/18F87K22.DSN` | master di prova e slave IR | PIC18F87K22: `MASTER.hex` della stessa cartella; PIC18F46K22: uno `Slave.hex` di `Ball infrared/1.Test` |
| `IFR.dsn` e `IFR - Copia.dsn` nelle cartelle `bb_18f46k22 Slave_*` | lo slave IR, con potenziometri al posto dei sensori | PIC18F46K22: `Slave.hex` della stessa cartella |
| `Ball infrared/Near flag/Near flag.DSN`, `simulation_Near flag.DSN` | near flag analogico | nessuno, non c'è un microcontrollore |
| `White line/S White line v1.0/na_whiteLinev4ruote.DSN` | slave linea bianca e PIC18F87K22 di prova | PIC16F688: `na_whiteLine-pic16F688/na_whiteLinev1.hex`; PIC18F87K22: `na_pic18F87k22Code-v2.0/na_18fwhiteLine2.0.hex` |
| `White line/S White line v3.0/na_whiteLinev4ruote.DSN` e lo stesso in `v4.0` | slave a quattro sensori e PIC18F87K22 di prova | PIC16F688: `Slave_wl_4sens.hex` della stessa cartella; PIC18F87K22: `White line/S White line v1.0/na_pic18F87k22Code-v2.0/na_18fwhiteLine2.0.hex` |
| `testVT/Elettro.dsn` | prova della griglia 3x3 dal terminale virtuale | PIC18F458: `Elettro.hex` |

Il programma principale (`MAIN`) non ha uno schema Proteus.

## Compilazione

Serve il compilatore CCS C (PCWHD: PCH per i PIC18, PCM per i PIC16). I progetti `.ccspjt` sono salvati con
la versione 5.030, i `.pjt` con la 5.006; le intestazioni citano anche la 5.007 e la 5.020. In ogni cartella si
apre il progetto e si compila il file principale (`roboSW.c`, `Slave.c`, `MASTER.c`, ...): gli altri `.c` entrano
con `#include`.

Mancano alcuni file, lasciati fuori di proposito perché la loro licenza non ne permette la ridistribuzione:

| File | Dove serve | Da dove viene |
|---|---|---|
| `18F87K22.h`, `18F46K22.h`, `16F688.h`, `16F716.h`, `18F458.h` | tutti i progetti | installazione di CCS, cartella `Devices` |
| `math.h`, `string.h`, `stdlib.h` | `MAIN`, `testVT` | installazione di CCS, cartella `Drivers` |

Il driver del display LCD 4x20 invece c'è, riscritto da zero nel 2026 con le stesse funzioni (`lcd_init()`,
`lcd_putc()`, `lcd_gotoxy()`) e gli stessi collegamenti (porta D: E su RD0, RS su RD1, dati su RD4-RD7, R/W a
massa, così RD2 resta libero per il buzzer: da qui "D2Free"). È lo stesso file con i tre nomi che usano i
programmi: `na_lcd4x20D2Free.c` (`testVT`, `na_ultSfr08_ChangeAddress`), `nabb_lcd4x20D2Free.c` (`MAIN`) e
`na_lcd_4x20D2Free.c` (`Ball infrared/1.Test`, `White line/S White line v1.0`).

I `.hex` nel repository sono quelli compilati all'epoca. Quelli di `MAIN` sono del febbraio 2016 e quindi non
contengono la riscrittura di `toOne()` fatta dopo (vedi Storia): per averla bisogna ricompilare.

Lo sketch `Near Flag/Arduino/nearFlagArduino/nearFlagArduino.ino` si apre con l'IDE di Arduino.

## Autori

Dove un file ha l'intestazione, indica i suoi autori; le sigle sono `na` (Nicola Amoroso) e `bb` (Andrea
Barbato). Non hanno intestazione `roboSW.c`, gli `Slave.c` delle cartelle `bb_`, `smartMemory.c`,
`Slave_wl_4sens.c`, `nearflag.c`, `nearFlagArduino.ino` e `na_srf08.c`.

- **Andrea Barbato**: lo slave IR (le cartelle `bb_18f46k22 ...` e la libreria `bb_ham.c`), la logica di gioco
  (`virtualSpace.c`, `Movement.c`, `Play.c`, gran parte di `utility.c` e di `IFR.c`).
- **Alberto Baccarelli**: `DarkIFR()` in `IFR.c`, con Andrea Barbato.
- **Singh Rupinder**: le funzioni del bus I²C (`I2C.c`), della bussola (`compass.c`) e la lettura degli
  ultrasuoni (`showUS()` in `ultrasuoni.c`).
- **Nicola Amoroso**: le librerie con prefisso `na_` e i file con l'intestazione `(C)na` (configurazioni,
  `global.c`, driver dei motori, test all'accensione, telemetria), la prima versione dello slave linea bianca,
  il cambio indirizzo degli SRF08, la libreria seriale `na_RS232VTf.c`. La sua coda di ricezione è stata
  riscritta nel 2026: quella del 2012 riprendeva l'esempio `ex_Sisr.c` del compilatore CCS, che non si può
  ridistribuire. Per lo stesso motivo nel 2026 è stato riscritto da zero il driver del display LCD 4x20, che
  all'epoca era il driver LCD d'esempio di CCS adattato.

## Storia

Il progetto è del 2016: del febbraio 2016 sono le versioni del programma principale (`MAIN` 3.1 e 3.3,
compilate fra il 16 e il 19 febbraio) e l'ultima modifica allo slave linea bianca v4.0 (18-02-2016).

Diversi pezzi sono più vecchi e nei file portano la loro data:

| Pezzo | Data nei file |
|---|---|
| libreria seriale `na_RS232VTf.c` di Nicola Amoroso, usata in `testVT` | 2012 (coda di ricezione riscritta nel 2026) |
| primo slave linea bianca di Nicola Amoroso, da cui parte `White line` | giugno 2013 |
| struttura `robo` in `global.c` | 03/02/2014 (na) e 01/02/2015 (bb) |
| telemetria `na_roboTelemetria.c` | marzo 2014 |
| libreria di array `bb_ham.c` | da novembre 2014 |
| test e prototipi dello slave IR | dal 23-01 al 26-03-2015 |
| slave linea bianca v1.0-v3.0 | gennaio - marzo 2015 |
| driver dei motori | aggiornato al 20 febbraio 2015 |
| near flag su PIC16F716 | 21-03-2015 |
| cambio indirizzo degli SRF08 | marzo - luglio 2015 |
| `testVT` | novembre 2015 |

Nel 2026 il codice è arrivato su GitHub. Le modifiche al codice originale sono la riscrittura di `toOne()` con i
pesi dei lati, che dà lo stesso risultato della vecchia in tutti i casi che quella gestiva, e i due pezzi
riscritti da zero perché derivati da esempi di CCS: la coda di ricezione seriale e il driver del display.

## Licenza

Licenza: da definire con gli altri autori. Il codice è scritto a più mani e per ora il repository non ha un
file di licenza.
