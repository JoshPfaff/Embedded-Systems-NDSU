// HW10_Timer0.C
// Global Variables

const unsigned char MSG0[21] = "HW10 Timer0         ";
const unsigned char MSG1[21] = "Count=              ";

unsigned long OVF;

// Subroutine Declarations
#include <pic18.h>

// Subroutines
#include "lcd_portd.c"

// Interrupt Service Routine
void interrupt IntServe(void)
{
   if (TMR0IF) {
      OVF += 1;
      TMR0IF = 0;
   }
   if (TMR1IF) TMR1IF = 0;
   if (TMR2IF) TMR2IF = 0;
   if (TMR3IF) TMR3IF = 0;
}

// Read total Timer0 counts
unsigned long Read_Timer0(void)
{
   unsigned long N;
   unsigned int T;

   GIE = 0;
   N = OVF;
   T = TMR0;
   if (TMR0IF) {
      N += 1;
      T = TMR0;
      TMR0IF = 0;
   }
   GIE = 1;

   return N*65536UL + T;
}

// Main Routine
void main(void)
{
   unsigned char i;
   unsigned long START, END, COUNT;

   TRISA = 0;
   TRISB = 0xFF;     // RB0 input
   TRISC = 0;
   TRISD = 0;
   TRISE = 0;
   ADCON1 = 0x0F;

   LCD_Init();

   LCD_Move(0,0); for(i=0; i<20; i++) LCD_Write(MSG0[i]);
   LCD_Move(1,0); for(i=0; i<20; i++) LCD_Write(MSG1[i]);

   Wait_ms(100);

   // Timer0 setup:
   // T0CON = 0x88
   // TMR0ON = 1
   // T08BIT = 0   -> 16-bit mode
   // T0CS = 0     -> internal clock = OSC/4
   // PSA = 1      -> prescaler bypassed, PS = 1
   T0CON = 0x88;
   TMR0ON = 1;
   TMR0IE = 1;
   TMR0IP = 1;
   PEIE = 1;
   GIE = 1;

   // clear timer
   TMR0 = 0;
   OVF = 0;

   // -----------------------------------
   // Choose ONE test at a time
   // -----------------------------------

   // a) Measure Wait_ms(4000)
   // START = Read_Timer0();
   // Wait_ms(4000);
   // END = Read_Timer0();
   // COUNT = END - START;

   // b) Measure LCD_Out(2718, 5, 3)
   // START = Read_Timer0();
   // LCD_Out(2718, 5, 3);
   // END = Read_Timer0();
   // COUNT = END - START;

   // c) Measure five press/release cycles of RB0
   while(!RB0);
   while(RB0);

   START = Read_Timer0();
   for(i=0; i<5; i++) {
      while(!RB0);
      while(RB0);
   }
   END = Read_Timer0();
   COUNT = END - START;

   while(1) {
      LCD_Move(1,6);
      LCD_Out(COUNT, 10, 0);
   }
}