//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                              PIC32MX795F512L   -   UART - INITIAL                                        //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
UART:
----
Is a full-duplex, asynchronous communication channel that communicates with peripheral devices and personal computers,
through protocols such as RS-232, RS-485, LIN 1.2 and IrDA®.
The module also supports the hardware 'flow control' option, with UxCTS and UxRTS pins, and also includes the IrDA encoder
and decoder.

The UART uses standard non-return-to-zero (NRZ) format (one Start bit, eight or nine data bits,
and one or two Stop bits). Parity is supported by the hardware, and may be configured by the
user as even, odd or no parity.

BAUD RATE:
---------
Peripheral Bus Clock:40 MHz
-------------------------------------------------------------------------------------------
|   Target Baud Rate   |   Actual Baud Rate   |     % Error     |   BRG Value (decimal)   |
-------------------------------------------------------------------------------------------
	110			110.0			0.00%               22726
	300			300.0			0.00%               8332
	1200			1200.2			0.02%               2082
	2400			2399.2			-0.03%              1041
	9600			9615.4			0.16%               259
	19200			19230.8			0.16%               129
	38400			38461.5			0.16%               64
	57600			55555.6			-0.79%              44
	115200			113636.4		-1.19%              21
	250 K			250000.0		0.00%               9
	300 K			294642.9		-1.8%               6
	500 K			500000.0		0.00%               4

	Min. Rate		38.1			0.0%                65535
	Max. Rate		2500000 0.		0.0%                0

The most common data format is 8 bits, no parity and one Stop bit (denoted as 8, N, 1),
which is the default Power-on Reset (POR).

POWER MODES:
-----------
 * The FIFO is reset during any device Reset, but is not affected when the device enters a Power-Saving mode or
wakes up from a Power-Saving mode.

SLEEP MODE - In SLEEP mode, the UART module is disabled.
IDLE MODE  - If SIDL=0 - Continue to operate in Idle mode - UART acts as normal.
	     If SIDL=1 - Halt in Idle mode - UART acts as in SLEEP mode.
*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//UART BAUD RATE:
#define UART_SPEED_110		22726
#define UART_SPEED_300		8332
#define UART_SPEED_1200		2082
#define UART_SPEED_2400		1041
#define UART_SPEED_9600		259
#define UART_SPEED_19200	129
#define UART_SPEED_38400	64
#define UART_SPEED_57600	44
#define UART_SPEED_115200	21
#define UART_SPEED_250K		9
#define UART_SPEED_300K		6
#define UART_SPEED_500K		4
//////////////
#define UART_BAUD_RATE		UART_SPEED_115200
//////////////
#define UART_READ_TEXT_NO_LIMIT 0
//////////////
unsigned char uart_data[];      //For write + read
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_UART_2_INITIAL(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***UART 1 INITIAL***  ////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_UART_2_INITIAL(void)
{
    if(PIC32MX795F512L_UARTno1==ENABLE_MODULE)
    {
        INTDisableInterrupts(); //Disables system wide interrupts

        U2MODEbits.ON      =0;         //Disable UART 1

        //U1MODEbits.SIDL    =IDLE_UART_1;  //CPU Idle does not affect UART 1 operation
        U2MODEbits.WAKE=0;//Disable Wake-up on Start bit Detect During SLEEP Mode bit

        U2MODEbits.UEN=0;//UxTX and UxRX pins are enabled and used

        //////////////////////////////////////////////NOT IN USE:
        U2MODEbits.IREN=0;//IrDA is disabled                                (IrDA)
        U2MODEbits.RTSMD=0;//UxRTS pin is in Flow Control mode              (IrDA)
        U2MODEbits.LPBACK=0;//Loopback mode is disabled
        U2STAbits.ADM_EN=0;//Automatic Address Detect mode is disabled      (9 bit communication)
        U2STAbits.ADDEN=0;//Address Detect mode disabled                    (9 bit communication)
        U2STAbits.ADDR=0;//Clear the address                                (9 bit communication)
        U2STAbits.UTXBRK=0;//Break transmission is disabled or completed    (LIN 1.2)
        /////////////////////////////////////////////

        U2MODEbits.ABAUD=0;//Baud rate measurement disabled or completed
        U2MODEbits.BRGH=0;//Standard Speed mode ? 16x baud clock enabled
        U2BRG=UART_BAUD_RATE;
        
        //////////////////////////////////////////////
        /*
         * 8 N 1
         */
        U2MODEbits.PDSEL=0;//8-bit data, no parity
        U2MODEbits.STSEL=0;//1 Stop bit
        //////////////////////////////////////////////
        
        U2MODEbits.RXINV=0;//UxRX IDLE state is '1'
        U2STAbits.UTXINV=0;//UxTX IDLE state is '1'
               
        U2STAbits.OERR=0;//Receive buffer has not overflowed - reset flag
                
        U2STAbits.UTXISEL=0;//[@@@] Interrupt is generated when the transmit buffer contains at least one empty space
        U2STAbits.URXISEL=0;//[@@@] Interrupt flag bit is set when a character is received

        U2MODEbits.ON      =1;         //Enable UART 1
        U2STAbits.URXEN=1;//UART 1 receiver is enabled
        U2STAbits.UTXEN=1;//UART 1 transmitter enabled

        /*
         * There are 2 options for UART:
         * 1) Using the normal functions ('WRITE_BYTE' , 'WRITE_TEXT' , 'READ_BYTE'):
         *    write - normal write.
         *    read - polling to get the key.
         * 2) Using interrupts ('U1STAbits.UTXISEL' , 'U1STAbits.URXISEL') sign as '[@@@]' + 3 functions ahead:
         *    when using interrupts the read, write and full_buffer_error are in the 'ISR FUNCTION', no need for polling!
         */
        PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_UART_ERROR_2,INTERRUPT_DISABLE);//For 'U1STAbits.OERR' (full buffer flag)
        PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_UART_RX_2,INTERRUPT_DISABLE);
        PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_UART_TX_2,INTERRUPT_DISABLE);
        
        INTEnableSystemMultiVectoredInt();  //ENABLE multy_vector mode

        __XC_UART = 2;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------***USFULL LIBRARIES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include <stdio.h>          
#include "PIC32MX795F512L UART_FUNCTIONS.h"

