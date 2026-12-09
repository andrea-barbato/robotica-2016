# robotica-2016

[Italiano](README.md) · English

Firmware for the soccer robots built in high school in 2016. Each robot looks for a ball that emits
infrared, reaches it and carries it toward the opponent's goal without leaving the field, which is bounded by
white lines. The main board, a PIC18F87K22, drives four motors and reads over an I²C bus the compass, four
SRF08 ultrasonic sensors and a slave board that finds the ball; another slave board signals to it when the
robot crosses a white line. The code is in C for the CCS compiler; most of the circuits can be simulated in
Proteus ISIS. One sensor also comes in an Arduino version.

## How a robot is built

| Board | Microcontroller | Connection | What it does |
|---|---|---|---|
| main (`MAIN/`) | PIC18F87K22, 10 MHz crystal, AnxaPic80 v3.11 board | I²C bus master | plays: reads the sensors, decides the move, drives the motors; has a 4x20 LCD, buzzer (RD2), LED (RD3) and a push button (RB0) |
| infrared ball (`Ball infrared/`) | PIC18F46K22, 8 MHz internal oscillator | I²C slave, address 0x10 | reads up to 18 IR sensors on the analog inputs and tells which direction the ball is in |
| white line (`White line/`) | PIC16F688, 8 MHz internal oscillator | a two-wire code and an interrupt pulse to the main board | reads four Fairchild QRD1114 sensors, one per side, and tells which one saw the line |
| near flag (`Near Flag/`) | PIC16F716 (10 MHz crystal) or Arduino | a digital output read by the IR slave on pin RD0 | tells whether the ball is close |
| compass | - | I²C, address 0xC0 | the robot's heading relative to the opponent's goal |
| 4 SRF08 ultrasonic sensors | - | I²C | distance from walls and edges in front, behind and on the sides |
| 4 motors | - | PWM and PORTJ of the main board | movement in eight directions and rotation |

In the code the robot's sides are called NORD (front, toward the opponent's goal), SUD, EST and OVEST.

### I²C bus

The main board is the master in Fast mode, with SDA on RC4 and SCL on RC3.

| Device | Yasa (`ys_Config.h`) | Freeza (`fz_Config.h`) |
|---|---|---|
| infrared ball slave | 0x10 | 0x10 |
| compass | 0xC0 | 0xC0 |
| NORD ultrasonic sensor (front) | 0xE0 | 0xE8 |
| OVEST ultrasonic sensor | 0xE2 | 0xEC |
| SUD ultrasonic sensor (back) | 0xE4 | 0xE0 |
| EST ultrasonic sensor | 0xE6 | 0xE4 |

The SRF08s measure in centimeters: the main board starts them all together with a command to address 0x00
and then reads registers 0x02-0x03 of each one. The compass gives the heading in register 0x01 as a byte from
0 to 255, which the code multiplies by 1.41 to get degrees; register 0x0F is used for calibration.

### Infrared ball slave

The slave continuously reads all the sensors (an average of 8 ADC readings per sensor) and keeps the lowest
value: the lower it is, the stronger the ball's signal. If it is below the threshold (230 at startup) the ball
is at that sensor's position, otherwise the position is 0. With 18 sensors the positions go from 1 to 18:
position 1 is at 0° (front), the others follow the `PosE` enum in `global.c`, one sensor every 15° in the front
half and one every 30° in the back half.

| The master | Byte | Meaning |
|---|---|---|
| reads | 1st | intensity of the strongest sensor |
| reads | 2nd | ball position, 1-18; 0 if no sensor is below the threshold |
| reads | 3rd | near flag, 1 if the ball is close (only in `2.Prototipe`; in the tests the address is sent in its place) |
| writes | 1 byte | new threshold |

The main program doesn't change the threshold (the function that sends it is commented out); the test master
in `Ball infrared/1.Test/18F87K22_1_Master` does, reading it from analog input AN0.

### White line slave

