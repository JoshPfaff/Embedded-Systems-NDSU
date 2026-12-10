// Chord.C
// Global Variables

const unsigned char MSG0[21] = "Chord.C             ";
const unsigned char MSG1[21] = "                    ";

const unsigned int C3      = 38223;   // 130.81 Hz
const unsigned int CSharp3 = 36078;   // 138.59 Hz
const unsigned int DSharp3 = 32142;   // 155.56 Hz

volatile unsigned char D3_Count = 0;

// Subroutine Declarations
#include <pic18.h>

// Subroutines
#include "lcd_portd.c"

// Interrupt Service Routine
void interrupt IntServe(void)
{
   // Timer0 -> RC0 -> C3 -> Button RB0
   if (TMR0IF) {
      TMR0 = -C3;
      if (RB0) RC0 = !RC0;
      TMR0IF = 0;
   }

   // Timer1 -> RC1 -> C#3 -> Button RB1
   if (TMR1IF) {
      TMR1 = -CSharp3;
      if (RB1) RC1 = !RC1;
      TMR1IF = 0;
   }

   // Timer2 -> RC2 -> D3 -> Button RB2
   if (TMR2IF) {
      if (RB2) {
         D3_Count += 1;
         if (D3_Count >= 14) {
            RC2 = !RC2;
         }
      }
      TMR2IF = 0;
   }

   // Timer3 -> RC3 -> D#3 -> Button RB3
   if (TMR3IF) {
      TMR3 = -DSharp3;
      if (RB3) RC3 = !RC3;
      TMR3IF = 0;
   }
}

// Main Routine
void main(void)
{
   unsigned char i;

   TRISA = 0;
   TRISB = 0xFF;
   TRISC = 0;
   TRISD = 0;
   TRISE = 0;
   ADCON1 = 0x0F;

   PORTC = 0x00;

   LCD_Init();

   LCD_Move(0,0);
   for (i=0; i<20; i++) LCD_Write(MSG0[i]);

   LCD_Move(1,0);
   for (i=0; i<20; i++) LCD_Write(MSG1[i]);

   Wait_ms(100);

   // Timer0 for C3
   T0CS = 0;
   T0CON = 0x88;
   TMR0 = -C3;
   TMR0IF = 0;
   TMR0IE = 1;
   TMR0IP = 1;

   // Timer1 for C#3
   TMR1CS = 0;
   T1CON = 0x81;
   TMR1 = -CSharp3;
   TMR1IF = 0;
   TMR1IE = 1;
   TMR1IP = 1;

   // Timer2 for D3
   // 14 * 152 * 16 = 34048
   T2CON = 0x7C;
   PR2   = 151;
   TMR2IF = 0;
   TMR2IE = 1;
   TMR2IP = 1;
   D3_Count = 0;

   // Timer3 for D#3
   TMR3CS = 0;
   T3CON = 0x81;
   TMR3 = -DSharp3;
   TMR3IF = 0;
   TMR3IE = 1;
   TMR3IP = 1;

   // Turn on all interrupts
   PEIE = 1;
   GIE = 1;

   while(1) {
   }
}