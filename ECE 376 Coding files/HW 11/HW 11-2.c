// Global Variables
const unsigned char MSG0[21] = "Timer1 Compare     ";
const unsigned char BLANK[21] = "                    ";

const unsigned int A3 = 22727;   // 220.00 Hz
const unsigned int B3 = 20248;   // 246.94 Hz
const unsigned int C4 = 19111;   // 261.63 Hz
const unsigned int D4 = 17026;   // 293.66 Hz
const unsigned int E4 = 15169;   // 329.63 Hz
const unsigned int F4 = 14317;   // 349.23 Hz
const unsigned int G4 = 12755;   // 392.00 Hz
const unsigned int A4 = 11364;   // 440.00 Hz

unsigned int N;
unsigned char PLAY;

// Subroutine Declarations
#include <pic18.h>

// Subroutines
#include "lcd_portd.c"

//-------------------------------------
// Write 20-character message to LCD row
//-------------------------------------
void LCD_Line(unsigned char row, const unsigned char *text)
{
   unsigned char i;
   LCD_Move(row,0);
   for (i=0; i<20; i++) LCD_Write(text[i]);
}

//-------------------------------------
// Display current note
//-------------------------------------
void Show_Note(unsigned char key)
{
   LCD_Move(1,0);

   // clear line
   LCD_Line(1, BLANK);
   LCD_Move(1,0);

   if (key == 0x01) {
      LCD_Write('A'); LCD_Write('3'); LCD_Write(' ');
      LCD_Write('2'); LCD_Write('2'); LCD_Write('0'); LCD_Write('H'); LCD_Write('z');
   }
   else if (key == 0x02) {
      LCD_Write('B'); LCD_Write('3'); LCD_Write(' ');
      LCD_Write('2'); LCD_Write('4'); LCD_Write('7'); LCD_Write('H'); LCD_Write('z');
   }
   else if (key == 0x04) {
      LCD_Write('C'); LCD_Write('4'); LCD_Write(' ');
      LCD_Write('2'); LCD_Write('6'); LCD_Write('2'); LCD_Write('H'); LCD_Write('z');
   }
   else if (key == 0x08) {
      LCD_Write('D'); LCD_Write('4'); LCD_Write(' ');
      LCD_Write('2'); LCD_Write('9'); LCD_Write('4'); LCD_Write('H'); LCD_Write('z');
   }
   else if (key == 0x10) {
      LCD_Write('E'); LCD_Write('4'); LCD_Write(' ');
      LCD_Write('3'); LCD_Write('3'); LCD_Write('0'); LCD_Write('H'); LCD_Write('z');
   }
   else if (key == 0x20) {
      LCD_Write('F'); LCD_Write('4'); LCD_Write(' ');
      LCD_Write('3'); LCD_Write('4'); LCD_Write('9'); LCD_Write('H'); LCD_Write('z');
   }
   else if (key == 0x40) {
      LCD_Write('G'); LCD_Write('4'); LCD_Write(' ');
      LCD_Write('3'); LCD_Write('9'); LCD_Write('2'); LCD_Write('H'); LCD_Write('z');
   }
   else if (key == 0x80) {
      LCD_Write('A'); LCD_Write('4'); LCD_Write(' ');
      LCD_Write('4'); LCD_Write('4'); LCD_Write('0'); LCD_Write('H'); LCD_Write('z');
   }
   else {
      LCD_Write('N'); LCD_Write('o'); LCD_Write(' ');
      LCD_Write('K'); LCD_Write('e'); LCD_Write('y');
   }
}

// Load next compare value
void Load_Compare(unsigned int value)
{
   CCPR1H = value >> 8;
   CCPR1L = value & 0xFF;
}
// Interrupt Service Routine
void interrupt IntServe(void)
{
   unsigned int TEMP;

   if (CCP1IF) {
      RC2 = !RC2;

      TEMP = ((unsigned int)CCPR1H << 8) | CCPR1L;
      TEMP = TEMP + N;
      CCPR1H = TEMP >> 8;
      CCPR1L = TEMP & 0xFF;

      CCP1IF = 0;
   }
}

void main(void)
{
   unsigned char KEY;
   unsigned char LASTKEY;
   unsigned char i;

   // Port directions
   TRISA = 0x00;
   TRISB = 0xFF;   
   TRISC = 0x00;   
   TRISD = 0x00;
   TRISE = 0x00;

   ADCON1 = 0x0F; 

   RC2 = 0;
   PLAY = 0;
   N = A3;
   LASTKEY = 0;

   // LCD init
   LCD_Init();
   LCD_Line(0, MSG0);
   LCD_Line(1, BLANK);

   TMR1H = 0;
   TMR1L = 0;
   T1CON = 0x01;

   CCP1CON = 0x0A;

   CCP1IF = 0;
   CCP1IE = 0;  
   PEIE = 1;
   GIE = 1;

   while(1) {

      KEY = PORTB;

      if (KEY & 0x01) {
         N = A3;
         PLAY = 1;
         KEY = 0x01;
      }
      else if (KEY & 0x02) {
         N = B3;
         PLAY = 1;
         KEY = 0x02;
      }
      else if (KEY & 0x04) {
         N = C4;
         PLAY = 1;
         KEY = 0x04;
      }
      else if (KEY & 0x08) {
         N = D4;
         PLAY = 1;
         KEY = 0x08;
      }
      else if (KEY & 0x10) {
         N = E4;
         PLAY = 1;
         KEY = 0x10;
      }
      else if (KEY & 0x20) {
         N = F4;
         PLAY = 1;
         KEY = 0x20;
      }
      else if (KEY & 0x40) {
         N = G4;
         PLAY = 1;
         KEY = 0x40;
      }
      else if (KEY & 0x80) {
         N = A4;
         PLAY = 1;
         KEY = 0x80;
      }
      else {
         PLAY = 0;
         KEY = 0x00;
      }

      // only update if key changed
      if (KEY != LASTKEY) {

         CCP1IE = 0;   // stop compare interrupt during update
         RC2 = 0;

         TMR1H = 0;
         TMR1L = 0;

         if (PLAY) {
            Load_Compare(N);  // first compare at N counts
            CCP1IF = 0;
            CCP1IE = 1;       // enable compare interrupt
         }

         Show_Note(KEY);
         LASTKEY = KEY;
      }
   }
}