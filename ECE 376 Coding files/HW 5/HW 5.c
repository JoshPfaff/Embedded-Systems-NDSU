// Subroutine Declarations
#include <pic18.h>
   
// Main Routine
void main(void)
{
   unsigned char i;
   TRISA = 0;
   TRISB = 0;
   TRISC = 0;
   TRISD = 0;
   TRISE = 0;
   ADCON1 = 0x0F;
    
float A, B; 
A = 3.14159265379; 
B = 0; 
while(1) {       
i = (i + 1)% 32;       
if (i == 0) 
PORTC += 1;       
B = B + A;       
}
}