When a sensor sees the line, the slave puts a two-bit code on pins RC2 and RC3 and then pulls RC0 low for
1 ms. On the main board the pulse arrives on RB3 (INT3 interrupt): the main board reads RE1 and RE0, adds 1 and
gets a value from 1 to 4, which it decodes with the `WhiteLineE` enum.

| Sensor (slave pin) | Side | RC2 | RC3 | Value on the main board | Name in the main program |
|---|---|---|---|---|---|
| A (RA0) | NORD | 0 | 0 | 1 | `N2` |
| B (RA1) | EST | 1 | 0 | 3 | `E2` |
| C (RA2) | SUD | 0 | 1 | 2 | `S2` |
| D (RA4) | OVEST | 1 | 1 | 4 | `O2` |

The values match if the slave's RC2 is wired to the main board's RE1 and RC3 to RE0: the wiring is not
written down in the code. From v2.0 on, if two sensors are active at the same time the slave sends two codes,
one after the other.

### Main program

The main program (`roboSW.c`) works with two interrupts and a loop:

- **Timer1, about every 26 ms**: updates the compass and infrared data; every fourth tick (about 100 ms) reads
  the ultrasonic sensors and updates the walls and the field zone; clears stale data (white line after 2.5 s,
  walls after 0.75 s, zone after 0.1 s); switches off the buzzer and LED when their time is up.
- **INT3**: a code arrives from the white line board. The main program keeps the last two different sides seen
  and merges them into a single value with `toOne()` (in `utility.c`): each side has a weight, N=1, E=2, S=4,
  O=7, and the sum of two different sides is unique (3 NORDEST, 5 SUDNORD, 8 NORDOVEST, 6 SUDEST, 11 SUDOVEST,
  9 ESTOVEST). The same function is used for the walls (ultrasonic reading under 30 cm) and for the zone. The
  IR positions on the side of the line are cleared: a ball over there is out.
- **Main loop**: `chooseState()` (in `virtualSpace.c`) builds a 3x3 grid around the robot with the robot,
  walls, white lines and ball, and chooses between three behaviors:

| Situation | Behavior | What it does |
|---|---|---|
| ball seen and close (near flag) | catch | circles around the ball to get behind it and head for the goal |
| ball seen but far away | recovery | moves toward the ball, choosing a direction clear of walls and lines |
| ball not seen | go to center | works out where it is from the ultrasonic distances and returns to the center |

In Yasa every movement goes through `RottaKP()` (in `Movement.c`): eight directions with an acceleration ramp
and a proportional correction from the compass, to stay facing the opponent's goal; if the robot is rotated
by more than 80°, it straightens up first. In Freeza it goes through `Rotta()`, with the ramp but without the
compass correction. The 3x3 grid also appears on the display.

The four motors have PWM on CCP9 (front left), CCP10 (rear left), CCP7 (rear right) and CCP8 (front right);
direction on RJ0, RJ1, RJ3, RJ4, and driver enable on RJ2 (left) and RJ5 (right).

Holding RB0 down at power-on starts a test guided by the display: you point the robot toward the opponent's
goal and save the compass heading to the EEPROM (address 0x00), then you check the ultrasonic sensors, the
infrared sensors and the motors.

| File in `MAIN/<robot>/<versione>` | What it contains |
|---|---|
| `roboSW.c` | `main()`, Timer1 and INT3 interrupts, initialization |
| `roboSW.h` | PIC, fuses, 10 MHz clock, I²C master |
| `ys_Config.h`, `fz_Config.h` | LED and buzzer pins, I²C addresses, software stopwatches |
| `global.c` | enums for directions and IR positions, `robo` structure with the robot's state |
| `smartMemory.c` | `field` structure with the data shown on the display |
| `underground.c` | includes the low-level libraries |
| `I2C.c`, `compass.c`, `ultrasuoni.c`, `IFR.c` | I²C bus, compass, SRF08, IR slave |
| `utility.c` | buzzer and LED, display, `toOne()`, updating of walls, zone and white line |
| `motorDrvYasa.c`, `motorDrvFreeza.c` | driver for the four motors |
| `Movement.c` | game movements and orientation toward the goal |
| `virtualSpace.c` | 3x3 grid and choice of behavior |
| `roboTest_v01.c` | power-on test |
| `na_roboTelemetria.c` | RS232 telemetry; its `#include` is commented out |
| `Play.c` | earlier game logic (centering with the ultrasonic sensors); `roboSW.c` doesn't include it |

