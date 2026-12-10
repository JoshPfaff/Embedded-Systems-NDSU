// Ouija.C
// Global Variables

const unsigned char MSG0[21] = "Ouija Board         ";
const unsigned char MSG1[21] = "                    ";

unsigned int PW;
unsigned char CH;
unsigned char NEW;
unsigned char POS;

unsigned char L0, L1, L2;

// Subroutine Declarations
#include <pic18.h>

// Subroutines
#include "lcd_portd.c"

// Interrupt Service Routine
void interrupt IntServe(void)
{
   unsigned int R;

   if (TMR0IF) {
      TMR0 = 3036;        // 50ms
      RC0 = 1;            // start servo pulse
      TMR1 = -PW;         // pulse width
      TMR1IF = 0;
      TMR1ON = 1;
      TMR0IF = 0;
   }

   if (TMR1IF) {
      RC0 = 0;            // end servo pulse
      TMR1ON = 0;
      TMR1IF = 0;
   }

   if (INT0IF) {
      if (L0 == 0) {
         R = (TMR3 % 13) + 1;                    // 1..13
         CH = 'A' + R - 1;                       // A..M
         PW = 5000 + ((unsigned long)(R-1) * 20000UL) / 12UL;
         NEW = 1;
         L0 = 1;
         INT0IE = 0;
      }
      INT0IF = 0;
   }

   if (INT1IF) {
      if (L1 == 0) {
         R = (TMR3 % 13) + 1;                    // 1..13
         CH = 'N' + R - 1;                       // N..Z
         PW = 5000 + ((unsigned long)(R-1) * 20000UL) / 12UL;
         NEW = 1;
         L1 = 1;
         INT1IE = 0;
      }
      INT1IF = 0;
   }

   if (INT2IF) {
      if (L2 == 0) {
         R = TMR3 % 10;                          // 0..9
         CH = '0' + R;                           // 0..9
         PW = 5000 + ((unsigned long)R * 20000UL) / 9UL;
         NEW = 1;
         L2 = 1;
         INT2IE = 0;
      }
      INT2IF = 0;
   }

   if (TMR2IF) TMR2IF = 0;
   if (TMR3IF) TMR3IF = 0;
}

// Main Routine
void main(void)
{
   unsigned char i;

   TRISA = 0;
   TRISB = 0x87;      // RB0, RB1, RB2, RB7 inputs
   TRISC = 0;         // RC0 servo output
   TRISD = 0;
   TRISE = 0;
   ADCON1 = 0x0F;

   RC0 = 0;

   LCD_Init();
   LCD_Move(0,0); for (i=0; i<20; i++) LCD_Write(MSG0[i]);
   LCD_Move(1,0); for (i=0; i<20; i++) LCD_Write(MSG1[i]);

   Wait_ms(100);

   // Timer0: 50ms period for servo frame
   T0CON = 0x82;      // 16-bit, internal, PS=8
   TMR0 = 3036;
   TMR0ON = 1;
   TMR0IE = 1;
   TMR0IP = 1;

   // Timer1: servo pulse width timer
   T1CON = 0x81;      // internal, PS=1
   TMR1ON = 0;
   TMR1IE = 1;
   TMR1IP = 1;
   TMR1CS = 0;

   // Timer3: free-running random source
   T3CON = 0x81;      // internal, PS=1
   TMR3ON = 1;
   TMR3IE = 0;
   TMR3CS = 0;

   // Rising-edge external interrupts
   INTEDG0 = 1;
   INTEDG1 = 1;
   INTEDG2 = 1;

   INT0IF = 0;
   INT1IF = 0;
   INT2IF = 0;

   INT0IE = 1;
   INT1IE = 1;
   INT2IE = 1;

   INT1IP = 1;
   INT2IP = 1;

   PEIE = 1;
   GIE = 1;

   PW  = 5000;        // start at 0 degrees
   NEW = 0;
   POS = 0;

   L0 = 0;
   L1 = 0;
   L2 = 0;

   while(1) {

      if (NEW) {
   LCD_Move(1, POS);   // always second row
   LCD_Write(CH);
   POS += 1;
   if (POS >= 20) POS = 0;   // wrap at end of second line
   NEW = 0;
}

      if (L0 && RB0 == 0) {
         Wait_ms(20);
         if (RB0 == 0) {
            L0 = 0;
            INT0IF = 0;
            INT0IE = 1;
         }
      }

      if (L1 && RB1 == 0) {
         Wait_ms(20);
         if (RB1 == 0) {
            L1 = 0;
            INT1IF = 0;
            INT1IE = 1;
         }
      }

      if (L2 && RB2 == 0) {
         Wait_ms(20);
         if (RB2 == 0) {
            L2 = 0;
            INT2IF = 0;
            INT2IE = 1;
         }
      }

      if (RB7) {
         Wait_ms(20);
         if (RB7) {
            LCD_Move(0,0); for (i=0; i<20; i++) LCD_Write(' ');
            LCD_Move(1,0); for (i=0; i<20; i++) LCD_Write(' ');
            POS = 0;
            while(RB7);
            LCD_Move(0,0); for (i=0; i<20; i++) LCD_Write(MSG0[i]);
         }
      }
   }
}