# robotica-2016

Firmware dei robot costruiti alle superiori (2014-2016): robot che cercano una palla a infrarossi in un
campo delimitato da linee bianche. Microcontrollori PIC (18F46K22, 18F87K22, 16F688, 16F716) programmati
in C con il compilatore CCS, circuiti simulati in Proteus ISIS; un sensore anche su Arduino.

| Cartella | Cosa contiene |
|---|---|
| `Ball infrared/` | schede slave che trovano la palla con 8, 12 o 18 sensori IR: test, prototipi per robot (Livius, Mary, Nikolete, Yasa), release |
| `White line/` | schede slave che vedono le linee bianche del campo (v1.0 → v4.0) |
| `MAIN/` | programma principale di gioco dei robot Freeza e Yasa |
| `Near Flag/` | sensore di vicinanza della palla, su PIC16F716 e su Arduino |
| `na_ultSfr08_ChangeAddress/` | cambio indirizzo I²C dei sensori a ultrasuoni SRF08 |
| `testVT/` | prova della telemetria su seriale RS232 |

Ogni progetto ha il sorgente (`.c`, `.h`), il progetto CCS (`.ccspjt`, `.pjt`), il firmware compilato (`.hex`)
e, dove c'è, lo schema per la simulazione in Proteus (`.DSN`, `.PWI`).

**Per compilare** servono i file del compilatore CCS non inclusi qui, perché la loro licenza non ne permette la
ridistribuzione: gli header dei PIC (`18F87K22.h`, `16F688.h`, …) e il driver del display LCD 4x20
(`na_lcd4x20D2Free.c` e varianti, derivato dall'esempio CCS).

## Autori

Andrea Barbato, con Alberto Baccarelli e Singh Rupinder; le librerie con prefisso `na_` e parte del codice
comune sono di Nicola Amoroso. Ogni file indica i suoi autori nell'intestazione.
