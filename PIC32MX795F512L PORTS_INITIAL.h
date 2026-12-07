//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                              PIC32MX795F512L   -   PORTS   -   INITIAL                                   //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_PORTS_INITIAL(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***INITIAL PORTS***  /////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_PORTS_INITIAL(void)
{
    DDPCON=0x00000000;  //Disable all - Debug Data Port Control Register
/*
    ---------------------------------------------------------------------------------------------------------------------------------------------
    |           INPUT/OUTPT         |           ENABLE/DISABLE OPEN DRAIN           |           DIGITAL/ANALOG          |       5v TOLERANT     |
    |                               | (can be enabled ONLY if pin defined as OUTPT) |  (ONLY ANALOG pins are mentions)  |      (NORMAL=3.3v)    |
    ---------------------------------------------------------------------------------------------------------------------------------------------
*/
    TRISAbits.TRISA0=PIN_OUTPT;                 ODCAbits.ODCA0=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISAbits.TRISA1=PIN_OUTPT;                 ODCAbits.ODCA1=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISAbits.TRISA2=PIN_OUTPT;                 ODCAbits.ODCA2=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISAbits.TRISA3=PIN_OUTPT;                 ODCAbits.ODCA3=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISAbits.TRISA4=PIN_OUTPT;                 ODCAbits.ODCA4=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISAbits.TRISA5=PIN_INPUT;                 ODCAbits.ODCA5=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISAbits.TRISA6=PIN_OUTPT;                 ODCAbits.ODCA6=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISAbits.TRISA7=PIN_OUTPT;                 ODCAbits.ODCA7=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISAbits.TRISA9=PIN_OUTPT;                 ODCAbits.ODCA9=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*NORMAL*/
    TRISAbits.TRISA10=PIN_OUTPT;                ODCAbits.ODCA10=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*NORMAL*/
    TRISAbits.TRISA14=PIN_OUTPT;                ODCAbits.ODCA14=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISAbits.TRISA15=PIN_INPUT;                ODCAbits.ODCA15=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*UP TO 5v*/

    PORTA=0x00000000;LATA=0x00000000; //reaset PORTA

    TRISBbits.TRISB0=PIN_OUTPT;                 ODCBbits.ODCB0=PIN_N_OPEN_D;                AD1PCFGbits.PCFG0=PIN_DIGITL;           /*NORMAL*/
    TRISBbits.TRISB1=PIN_OUTPT;                 ODCBbits.ODCB1=PIN_N_OPEN_D;                AD1PCFGbits.PCFG1=PIN_DIGITL;           /*NORMAL*/
    TRISBbits.TRISB2=PIN_OUTPT;                 ODCBbits.ODCB2=PIN_N_OPEN_D;                AD1PCFGbits.PCFG2=PIN_DIGITL;           /*NORMAL*/
    TRISBbits.TRISB3=PIN_OUTPT;                 ODCBbits.ODCB3=PIN_N_OPEN_D;                AD1PCFGbits.PCFG3=PIN_DIGITL;           /*NORMAL*/
    TRISBbits.TRISB4=PIN_OUTPT;                 ODCBbits.ODCB4=PIN_N_OPEN_D;                AD1PCFGbits.PCFG4=PIN_DIGITL;           /*NORMAL*/
    TRISBbits.TRISB5=PIN_OUTPT;                 ODCBbits.ODCB5=PIN_N_OPEN_D;                AD1PCFGbits.PCFG5=PIN_DIGITL;           /*NORMAL*/
    TRISBbits.TRISB6=PIN_OUTPT;                 ODCBbits.ODCB6=PIN_N_OPEN_D;                AD1PCFGbits.PCFG6=PIN_DIGITL;           /*NORMAL*/
    TRISBbits.TRISB7=PIN_OUTPT;                 ODCBbits.ODCB7=PIN_N_OPEN_D;                AD1PCFGbits.PCFG7=PIN_DIGITL;           /*NORMAL*/
    TRISBbits.TRISB8=PIN_OUTPT;                 ODCBbits.ODCB8=PIN_N_OPEN_D;                AD1PCFGbits.PCFG8=PIN_DIGITL;           /*NORMAL*/
    TRISBbits.TRISB9=PIN_OUTPT;                 ODCBbits.ODCB9=PIN_N_OPEN_D;                AD1PCFGbits.PCFG9=PIN_DIGITL;           /*NORMAL*/
    TRISBbits.TRISB10=PIN_OUTPT;                ODCBbits.ODCB10=PIN_N_OPEN_D;               AD1PCFGbits.PCFG10=PIN_DIGITL;          /*NORMAL*/
    TRISBbits.TRISB11=PIN_OUTPT;                ODCBbits.ODCB11=PIN_N_OPEN_D;               AD1PCFGbits.PCFG11=PIN_DIGITL;          /*NORMAL*/
    TRISBbits.TRISB12=PIN_OUTPT;                ODCBbits.ODCB12=PIN_N_OPEN_D;               AD1PCFGbits.PCFG12=PIN_DIGITL;          /*NORMAL*/
    TRISBbits.TRISB13=PIN_OUTPT;                ODCBbits.ODCB13=PIN_N_OPEN_D;               AD1PCFGbits.PCFG13=PIN_DIGITL;          /*NORMAL*/
    TRISBbits.TRISB14=PIN_OUTPT;                ODCBbits.ODCB14=PIN_N_OPEN_D;               AD1PCFGbits.PCFG14=PIN_DIGITL;          /*NORMAL*/
    TRISBbits.TRISB15=PIN_OUTPT;                ODCBbits.ODCB15=PIN_N_OPEN_D;               AD1PCFGbits.PCFG15=PIN_DIGITL;          /*NORMAL*/

    PORTB=0x00000000;LATB=0x00000000; //reaset PORTB

    TRISCbits.TRISC1=PIN_OUTPT;                 ODCCbits.ODCC1=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISCbits.TRISC2=PIN_INPUT;                 ODCCbits.ODCC2=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISCbits.TRISC3=PIN_INPUT;                 ODCCbits.ODCC3=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISCbits.TRISC4=PIN_INPUT;                 ODCCbits.ODCC4=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISCbits.TRISC12=PIN_OUTPT;                ODCCbits.ODCC12=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*NORMAL*/
    TRISCbits.TRISC13=PIN_OUTPT;                ODCCbits.ODCC13=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*NORMAL*/
    TRISCbits.TRISC14=PIN_OUTPT;                ODCCbits.ODCC14=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*NORMAL*/
    TRISCbits.TRISC15=PIN_OUTPT;                ODCCbits.ODCC15=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*NORMAL*/

    PORTC=0x00000000;LATC=0x00000000; //reaset PORTC

    TRISDbits.TRISD0=PIN_INPUT;                 ODCDbits.ODCD0=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISDbits.TRISD1=PIN_OUTPT;                 ODCDbits.ODCD1=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISDbits.TRISD2=PIN_OUTPT;                 ODCDbits.ODCD2=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISDbits.TRISD3=PIN_OUTPT;                 ODCDbits.ODCD3=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISDbits.TRISD4=PIN_OUTPT;                 ODCDbits.ODCD4=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISDbits.TRISD5=PIN_OUTPT;                 ODCDbits.ODCD5=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISDbits.TRISD6=PIN_OUTPT;                 ODCDbits.ODCD6=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISDbits.TRISD7=PIN_OUTPT;                 ODCDbits.ODCD7=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISDbits.TRISD8=PIN_OUTPT;                 ODCDbits.ODCD8=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISDbits.TRISD9=PIN_OUTPT;                 ODCDbits.ODCD9=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISDbits.TRISD10=PIN_OUTPT;                ODCDbits.ODCD10=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISDbits.TRISD11=PIN_OUTPT;                ODCDbits.ODCD11=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISDbits.TRISD12=PIN_OUTPT;                ODCDbits.ODCD12=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISDbits.TRISD13=PIN_OUTPT;                ODCDbits.ODCD13=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISDbits.TRISD14=PIN_OUTPT;                ODCDbits.ODCD14=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISDbits.TRISD15=PIN_OUTPT;                ODCDbits.ODCD15=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*UP TO 5v*/

    PORTD=0x00000000;LATD=0x00000000; //reaset PORTD

    TRISEbits.TRISE0=PIN_OUTPT;                 ODCEbits.ODCE0=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISEbits.TRISE1=PIN_OUTPT;                 ODCEbits.ODCE1=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISEbits.TRISE2=PIN_INPUT;                 ODCEbits.ODCE2=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISEbits.TRISE3=PIN_INPUT;                 ODCEbits.ODCE3=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISEbits.TRISE4=PIN_INPUT;                 ODCEbits.ODCE4=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISEbits.TRISE5=PIN_OUTPT;                 ODCEbits.ODCE5=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISEbits.TRISE6=PIN_OUTPT;                 ODCEbits.ODCE6=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISEbits.TRISE7=PIN_OUTPT;                 ODCEbits.ODCE7=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISEbits.TRISE8=PIN_OUTPT;                 ODCEbits.ODCE8=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISEbits.TRISE9=PIN_OUTPT;                 ODCEbits.ODCE9=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/

    PORTE=0x00000000;LATE=0x00000000; //reaset PORTE

    TRISFbits.TRISF0=PIN_OUTPT;                 ODCFbits.ODCF0=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISFbits.TRISF1=PIN_OUTPT;                 ODCFbits.ODCF1=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISFbits.TRISF2=PIN_INPUT;                 ODCFbits.ODCF2=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISFbits.TRISF3=PIN_OUTPT;                 ODCFbits.ODCF3=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISFbits.TRISF4=PIN_INPUT;                 ODCFbits.ODCF4=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISFbits.TRISF5=PIN_OUTPT;                 ODCFbits.ODCF5=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISFbits.TRISF8=PIN_OUTPT;                 ODCFbits.ODCF8=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISFbits.TRISF12=PIN_OUTPT;                ODCFbits.ODCF12=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISFbits.TRISF13=PIN_INPUT;                ODCFbits.ODCF13=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*UP TO 5v*/

    PORTF=0x00000000;LATF=0x00000000; //reaset PORTF

    TRISGbits.TRISG0=PIN_OUTPT;                 ODCGbits.ODCG0=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISGbits.TRISG1=PIN_OUTPT;                 ODCGbits.ODCG1=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISGbits.TRISG2=PIN_OUTPT;                 ODCGbits.ODCG2=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*NORMAL*/
    TRISGbits.TRISG3=PIN_OUTPT;                 ODCGbits.ODCG3=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*NORMAL*/
    TRISGbits.TRISG6=PIN_OUTPT;                 ODCGbits.ODCG6=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISGbits.TRISG7=PIN_INPUT;                 ODCGbits.ODCG7=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISGbits.TRISG8=PIN_OUTPT;                 ODCGbits.ODCG8=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISGbits.TRISG9=PIN_OUTPT;                 ODCGbits.ODCG9=PIN_N_OPEN_D;                /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISGbits.TRISG12=PIN_INPUT;                ODCGbits.ODCG12=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISGbits.TRISG13=PIN_INPUT;                ODCGbits.ODCG13=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISGbits.TRISG14=PIN_OUTPT;                ODCGbits.ODCG14=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*UP TO 5v*/
    TRISGbits.TRISG15=PIN_OUTPT;                ODCGbits.ODCG15=PIN_N_OPEN_D;               /*PIN DIGITL ONLY*/                     /*UP TO 5v*/

    PORTG=0x00000000;LATG=0x00000000; //reaset PORTG    
}
 