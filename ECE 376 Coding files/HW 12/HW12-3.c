// Global Variables
#include <pic18.h>
#include <math.h>
#include "lcd_portd.c"

#define TMR0_PRELOAD 65145

volatile float t = 0.0;
volatile float x0 = 0.0, x1 = 0.0, x2 = 0.0;
volatile float y0 = 0.0, y1 = 0.0, y2 = 0.0;
volatile unsigned char sample_ready = 0;

volatile int Xdisp = 0;
volatile int Ydisp = 0;

// Interrupt Service Routine
void interrupt IntServe(void)
{
   if (TMR0IF) {
      TMR0H = (unsigned char)(TMR0_PRELOAD >> 8);
      TMR0L = (unsigned char)(TMR0_PRELOAD & 0xFF);

      x0 = 3.0 + 4.0 * sin(2.0 * t);
      y0 = 1.5 * y1 - 0.56 * y2 + 2.0 * x1 - 1.8 * x2;

      x2 = x1;
      x1 = x0;
      y2 = y1;
      y1 = y0;

      t = t + 0.01;

      Xdisp = (int)(x0 * 1000.0);
      Ydisp = (int)(y0 * 1000.0);

      sample_ready = 1;
      TMR0IF = 0;
   }
}

void main(void)
{
   ADCON1 = 0x0F;
   TRISA = 0x00;
   TRISC = 0x00;
   TRISD = 0x00;

   LCD_Init();

   LCD_Move(0,0);
   LCD_Write('X');
   LCD_Write(':');

   LCD_Move(1,0);
   LCD_Write('Y');
   LCD_Write(':');

   T0CON = 0b10000111;

   TMR0H = (unsigned char)(TMR0_PRELOAD >> 8);
   TMR0L = (unsigned char)(TMR0_PRELOAD & 0xFF);

   TMR0IF = 0;
   TMR0IE = 1;
   GIE = 1;

   while(1) {
      if (sample_ready) {
         sample_ready = 0;

         LCD_Move(0,3);
         if (Xdisp < 0) {
            LCD_Write('-');
            LCD_Out(-Xdisp, 1, 3);
         }
         else {
            LCD_Out(Xdisp, 1, 3);
         }

         LCD_Move(1,3);
         if (Ydisp < 0) {
            LCD_Write('-');
            LCD_Out(-Ydisp, 1, 3);
         }
         else {
            LCD_Out(Ydisp, 1, 3);
         }
      }
   }
}