| Version | Robot | Notes |
|---|---|---|
| `MAIN/Freeza/3.1 Main Play` | Freeza | configuration `fz_Config.h`, driver `motorDrvFreeza.c` |
| `MAIN/Yasa/3.1 Main Play` | Yasa | configuration `ys_Config.h`, driver `motorDrvYasa.c` |
| `MAIN/Yasa/3.3 Main Play` | Yasa | the most recent (19-02-2016), with an extended motor driver |

## Folders

| Folder | What it contains |
|---|---|
| `Ball infrared/1.Test/18F87K22_1_Master` | test master on a PIC18F87K22: shows intensity and position on the display; on an interrupt on RB0 it reads a new threshold from AN0 and sends it to the slave |
| `Ball infrared/1.Test/ALL SEND` | a slave that sends the value of each sensor in turn, and a master that writes them to the RS232 serial port (115200 baud) |
| `Ball infrared/1.Test/bb_18f46k22 Slave_*` | early versions of the IR slave |
| `Ball infrared/2.Prototipe/<robot>` | each robot's IR slave: `Livius`, `Mary`, `Nikolete`, `Yasa` |
| `Ball infrared/Near flag` | two Proteus schematics of a near flag built with the LM324 op-amp and logic gates, without a microcontroller |
| `White line/S White line v1.0` | first version: slave on a PIC16F688 (`na_whiteLine-pic16F688`), test program on a PIC18F87K22 that shows the received code on the display (`na_pic18F87k22Code-v2.0`), Proteus schematic |
| `White line/S White line v2.0` | slave on a PIC16F688 that sends two codes when two sensors are active |
| `White line/S White line v3.0` | slave rewritten for four sensors (`Slave_wl_4sens`), Proteus schematic |
| `White line/S White line v4.0` | like v3.0, but it also checks the inputs outside the interrupt; Proteus schematic |
| `MAIN` | main program of Freeza and Yasa, described above |
| `Near Flag/PIC16F716` | `nearflag.c`: reads four analog inputs (AN0-AN3), averaging 8 readings; if the lowest is below 123 it sets RB0 high |
| `Near Flag/Arduino/nearFlagArduino` | the same idea on Arduino: inputs A0-A3, threshold 470 (about 2.3 V), output on pin 13 |
| `na_ultSfr08_ChangeAddress` | on a PIC18F87K22, changes the I²C address of an SRF08 from `old_addr` (0xE8) to `new_addr` (0xE0): to have four of them on the same bus each one needs a different address; the two values are changed in the source before compiling |
| `testVT` | test on a PIC18F458 of the 3x3 grid logic (recovery behavior): from the serial terminal (RS232, 9600 baud) you type, one number per line, the two walls, the two white line sides and the ball position, and the PIC replies with the grid and the chosen direction |
| `.github/workflows` | automatic check (gitleaks) that no secrets end up in the repository |

Each project has the source (`.c`, `.h`), the CCS project (`.ccspjt`, sometimes also `.pjt`), the compiled
firmware (`.hex`) and, where there is one, the Proteus schematic (`.DSN` or `.dsn`, with the workspace's
`.PWI`).

The names of the IR slave folders tell the variant:

