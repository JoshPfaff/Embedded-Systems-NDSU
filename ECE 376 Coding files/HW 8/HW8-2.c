// Reflex.C
//
// Measures reflex time.
// Press RB0 to start.
// Wait 3.0 to 7.0 seconds (pseudo-random).
// Turn on PORTA lights.
// Then count TIME in 1ms loops until RB0 is pressed again.
// Display TIME as XX.XXX (seconds) on LCD and send same to serial.

const unsigned char MSG0[21] = "Reflex.C            ";

// Subroutine Declarations
#include <pic18.h>

// Subroutines
#include "lcd_portd.c"

// Main Routine
void main(void)
{
   unsigned int DELAY;
   unsigned int TIME;
   unsigned int i, j;

   unsigned int SEC;
   unsigned int MS;

   TRISA = 0;        // PORTA outputs (lights)
   TRISB = 0xFF;     // PORTB inputs (RB0 button)
   TRISC = 0;
   TRISD = 0;
   TRISE = 0;

   ADCON1 = 0x0F;    // all digital

   LCD_Init();                  // initialize the LCD
   LCD_Move(0,0);
   for (i=0; i<20; i++) LCD_Write(MSG0[i]);

   // Initialize Serial Port to 9600 baud (same style as your template)
   TRISC = TRISC | 0xC0;
   TXIE = 0;
   RCIE = 0;
   BRGH = 0;
   BRG16 = 1;
   SYNC = 0;
   SPBRG = 255;
   TXSTA = 0x22;
   RCSTA = 0x90;

   PORTA = 0x00;

   while(1)
   {
      // wait for RB0 press to start
      while(RB0 == 0);
      while(RB0 == 1);      // release

      // pseudo-random wait 3..7 seconds
      TIME = 0;
      for(i=0; i<5000; i++) { TIME++; }
      DELAY = 3000 + (TIME % 4001);
      for(i=0; i<DELAY; i++) Wait_ms(1);

      // turn on lights
      PORTA = 0xFF;

      // make sure button is released before timing starts
      while(RB0 == 0);

      // measure reflex time in ms
      TIME = 0;
      while(RB0 == 1)
      {
         Wait_ms(1);
         TIME++;
      }
      while(RB0 == 0);      // release

      // turn off lights
      PORTA = 0x00;

// convert ms -> XX.XXX seconds
SEC = TIME / 1000;     // seconds
MS  = TIME % 1000;     // 0..999

// ---------- LCD output: Time: XX.XXX ----------
LCD_Move(1,0);
LCD_Write('T'); LCD_Write('i'); LCD_Write('m'); LCD_Write('e'); LCD_Write(':'); LCD_Write(' ');

// seconds (2 digits)
LCD_Out(SEC, 2, 0);
LCD_Write('.');

// milliseconds (ALWAYS 3 digits, ZERO padded)
LCD_Write('0' + (MS / 100));          // hundreds
LCD_Write('0' + ((MS / 10) % 10));    // tens
LCD_Write('0' + (MS % 10));           // ones

// ---------- Serial output: XX.XXX ----------
SCI_Out(SEC, 2, 0);
while(TXIF == 0); TXREG = '.';
while(TXIF == 0); TXREG = ('0' + (MS / 100));
while(TXIF == 0); TXREG = ('0' + ((MS / 10) % 10));
while(TXIF == 0); TXREG = ('0' + (MS % 10));
SCI_CRLF();

      Wait_ms(300);
   }
}