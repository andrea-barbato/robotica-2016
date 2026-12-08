//////////////////////////////////////////////////////////////////////////////
// nabb_lcd4x20D2Free.c - display LCD di testo 4x20 (controller HD44780 o compatibile)
//
// Scritto da zero al posto del driver che usavamo, che era quello d'esempio del compilatore CCS
// (la sua licenza non ne permette la distribuzione). Stesse funzioni e stessi collegamenti: i
// programmi restano come sono.
//
//   lcd_init()       da chiamare una volta, prima di tutto il resto
//   lcd_putc(c)      scrive c dove sta il cursore; anche printf(lcd_putc, "...")
//                      '\f' pulisce il display e torna in alto a sinistra
//                      '\n' va all'inizio della riga sotto (dalla quarta torna alla prima)
//                      '\b' sposta il cursore indietro di una posizione
//   lcd_gotoxy(x,y)  sposta il cursore: colonna x da 1 a 20, riga y da 1 a 4
//
// "D2Free": il pin R/W del display va a massa, così RD2 resta libero (sulle schede c'è il buzzer,
// su RD3 il led). Al display si scrive soltanto: il tempo di ogni comando si aspetta, non si legge.
//
//   RD0 -> E     RD1 -> RS     R/W -> massa
//   RD4 -> D4    RD5 -> D5     RD6 -> D6     RD7 -> D7      (D0-D3 del display non collegati)
//
// Per altri pin: definire LCD_E, LCD_RS, LCD_D4 ... LCD_D7 prima dell'#include.
//////////////////////////////////////////////////////////////////////////////

#ifndef LCD_E
   #define LCD_E   PIN_D0
#endif
#ifndef LCD_RS
   #define LCD_RS  PIN_D1
#endif
#ifndef LCD_D4
   #define LCD_D4  PIN_D4
   #define LCD_D5  PIN_D5
   #define LCD_D6  PIN_D6
   #define LCD_D7  PIN_D7
#endif

#define LCD_RIGHE  4

int8 lcd_riga = 1;               // riga del cursore, per '\n'

// Quattro bit (i bassi di n) sulle linee D4-D7, poi un impulso su E: il display li legge quando E
// torna basso.
void lcd_nibble(int8 n)
{
   output_bit(LCD_D4, bit_test(n, 0));
   output_bit(LCD_D5, bit_test(n, 1));
   output_bit(LCD_D6, bit_test(n, 2));
   output_bit(LCD_D7, bit_test(n, 3));
   output_high(LCD_E);
   delay_us(1);
   output_low(LCD_E);
   delay_us(1);
}

// Un byte in due metà, prima l'alta. dato=0: comando; dato=1: carattere. Poi l'attesa che serve al
// display per eseguirlo: pulire e tornare all'inizio vogliono fino a 1,52 ms, il resto 37 us.
void lcd_scrivi(int1 dato, int8 b)
{
   output_bit(LCD_RS, dato);
   lcd_nibble(b >> 4);
   lcd_nibble(b & 0x0F);
   if (!dato && b <= 0x03)
      delay_ms(2);
   else
      delay_us(50);
}

void lcd_init(void)
{
   int8 i;
   output_low(LCD_E);
   output_low(LCD_RS);
   delay_ms(50);                 // il display si accende dopo il PIC: almeno 40 ms
   for (i = 0; i < 3; i++) {     // tre volte "8 bit": uno stato noto, comunque fosse rimasto
      lcd_nibble(0x03);
      delay_ms(5);
   }
   lcd_nibble(0x02);             // da qui si parla a 4 bit
   delay_us(100);
   lcd_scrivi(0, 0x28);          // 4 bit, 2 righe di memoria (il 4x20 le mostra come 4), caratteri 5x8
   lcd_scrivi(0, 0x0C);          // display acceso, cursore nascosto
   lcd_scrivi(0, 0x01);          // pulito
   lcd_scrivi(0, 0x06);          // dopo ogni carattere il cursore va a destra
   lcd_riga = 1;
}

// Nella memoria del display le righe 1 e 3 sono di seguito (0x00, 0x14), come le righe 2 e 4 (0x40, 0x54).
void lcd_gotoxy(int8 x, int8 y)
{
   int8 inizio;
   switch (y) {
      case 2:  inizio = 0x40; break;
      case 3:  inizio = 0x14; break;
      case 4:  inizio = 0x54; break;
      default: inizio = 0x00; y = 1; break;
   }
   lcd_riga = y;
   lcd_scrivi(0, 0x80 | (inizio + x - 1));
}

void lcd_putc(char c)
{
   switch (c) {
      case '\f':
         lcd_scrivi(0, 0x01);
         lcd_riga = 1;
         break;
      case '\n':
         lcd_gotoxy(1, lcd_riga % LCD_RIGHE + 1);
         break;
      case '\b':
         lcd_scrivi(0, 0x10);
         break;
      default:
         lcd_scrivi(1, c);
         break;
   }
}
