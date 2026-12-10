// Servo.C
//
// Drive a digital servo motor using Timer0 and Timer1 interrupts
//
// Yellow = signal
// Red    = +5V
// Black  = 0V
//
// Timer0: starts a new pulse every 50 ms
// Timer1: clears the signal after PW counts
//
// PW = 5000 counts  -> 0.5 ms
// PW = 15000 counts -> 1.5 ms
// PW = 25000 counts -> 2.5 ms
//
// Servo sweeps:
// 0.5 ms to 2.5 ms in 5 seconds
// 2.5 ms to 0.5 ms in 5 seconds
// repeat forever

// Global Variables

const unsigned char MSG0[21] = "Servo.C             ";
const unsigned char MSG1[21] = "PW=                 ";

unsigned int PW;        // pulse width in Timer1 counts (100 ns/count)
unsigned char FLAG;     // set once every 50 ms by Timer0
unsigned char DIR;      // 0 = increasing, 1 = decreasing

// Subroutine Declarations
#include <pic18.h>

// Subroutines
#include "lcd_portd.c"

// High-priority service
void interrupt IntServe(void)
{
   if (TMR0IF) {
      // reload Timer0 for 50 ms
      // 50 ms / 100 ns = 500000 counts
      // with PS = 8, Timer0 counts every 0.8 us
      // needed counts = 50 ms / 0.8 us = 62500
      // preload = 65536 - 62500 = 3036
      TMR0 = 3036;

      // start servo pulse
      RC0 = 1;

      // set up Timer1 for pulse width PW
      // Timer1 uses PS = 1, so 1 count = 100 ns
      TMR1 = -PW;
      TMR1IF = 0;
      TMR1ON = 1;

      FLAG = 1;     // tell main that one 50 ms frame occurred
      TMR0IF = 0;
   }

   if (TMR1IF) {
      // end of servo pulse
      RC0 = 0;
      TMR1ON = 0;
      TMR1IF = 0;
   }

   if (TMR2IF) {
      TMR2IF = 0;
   }

   if (TMR3IF) {
      TMR3IF = 0;
   }
}

// Main Routine
void main(void)
{
   unsigned char i;

   TRISA = 0;
   TRISB = 0;
   TRISC = 0;      // RC0 will be servo output
   TRISD = 0;
   TRISE = 0;
   ADCON1 = 0x0F;

   RC0 = 0;

   LCD_Init();

   LCD_Move(0,0);  for(i=0; i<20; i++) LCD_Write(MSG0[i]);
   LCD_Move(1,0);  for(i=0; i<20; i++) LCD_Write(MSG1[i]);

   Wait_ms(100);

   // --------------------------------
   // Timer0 setup: interrupt every 50 ms
   //
   // internal clock, 16-bit, PS = 8
   // T0CON = 0x82
   // --------------------------------
   T0CON = 0x82;
   TMR0ON = 1;
   TMR0IE = 1;
   TMR0IP = 1;

   // preload for 50 ms
   TMR0 = 3036;

   // --------------------------------
   // Timer1 setup: one-shot pulse width timer
   //
   // internal clock, PS = 1
   // 1 count = 100 ns
   // T1CON = 0x81
   // --------------------------------
   T1CON = 0x81;
   TMR1ON = 0;      // keep off until Timer0 starts pulse
   TMR1IE = 1;
   TMR1IP = 1;
   TMR1CS = 0;

   PEIE = 1;
   GIE  = 1;

   // Initial pulse width = 0.5 ms
   // 0.5 ms / 100 ns = 5000 counts
   PW = 5000;

   // DIR = 0 means increasing
   DIR = 0;

   FLAG = 0;

   while(1) {

      if (FLAG) {
         FLAG = 0;

         // update pulse width once every 50 ms
         // Need to go from 0.5 ms to 2.5 ms in 5 s
         //
         // total change = 25000 - 5000 = 20000 counts
         // number of 50 ms steps in 5 s = 5000 / 50 = 100 steps
         // step size = 20000 / 100 = 200 counts
         //
         // 200 counts = 20 us per step

         if (DIR == 0) {
            PW += 200;
            if (PW >= 25000) {
               PW = 25000;
               DIR = 1;
            }
         }
         else {
            PW -= 200;
            if (PW <= 5000) {
               PW = 5000;
               DIR = 0;
            }
         }

         LCD_Move(1,3);
         LCD_Out(PW, 5, 0);
      }
   }
}