| Part of the name | Meaning |
|---|---|
| `8ifr`, `12ifr`, `18ifr` | number of IR sensors used |
| `Filtro3` | each sensor in the front half is averaged with its two neighbors |
| `- +1` | the near flag comes from a nineteenth analog input instead of pin RD0 (the same goes for `Livius`) |
| `_array` | uses the `bb_ham.c` array library and discards the minimum and maximum out of 10 readings |

What changes most from one robot to another are the sensitivity coefficients of the individual sensors
(`Coef_Pos()`).

Some files have been left as they were in the original archive:

- files with `(1)` in the name are identical copies of the original (`roboSW(1).hex`, `compass(1).c`, ...);
  folders and schematics with `- Copia` are test variants;
- `ys_Config.h` in Freeza's folder and `lv_Config.h` in Yasa's are not part of the build;
- `underground.c` includes `motorDrvMary.c`, `motorDrvLivius.c` and `motorDrvNikolete.c` only in a comment:
  those files are not needed;
- the `roboSW.ccspjt` files in the `bb_18f46k22 Slave_18ifr_Filtro3` folders of `2.Prototipe` point to a
  folder that isn't here; `Ball infrared/1.Test/IFR.PWI` has no matching schematic.

## Simulation in Proteus

1. Open the schematic (`.DSN` or `.dsn`) in Proteus ISIS.
2. In the schematics the PICs point to `.cof` files (the CCS debug output) that are not in the repository:
   double-click the PIC and choose the `.hex` listed below as the *Program File*. Alternatively, compiling with
   CCS also produces the `.cof`; where name and path match, the schematic finds it on its own.
3. The PICs' clock frequencies are already set in the schematics. Start the simulation.

| Schematic | What it simulates | `.hex` to load |
|---|---|---|
| `Ball infrared/1.Test/18F87K22_1_Master/18F87K22.DSN` | test master and IR slave | PIC18F87K22: `MASTER.hex` from the same folder; PIC18F46K22: one of the `Slave.hex` files in `Ball infrared/1.Test` |
| `IFR.dsn` and `IFR - Copia.dsn` in the `bb_18f46k22 Slave_*` folders | the IR slave, with potentiometers in place of the sensors | PIC18F46K22: `Slave.hex` from the same folder |
| `Ball infrared/Near flag/Near flag.DSN`, `simulation_Near flag.DSN` | analog near flag | none, there is no microcontroller |
| `White line/S White line v1.0/na_whiteLinev4ruote.DSN` | white line slave and test PIC18F87K22 | PIC16F688: `na_whiteLine-pic16F688/na_whiteLinev1.hex`; PIC18F87K22: `na_pic18F87k22Code-v2.0/na_18fwhiteLine2.0.hex` |
| `White line/S White line v3.0/na_whiteLinev4ruote.DSN` and the same one in `v4.0` | four-sensor slave and test PIC18F87K22 | PIC16F688: `Slave_wl_4sens.hex` from the same folder; PIC18F87K22: `White line/S White line v1.0/na_pic18F87k22Code-v2.0/na_18fwhiteLine2.0.hex` |
| `testVT/Elettro.dsn` | test of the 3x3 grid from the virtual terminal | PIC18F458: `Elettro.hex` |

The main program (`MAIN`) has no Proteus schematic.

## Compiling

You need the CCS C compiler (PCWHD: PCH for the PIC18s, PCM for the PIC16s). The `.ccspjt` projects were saved
with version 5.030, the `.pjt` ones with 5.006; the file headers also mention 5.007 and 5.020. In each folder,
open the project and compile the main file (`roboSW.c`, `Slave.c`, `MASTER.c`, ...): the other `.c` files come
in through `#include`.

Some files are missing, left out on purpose because their license does not allow redistribution:

| File | Where it is needed | Where it comes from |
|---|---|---|
| `18F87K22.h`, `18F46K22.h`, `16F688.h`, `16F716.h`, `18F458.h` | all projects | CCS installation, `Devices` folder |
| `math.h`, `string.h`, `stdlib.h` | `MAIN`, `testVT` | CCS installation, `Drivers` folder |

