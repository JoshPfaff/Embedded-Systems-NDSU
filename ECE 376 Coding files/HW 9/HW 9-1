// Global Variables
const unsigned int DSH3 = 125;   // D#3 ˜ 155.0 Hz for Fosc = 40 MHz

const unsigned char MSG0[20] = "T2 Piano            ";
const unsigned char MSG1[20] = "PR2 =               ";

// Subroutine Declarations
#include <pic18.h>
#include "lcd_portd.c"

void interrupt IntServe(void)
{
   if (TMR2IF)
   {
      if (RB0)          // only play when RB0 is pressed
         RA1 = !RA1;    // toggle speaker pin
      else
         RA1 = 0;       // silence when button not pressed

      TMR2IF = 0;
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

   RA1 = 0;

   // Timer2 Initialize
   // TOUTPS3:TOUTPS0 = 1111 = 1:16 postscale
   // TMR2ON = 1
   // T2CKPS1:T2CKPS0 = 10 = 1:16 prescale
   T2CON = 0x7E;     // 0111 1110
   PR2 = DSH3;
   TMR2IF = 0;
   TMR2IE = 1;
   PEIE = 1;
   GIE = 1;

   LCD_Init();
   LCD_Move(0,0);  
   for (i=0; i<20; i++) LCD_Write(MSG0[i]);

   LCD_Move(1,0);  
   for (i=0; i<20; i++) LCD_Write(MSG1[i]);

   while(1)
   {
      LCD_Move(1,6);
      LCD_Out(PR2, 3, 0);
   }
}