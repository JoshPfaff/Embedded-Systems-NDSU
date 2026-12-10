// Global Variables
const unsigned char MSG0[20] = "Tempo Beep          ";
const unsigned char MSG1[20] = "N=    T=      ms    ";

// Subroutine Declarations
#include <pic18.h>
#include "lcd_portd.c"

volatile unsigned int MS = 0;         // 1 ms counter
unsigned int PERIOD_MS;               // time between beeps in ms
unsigned char N;                      // tempo in beats per minute

// --------------------------------------------------
// Timer2 Interrupt Service Routine
// --------------------------------------------------
void interrupt IntServe(void)
{
   if (TMR2IF)
   {
      MS++;            // increment every 1 ms
      TMR2IF = 0;
   }
}

// --------------------------------------------------
// Simple beep routine for a speaker on RA1
// Produces about a 500 Hz beep for 100 ms
// --------------------------------------------------
void Beep(void)
{
   unsigned char i;

   for (i = 0; i < 100; i++)
   {
      RA1 = 1;
      Wait_ms(1);
      RA1 = 0;
      Wait_ms(1);
   }

   RA1 = 0;
}

// --------------------------------------------------
// Generate random tempo from 50 to 100
// Uses ADC noise from AN0
// --------------------------------------------------
unsigned char RandomTempo(void)
{
   unsigned int X;

   ADCON0 = 0x01;      // turn on A/D, select AN0
   GODONE = 1;
   while (GODONE);

   X = ADRESH;
   X = (X << 8) | ADRESL;

   return (X % 51) + 50;   // 50..100
}

// --------------------------------------------------
// Main Routine
// --------------------------------------------------
void main(void)
{
   unsigned char i;

   // Port setup
   TRISA = 0x01;       // RA0 input for ADC, RA1 output for speaker
   TRISB = 0xFF;
   TRISC = 0;
   TRISD = 0;
   TRISE = 0;
   ADCON1 = 0x0E;      // AN0 analog, rest digital
   ADCON2 = 0x85;      // right justify, suitable Tad
   RA1 = 0;

   // Timer2 setup for 1 ms interrupts
   // prescaler = 1:4
   // postscaler = 1:10
   // PR2 = 249
   PR2 = 249;
   T2CON = 0x49;       // postscale 1:10, TMR2ON=0 for now, prescale 1:4
   TMR2IF = 0;
   TMR2IE = 1;
   PEIE = 1;
   GIE = 1;
   TMR2ON = 1;

   // LCD
   LCD_Init();
   LCD_Move(0,0);
   for (i=0; i<20; i++) LCD_Write(MSG0[i]);

   LCD_Move(1,0);
   for (i=0; i<20; i++) LCD_Write(MSG1[i]);

   // Generate random tempo N from 50..100
   N = RandomTempo();

   // Time between beeps in ms
   PERIOD_MS = 60000 / N;

   // Display N and period
   LCD_Move(1,2);
   LCD_Out(N, 3, 0);

   LCD_Move(1,8);
   LCD_Out(PERIOD_MS, 5, 0);

   while (1)
   {
      if (MS >= PERIOD_MS)
      {
         MS = 0;
         Beep();
      }
   }
}