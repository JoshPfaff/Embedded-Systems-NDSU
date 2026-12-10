// Global Variables
const unsigned char MSG0[20] = "REF:             ";
const unsigned char MSG1[20] = "STEP:            ";

// Subroutine Declarations
#include <pic18.h>
#include "LCD_PortD.C"

// Stepper outputs now on PORTC bits 0..3
unsigned char TABLE[4] = {1, 2, 4, 8};

// -------------------- Keypad on PORTA --------------------
// Assumed wiring:
// Columns driven: RA2, RA1, RA0  (3 columns)
// Rows read:      RA6, RA5, RA4, RA3 (4 rows)
//
// Your original mapping preserved:
// Col=4 -> 1/4/7/10
// Col=2 -> 2/5/8/0
// Col=1 -> 3/6/9/11
//
// Return codes:
// 0..9 digits, 10=ENTER, 11=BACKSPACE, 0xFF=no key
unsigned char GetKey(void)
{
   int i;
   unsigned char RESULT;

   // RA0..RA2 outputs (columns), RA3..RA7 inputs (rows/unused)
   TRISA = 0xF8;        // 11111000b
   RESULT = 0xFF;

   // Column 2 (RA2 high)
   PORTA = 0x04;
   for (i=0; i<100; i++);
   if (RA6) RESULT = 1;
   if (RA5) RESULT = 4;
   if (RA4) RESULT = 7;
   if (RA3) RESULT = 10;

   // Column 1 (RA1 high)
   PORTA = 0x02;
   for (i=0; i<100; i++);
   if (RA6) RESULT = 2;
   if (RA5) RESULT = 5;
   if (RA4) RESULT = 8;
   if (RA3) RESULT = 0;

   // Column 0 (RA0 high)
   PORTA = 0x01;
   for (i=0; i<100; i++);
   if (RA6) RESULT = 3;
   if (RA5) RESULT = 6;
   if (RA4) RESULT = 9;
   if (RA3) RESULT = 11;

   // Optional extra buttons still on PORTB
   if (RB0) RESULT = 12;
   if (RB1) RESULT = 13;
   if (RB2) RESULT = 14;
   if (RB3) RESULT = 15;
   if (RB4) RESULT = 16;

   PORTA = 0x00;
   return RESULT;
}

char ReadKey(void)
{
   char X, Y;
   do {
      X = GetKey();
   } while (X > 20);

   do {
      Y = GetKey();
   } while (Y < 20);

   Wait_ms(100);  // debounce
   return X;
}

// -------------------- Main Routine --------------------
void main(void)
{
   unsigned int i;
   int X, TEMP;
   int REF, STEP;

   // Keypad uses PORTA now:
   // We'll set TRISA inside GetKey() each scan, but initialize safe:
   TRISA = 0xF8;

   TRISB = 0xFF;        // buttons
   TRISD = 0x00;        // LCD
   TRISE = 0x00;

   // Stepper uses PORTC now: RC0..RC3 outputs
   TRISC = 0xF0;        // 11110000b -> RC0..RC3 outputs, RC4..RC7 inputs

   PORTA = PORTB = PORTC = PORTD = PORTE = 0;
   ADCON1 = 15;

   LCD_Init();
   LCD_Move(0,0); for (i=0; i<20; i++) LCD_Write(MSG0[i]);
   LCD_Move(1,0); for (i=0; i<20; i++) LCD_Write(MSG1[i]);
   Wait_ms(100);
 
   X = 0;
   STEP = 0;

   while(1)
   {
      TEMP = ReadKey();

      if (TEMP < 10) X = (X * 10) + TEMP;

      if (TEMP == 10)
      {
         REF = X;

         while (REF != STEP)
         {
            if (STEP < REF) STEP += 1;
            if (STEP > REF) STEP -= 1;

            // Stepper output moved to PORTC (RC0..RC3)
            PORTC = TABLE[STEP % 4];

            LCD_Move(0,8); LCD_Out(REF, 3, 0);
            LCD_Move(1,8); LCD_Out(STEP, 3, 0);

            Wait_ms(200);
         }

         X = 0;
      }

      if (TEMP == 11)
      {
         X = X / 10;
      }

      LCD_Move(0,8); LCD_Out(X, 3, 0);
      LCD_Move(1,8); LCD_Out(STEP, 3, 0);

      Wait_ms(100);
   }
}
