// Global Variables
const unsigned char MSG0[20] = "Egg Timer          ";

// Subroutine Declarations
#include <pic18.h>

// Subroutines
#include "lcd_portd.c"

// Main Routine
void main(void)
{
   unsigned int i;
   unsigned int TIME;     // TIME

   TRISA = 0;
   TRISB = 0xFF;          // RB0/RB1 inputs
   TRISC = 0;             // PORTC output
   TRISD = 0;
   TRISE = 0;
   ADCON1 = 0x0F;

   LCD_Init();                            // initialize the LCD
   LCD_Move(0,0);  for (i=0; i<20; i++) LCD_Write(MSG0[i]);

   TIME = 0;

   while(1)
   {
      if (RB0 == 1) {
         TIME = 50;                       // set to 5.0 seconds
         while (RB0 == 1) ;               // wait for release
      }

      if (RB1 == 1) {
         TIME = 100;                      // set to 10.0 seconds
         while (RB1 == 1) ;               // wait for release
      }

      if (TIME > 0)  PORTC = 0xFF;
      else           PORTC = 0x00;

      LCD_Move(1,0);
      LCD_Out(TIME, 4, 1);                // prints as 000.0

      Wait_ms(100);

      if (TIME > 0) TIME = TIME - 1;
      else          TIME = 0;
   }
}
