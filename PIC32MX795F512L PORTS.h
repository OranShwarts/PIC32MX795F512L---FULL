//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                              PIC32MX795F512L   -   PORTS                                                 //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
The open-drain feature:
Allows the generation of outputs higher than VDD (e.g., 5V) on any
desired digital-only pins by using external pull up resistors.
*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define PIN_INPUT       1
#define PIN_OUTPT       0
/////////////////////////
#define PIN_OPEN_DRN    1
#define PIN_N_OPEN_D    0
/////////////////////////
#define PIN_DIGITL      1
#define PIN_ANALOG      0
/////////////////////////
/*
 * THE NAMES OF THE PINS CAN BE CHANGE HERE:
 * replace 'P_Rnn' with your new name
 */
//////////PORTA
#define P_RA0 PORTAbits.RA0
#define P_RA1 PORTAbits.RA1
#define P_RA2 PORTAbits.RA2
#define P_RA3 PORTAbits.RA3
#define P_RA4 PORTAbits.RA4
#define P_RA5 PORTAbits.RA5
#define P_RA6 PORTAbits.RA6
#define P_RA7 PORTAbits.RA7
#define P_RA9 PORTAbits.RA9
#define P_RA10 PORTAbits.RA10
#define P_RA14 PORTAbits.RA14
#define P_RA15 PORTAbits.RA15
//////////PORTB
#define P_RB0 PORTBbits.RB0
#define P_RB1 PORTBbits.RB1
#define P_RB2 PORTBbits.RB2
#define P_RB3 PORTBbits.RB3
#define P_RB4 PORTBbits.RB4
#define P_RB5 PORTBbits.RB5
#define P_RB6 PORTBbits.RB6
#define P_RB7 PORTBbits.RB7
#define P_RB8 PORTBbits.RB8
#define P_RB9 PORTBbits.RB9
#define P_RB10 PORTBbits.RB10
#define P_RB11 PORTBbits.RB11
#define P_RB12 PORTBbits.RB12
#define P_RB13 PORTBbits.RB13
#define P_RB14 PORTBbits.RB14
#define P_RB15 PORTBbits.RB15
//////////PORTC
#define P_RC1 PORTCbits.RC1
#define P_RC2 PORTCbits.RC2
#define P_RC3 PORTCbits.RC3
#define P_RC4 PORTCbits.RC4
#define P_RC12 PORTCbits.RC12
#define P_RC13 PORTCbits.RC13
#define P_RC14 PORTCbits.RC14
#define P_RC15 PORTCbits.RC15
//////////PORTD
#define P_RD0 PORTDbits.RD0
#define P_RD1 PORTDbits.RD1
#define P_RD2 PORTDbits.RD2
#define P_RD3 PORTDbits.RD3
#define P_RD4 PORTDbits.RD4
#define P_RD5 PORTDbits.RD5
#define P_RD6 PORTDbits.RD6
#define P_RD7 PORTDbits.RD7
#define P_RD8 PORTDbits.RD8
#define P_RD9 PORTDbits.RD9
#define P_RD10 PORTDbits.RD10
#define P_RD11 PORTDbits.RD11
#define P_RD12 PORTDbits.RD12
#define P_RD13 PORTDbits.RD13
#define P_RD14 PORTDbits.RD14
#define P_RD15 PORTDbits.RD15
//////////PORTE
#define P_RE0 PORTEbits.RE0
#define P_RE1 PORTEbits.RE1
#define P_RE2 PORTEbits.RE2
#define P_RE3 PORTEbits.RE3
#define P_RE4 PORTEbits.RE4
#define P_RE5 PORTEbits.RE5
#define P_RE6 PORTEbits.RE6
#define P_RE7 PORTEbits.RE7
#define P_RE8 PORTEbits.RE8
#define P_RE9 PORTEbits.RE9
//////////PORTF
#define P_RF0 PORTFbits.RF0
#define P_RF1 PORTFbits.RF1
#define P_RF2 PORTFbits.RF2
#define P_RF3 PORTFbits.RF3
#define P_RF4 PORTFbits.RF4
#define P_RF5 PORTFbits.RF5
#define P_RF8 PORTFbits.RF8
#define P_RF12 PORTFbits.RF12
#define P_RF13 PORTFbits.RF13
//////////PORTG
#define P_RG0 PORTGbits.RG0
#define P_RG1 PORTGbits.RG1
#define P_RG2 PORTGbits.RG2
#define P_RG3 PORTGbits.RG3
#define P_RG6 PORTGbits.RG6
#define P_RG7 PORTGbits.RG7
#define P_RG8 PORTGbits.RG8
#define P_RG9 PORTGbits.RG9
#define P_RG12 PORTGbits.RG12
#define P_RG13 PORTGbits.RG13
#define P_RG14 PORTGbits.RG14
#define P_RG15 PORTGbits.RG15
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------***USFULL LIBRARIES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "PIC32MX795F512L PORTS_INITIAL.h"
