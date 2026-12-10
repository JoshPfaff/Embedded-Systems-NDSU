// HW 9-3 Drummer Trainer
//
// Random tempo N from 50 to 100 bpm
// PIC outputs 10 beeps at that tempo
// User then taps RB0 at the same tempo for one minute
// Timer2 interrupts give 1 ms timing resolution
//
// Serial output format after each tap:
// beat#,interval_ms,error_ms
//
// Example:
// 1,1084,-69
// 2,1003,-150
//
// Assumes:
//   Fosc = 40 MHz
//   Speaker on RA1
//   Button on RB0
//   AN0 used for random seed
//
// --------------------------------------------------
// Global Variables
// --------------------------------------------------
const unsigned char MSG0[21] = "Drummer Trainer     ";
const unsigned char MSG1[21] = "N=    T=      ms    ";

volatile unsigned int MS = 0;

unsigned char N;
unsigned int PERIOD_MS;
unsigned int INTERVAL;
signed int ERROR;

// --------------------------------------------------
// Subroutine Declarations
// --------------------------------------------------
#include <pic18.h>
#include "lcd_portd.c"

// --------------------------------------------------
// Timer2 Interrupt Service Routine
// 1 interrupt = 1 ms
// --------------------------------------------------
void interrupt IntServe(void)
{
   if (TMR2IF)
   {
      MS++;
      TMR2IF = 0;
   }
}

// --------------------------------------------------
// UART helper routines
// --------------------------------------------------
void UART_PutChar(unsigned char X)
{
   while (!TXIF);
   TXREG = X;
}

void UART_CRLF(void)
{
   UART_PutChar(0x0D);
   UART_PutChar(0x0A);
}

void UART_PutString(const char *p)
{
   while (*p)
   {
      UART_PutChar(*p);
      p++;
   }
}

void UART_PutNum(unsigned int X)
{
   unsigned char d0, d1, d2, d3, d4;
   unsigned char started;

   d0 = X / 10000;
   X  = X % 10000;
   d1 = X / 1000;
   X  = X % 1000;
   d2 = X / 100;
   X  = X % 100;
   d3 = X / 10;
   d4 = X % 10;

   started = 0;

   if (d0) { UART_PutChar(d0 + '0'); started = 1; }
   if (d1 || started) { UART_PutChar(d1 + '0'); started = 1; }
   if (d2 || started) { UART_PutChar(d2 + '0'); started = 1; }
   if (d3 || started) { UART_PutChar(d3 + '0'); started = 1; }
   UART_PutChar(d4 + '0');
}

void UART_PutSignedNum(signed int X)
{
   if (X < 0)
   {
      UART_PutChar('-');
      X = -X;
   }
   UART_PutNum((unsigned int)X);
}

// --------------------------------------------------
// Random tempo from 50 to 100
// Uses ADC reading on AN0
// --------------------------------------------------
unsigned char RandomTempo(void)
{
   unsigned int X;

   GODONE = 1;
   while (GODONE);

   X = ADRESH;
   X = (X << 8) | ADRESL;

   return (X % 51) + 50;   // 50..100
}

// --------------------------------------------------
// Wait for one complete tap on RB0
// press then release, with debounce
// --------------------------------------------------
void WaitForTap(void)
{
   while (RB0 == 0);
   Wait_ms(20);

   while (RB0 == 1);
   Wait_ms(20);
}

// --------------------------------------------------
// Simple beep on RA1 for about 100 ms
// --------------------------------------------------
void Beep(void)
{
   unsigned char i;

   for (i = 0; i < 50; i++)
   {
      RA1 = 1;
      Wait_ms(1);
      RA1 = 0;
      Wait_ms(1);
   }
}

// --------------------------------------------------
// Main Routine
// --------------------------------------------------
void main(void)
{
   unsigned char i;
   unsigned int START_TIME;
   unsigned int PREV_TAP;
   unsigned int BEAT;

   // ----------------------------
   // Port Setup
   // ----------------------------
   TRISA = 0x01;      // RA0 input (AN0), RA1 output
   TRISB = 0xFF;      // RB0 button input
   TRISC = 0x80;      // RC6 TX output, RC7 RX input
   TRISD = 0x00;
   TRISE = 0x00;

   // ADC setup
   ADCON1 = 0x0E;     // AN0 analog, others digital
   ADCON2 = 0x85;
   ADCON0 = 0x01;

   RA1 = 0;

   // ----------------------------
   // Serial Port 9600 baud
   // ----------------------------
   TXIE = 0;
   RCIE = 0;
   BRGH = 0;
   BRG16 = 1;
   SYNC = 0;
   SPBRG = 255;
   TXSTA = 0x22;
   RCSTA = 0x90;

   // ----------------------------
   // Timer2 for 1 ms interrupts
   //
   // Need A * B * C = 10000
   // choose:
   // prescale = 4
   // postscale = 10
   // PR2+1 = 250
   //
   // T = (4 * 10 * 250) / 10,000,000 = 1 ms
   // ----------------------------
   PR2 = 249;
   T2CON = 0x49;      // postscale 1:10, TMR2 off, prescale 1:4
   TMR2IF = 0;
   TMR2IE = 1;
   PEIE = 1;
   GIE = 1;
   TMR2ON = 1;

   // ----------------------------
   // LCD
   // ----------------------------
   LCD_Init();
   LCD_Move(0,0);
   for (i = 0; i < 20; i++) LCD_Write(MSG0[i]);

   LCD_Move(1,0);
   for (i = 0; i < 20; i++) LCD_Write(MSG1[i]);

   // ----------------------------
   // Random tempo and target period
   // ----------------------------
   N = RandomTempo();
   PERIOD_MS = 60000 / N;

   LCD_Move(1,2);
   LCD_Out(N, 3, 0);

   LCD_Move(1,8);
   LCD_Out(PERIOD_MS, 5, 0);

   // ----------------------------
   // Header to serial
   // ----------------------------
   UART_PutString("Drummer Trainer");
   UART_CRLF();
   UART_PutString("N = ");
   UART_PutNum(N);
   UART_PutString(" bpm, T = ");
   UART_PutNum(PERIOD_MS);
   UART_PutString(" ms");
   UART_CRLF();
   UART_PutString("Format: beat,interval,error");
   UART_CRLF();
   UART_CRLF();

   // ----------------------------
   // Play 10 beeps at tempo N
   // ----------------------------
   for (i = 0; i < 10; i++)
   {
      Beep();

      if (PERIOD_MS > 100)
         Wait_ms(PERIOD_MS - 100);
   }

   UART_PutString("Tap RB0 in time for one minute.");
   UART_CRLF();
   UART_PutString("First tap starts timing.");
   UART_CRLF();
   UART_CRLF();

   // ----------------------------
   // First tap starts one-minute test
   // ----------------------------
   WaitForTap();
   START_TIME = MS;
   PREV_TAP   = MS;
   BEAT = 1;

   // ----------------------------
   // Collect intervals for 60 seconds
   // ----------------------------
   while ((MS - START_TIME) < 60000)
   {
      WaitForTap();

      INTERVAL = MS - PREV_TAP;
      ERROR = (signed int)INTERVAL - (signed int)PERIOD_MS;

      // CSV-style output: beat,interval,error
      UART_PutNum(BEAT);
      UART_PutChar(',');
      UART_PutNum(INTERVAL);
      UART_PutChar(',');
      UART_PutSignedNum(ERROR);
      UART_CRLF();

      PREV_TAP = MS;
      BEAT++;
   }

   UART_CRLF();
   UART_PutString("Done.");
   UART_CRLF();

   while (1);
}