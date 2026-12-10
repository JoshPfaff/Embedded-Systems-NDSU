#include <p18f4620.inc> 
; Variables 
CNT0 EQU 1 
CNT1 EQU 2 

; Problem 7
	org 0x800 
	call Init 
Loop:        
		movlw 0        
		cpfseq PORTB  
	btg   PORTC,0

	btfsc PORTB,0    
	call  B0 
	btfsc PORTB,1    
	call  B1 
	btfsc PORTB,2 
	call  B2 
	btfsc PORTB,3 
	call  B3
	btfsc PORTB,4 
	call  B4
	btfsc PORTB,5 
	call  B5
	btfsc PORTB,6
	call  B6
	btfsc PORTB,7
	call  B7

	goto Loop

; --- Subroutines --
Init: 
	clrf TRISA      
	movlw 0xFF 
	movwf TRISB 
	clrf TRISC 
	clrf TRISD 
	clrf TRISE 
	movlw 0x0F 
	movwf ADCON1 
	return


B0:   
	movlw 43 
	movwf CNT1 
B0a: 
	movlw 46 
	movwf CNT0 
B0b: 
	nop 
	nop 
	decfsz CNT0, F 
	goto B0b 
	decfsz CNT1, F 
	goto B0a 
	return


B1: 
	movlw 35
	movwf CNT1 
B1a: 
	movlw 53 
	movwf CNT0 
B1b: 
	nop 
	nop 
	decfsz CNT0, F 
	goto B1b 
	decfsz CNT1, F 
	goto B1a 
	return


B2: 
	movlw 33
	movwf CNT1 
B2a: 
	movlw 50 
	movwf CNT0 
B2b: 
	nop 
	nop 
	decfsz CNT0, F 
	goto B2b 
	decfsz CNT1, F 
	goto B2a 
	return

 
B3: 
	movlw 16 
	movwf CNT1 
B3a: 
	movlw 89 
	movwf CNT0
B3b: 
	nop 
	nop 
	decfsz CNT0, F 
	goto B3b 
	decfsz CNT1, F 
	goto B3a 
	return


B4: 
	movlw 27 
	movwf CNT1 
B4a: 
	movlw 51 
	movwf CNT0
B4b: 
	nop 
	nop 
	decfsz CNT0, F 
	goto B4b 
	decfsz CNT1, F 
	goto B4a 
	return


B5: 
	movlw 23
	movwf CNT1 
B5a: 
	movlw 53 
	movwf CNT0
B5b: 
	nop 
	nop 
	decfsz CNT0, F 
	goto B5b 
	decfsz CNT1, F 
	goto B5a 
	return


B6: 
	movlw 10 
	movwf CNT1 
B6a: 
	movlw 103 
	movwf CNT0
B6b: 
	nop 
	nop 
	decfsz CNT0, F 
	goto B6b 
	decfsz CNT1, F 
	goto B6a 
	return


B7: 
	movlw 17 
	movwf CNT1 
B7a: 
	movlw 56 
	movwf CNT0
B7b: 
	nop 
	nop 
	decfsz CNT0, F 
	goto B7b 
	decfsz CNT1, F 
	goto B7a 
	return
 
	end