The 4x20 LCD driver, on the other hand, is included, rewritten from scratch in 2026 with the same functions
(`lcd_init()`, `lcd_putc()`, `lcd_gotoxy()`) and the same connections (port D: E on RD0, RS on RD1, data on
RD4-RD7, R/W tied to ground, so that RD2 stays free for the buzzer: hence "D2Free"). It is the same file under
the three names the programs use: `na_lcd4x20D2Free.c` (`testVT`, `na_ultSfr08_ChangeAddress`),
`nabb_lcd4x20D2Free.c` (`MAIN`) and `na_lcd_4x20D2Free.c` (`Ball infrared/1.Test`, `White line/S White line v1.0`).

The `.hex` files in the repository are the ones compiled at the time. Those in `MAIN` are from February 2016,
so they don't contain the rewrite of `toOne()` made later (see History): to get it you have to recompile.

The sketch `Near Flag/Arduino/nearFlagArduino/nearFlagArduino.ino` opens in the Arduino IDE.

## Authors

Where a file has a header, the header names its authors; the initials are `na` (Nicola Amoroso) and `bb`
(Andrea Barbato). The following have no header: `roboSW.c`, the `Slave.c` files in the `bb_` folders,
`smartMemory.c`, `Slave_wl_4sens.c`, `nearflag.c`, `nearFlagArduino.ino` and `na_srf08.c`.

- **Andrea Barbato**: the IR slave (the `bb_18f46k22 ...` folders and the `bb_ham.c` library), the game logic
  (`virtualSpace.c`, `Movement.c`, `Play.c`, most of `utility.c` and `IFR.c`).
- **Alberto Baccarelli**: `DarkIFR()` in `IFR.c`, together with Andrea Barbato.
- **Singh Rupinder**: the I²C bus functions (`I2C.c`), the compass functions (`compass.c`) and the reading of
  the ultrasonic sensors (`showUS()` in `ultrasuoni.c`).
- **Nicola Amoroso**: the libraries with the `na_` prefix and the files with the `(C)na` header
  (configurations, `global.c`, motor drivers, power-on test, telemetry), the first version of the white line
  slave, the SRF08 address changer, the serial library `na_RS232VTf.c`. Its receive queue was rewritten in
  2026: the 2012 one was based on the CCS compiler's `ex_Sisr.c` example, which cannot be redistributed. For
  the same reason, in 2026 the 4x20 LCD driver was rewritten from scratch; at the time it was the CCS example
  LCD driver, adapted.

## History

The project dates from 2016: the versions of the main program (`MAIN` 3.1 and 3.3, compiled between 16 and 19
February) and the last change to the white line slave v4.0 (18-02-2016) are from February 2016.

Several pieces are older and carry their own date in the files:

| Piece | Date in the files |
|---|---|
| Nicola Amoroso's serial library `na_RS232VTf.c`, used in `testVT` | 2012 (receive queue rewritten in 2026) |
| Nicola Amoroso's first white line slave, the starting point of `White line` | June 2013 |
| `robo` structure in `global.c` | 03/02/2014 (na) and 01/02/2015 (bb) |
| telemetry `na_roboTelemetria.c` | March 2014 |
| array library `bb_ham.c` | from November 2014 |
| tests and prototypes of the IR slave | from 23-01 to 26-03-2015 |
| white line slave v1.0-v3.0 | January - March 2015 |
| motor drivers | updated as of 20 February 2015 |
| near flag on PIC16F716 | 21-03-2015 |
| SRF08 address changer | March - July 2015 |
| `testVT` | November 2015 |

In 2026 the code arrived on GitHub. The changes to the original code are the rewrite of `toOne()` with the
side weights, which gives the same result as the old one in every case the old one handled, and the two pieces
rewritten from scratch because they were derived from CCS examples: the serial receive queue and the display
driver.

## License

License: to be decided with the other authors. The code was written by several people and for now the
repository has no license file.
