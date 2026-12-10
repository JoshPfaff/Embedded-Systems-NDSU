#include <p18f4620.inc> 
; Variables 
CNT0 EQU 1 
CNT1 EQU 2 
; Program 
	org 0x800 
	call Init 
Loop: 
	incf PORTC,F 
	call Wait 
	goto Loop 
; --- Subroutines --
Init: 
	clrf TRISA   
	clrf TRISB 
	clrf TRISC
 	clrf TRISD
  	clrf TRISE 
  	movlw 0x0F 
  	movwf ADCON1 
  	return
  	
Wait: 
	movlw 14 
  	movwf CNT1 
W1:   
		movlw 229
  		movwf CNT0 
W0:	  		
			nop
   			nop 
   			nop 
   			nop 
   			nop 
   			nop 
   			nop 
   			decfsz CNT0, F 
   			goto W0 
   		decfsz CNT1, F 
   		goto W1 
	return

	end