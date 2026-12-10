// Global Variables
unsigned char PIXEL @ 0x000;

// EXACT 20 characters — no null terminator
const unsigned char MSG0[20] = {
'F','L','A','S','H','L','I','G','H','T','.','C',
' ',' ',' ',' ',' ',' ',' ',' '
};

unsigned char TABLE[4] = {1, 2, 4, 8};

// Subroutine Declarations
#include <pic18.h>
#include "LCD_PortD.C"

// ---------------- NeoPixel driver ----------------
void NeoPixel_Display(unsigned char REDv,
                      unsigned char GREENv,
                      unsigned char BLUEv)
{
   PIXEL = GREENv;   asm(" call Pixel_8 ");
   PIXEL = REDv;     asm(" call Pixel_8 ");
   PIXEL = BLUEv;    asm(" call Pixel_8 ");
   asm(" return");

#asm
Pixel_8:
    call Pixel_1
    call Pixel_1
    call Pixel_1
    call Pixel_1
    call Pixel_1
    call Pixel_1
    call Pixel_1
    call Pixel_1
    return

Pixel_1:
    bsf     ((c:3971)),0
    nop
    btfss   ((c:0000)),7
    bcf     ((c:3971)),0
    rlncf   ((c:0000)),F
    nop
    nop
    bcf     ((c:3971)),0
    return
#endasm
}

// ---------------- Keypad scan ----------------
char GetKey(void)
{
   int i;
   unsigned char RESULT;

   TRISC = 0xF8;
   RESULT = 0xFF;

   PORTC = 4;
   for (i=0; i<100; i++);
   if (RC6) RESULT = 1;
   if (RC5) RESULT = 4;
   if (RC4) RESULT = 7;
   if (RC3) RESULT = 10;   // ENTER

   PORTC = 2;
   for (i=0; i<100; i++);
   if (RC6) RESULT = 2;
   if (RC5) RESULT = 5;
   if (RC4) RESULT = 8;
   if (RC3) RESULT = 0;

   PORTC = 1;
   for (i=0; i<100; i++);
   if (RC6) RESULT = 3;
   if (RC5) RESULT = 6;
   if (RC4) RESULT = 9;
   if (RC3) RESULT = 11;   // BACKSPACE

   if (RB0) RESULT = 12;
   if (RB1) RESULT = 13;
   if (RB2) RESULT = 14;
   if (RB3) RESULT = 15;
   if (RB4) RESULT = 16;

   PORTC = 0;
   return RESULT;
}

char ReadKey(void)
{
   char X, Y;

   do { X = GetKey(); } while (X > 20);
   do { Y = GetKey(); } while (Y < 20);

   Wait_ms(100);
   return X;
}

// ---------------- MAIN ----------------
void main(void)
{
   unsigned int i;
   unsigned int X = 0;   // typing buffer
   unsigned int Y = 0;   // displayed value
   unsigned char TEMP;

   TRISA = 0;
   TRISB = 0xFF;
   TRISC = 0;
   TRISD = 0;
   TRISE = 0;

   PORTB = 0;
   PORTC = 0;
   PORTD = 0;
   PORTE = 0;

   ADCON1 = 0x0F;

   LCD_Init();
   TRISD0 = 0;

   // ---- Print title ONCE ----
   LCD_Move(0,0);
   for (i=0; i<20; i++) LCD_Write(MSG0[i]);

   // ---- Label line ----
   LCD_Move(1,0);
   LCD_Write('V'); LCD_Write('a'); LCD_Write('l'); LCD_Write(':'); LCD_Write(' ');

   while(1)
{
   TEMP = ReadKey();

   // ---------------- DIGIT PRESSED ----------------
   if (TEMP < 10)
   {
      X = (X * 10) + TEMP;
      if (X > 255) X = 255;

      // ?? LIVE DISPLAY OF TYPED NUMBER
      LCD_Move(1,5);
      LCD_Out(X, 3, 0);
      LCD_Write(' ');
      LCD_Write(' ');
      LCD_Write(' ');
   }

   // ---------------- ENTER PRESSED ----------------
   if (TEMP == 10)
   {
      Y = X;
      X = 0;

      // update NeoPixels
      for (i = 0; i < 12; i++)
         NeoPixel_Display((unsigned char)Y,
                          (unsigned char)Y,
                          (unsigned char)Y);

      // optional: clear typing field after enter
      LCD_Move(1,5);
      LCD_Write(' ');
      LCD_Write(' ');
      LCD_Write(' ');
   }

   // ---------------- BACKSPACE ----------------
   if (TEMP == 11)
   {
      X = X / 10;

      // ?? update display after delete
      LCD_Move(1,5);
      LCD_Out(X, 3, 0);
      LCD_Write(' ');
      LCD_Write(' ');
      LCD_Write(' ');
   }
}
}
