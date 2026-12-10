// Global Variables
const unsigned char MSG0[20] = "N:              ";   // 16 chars padded
const unsigned char MSG1[20] = "Win:            ";   // 16 chars padded

// Subroutine Declarations
#include <pic18.h>

// Subroutines
#include "lcd_portd.c"

// 220 Hz beep for 0.1 second on RA1
// 220 Hz period = 4.545 ms, half-period = 2.273 ms
// 0.1 s contains 22 cycles => 44 half-period toggles
void Beep_220Hz_100ms(void)
{
   unsigned int k, j;

   for(k = 0; k < 44; k++) {         // 44 half-periods = 22 cycles = 0.1s
      RA1 = !RA1;
      for(j = 0; j < 1416; j++);     // tuned from your measurement (~220 Hz)
   }
   RA1 = 0;
}

// Update LCD + PORTC light (BALL = 0..7)
void Display(unsigned int N, unsigned int BALL)
{
   // Show N (die roll) as 1..8 on first row
   LCD_Move(0,5);
   LCD_Out(N + 1, 1, 0);

   // Show Winning number (final LED position) as 1..8 on second row
   LCD_Move(1,5);
   LCD_Out(BALL + 1, 1, 0);

   // One-hot LED output on PORTC
   PORTC = (unsigned char)(1 << BALL);
}

// Roll an 8-sided die when RB0 is pressed (ACTIVE-HIGH button)
unsigned int Roll_Die(void)
{
   unsigned int N = 0;

   while(RB0 == 0);                  // wait for press
   while(RB0 == 1) N = (N + 1) % 8;  // change N while button is held
   return N;                         // 0..7
}

// Main Routine
void main(void)
{
   unsigned int i, steps;
   unsigned int N, BALL;

   TRISA = 0;        // RA1 beep output
   TRISB = 0xFF;     // RB0 input
   TRISC = 0;        // PORTC LEDs
   TRISD = 0;        // LCD data port (per lcd_portd.c)
   TRISE = 0;
   ADCON1 = 0x0F;

   LCD_Init();

   // Write headers (correct rows)
   LCD_Move(0,0);  for(i=0; i<16; i++) LCD_Write(MSG0[i]);  // N:
   LCD_Move(1,0);  for(i=0; i<16; i++) LCD_Write(MSG1[i]);  // Win:

   BALL = 0;        // start LED at RC0
   N = 0;
   Display(N, BALL);

   while(1)
   {
      N = Roll_Die();         // 0..7
      steps = 32 + N;         // shift left 32+N times

      for(i = 0; i < steps; i++)
      {
         BALL = (BALL + 1) % 8;     // shift left (wrap)
         Display(N, BALL);

         Beep_220Hz_100ms();        // beep each step
         Wait_ms(100);              // 100ms/step
      }

      // Final display already shows N and Win
   }
}
