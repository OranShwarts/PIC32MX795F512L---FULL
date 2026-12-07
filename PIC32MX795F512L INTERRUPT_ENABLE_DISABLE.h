//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                              PIC32MX795F512L   -   INTERRUPT -   ENABLE_DISABLE                          //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(unsigned char interrupt_choose,unsigned char action);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***ENABLE/DISABLE INTERRUPTS***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(unsigned char interrupt_choose,unsigned char action)
{   
    switch(interrupt_choose)
    {
        //EXTERNAL INTERRUPTS
        case 1:     IFS0bits.INT0IF=0;      IEC0bits.INT0IE=action;     break;  //External Interrupt 0
        case 2:     IFS0bits.INT1IF=0;      IEC0bits.INT1IE=action;     break;  //External Interrupt 1
        case 3:     IFS0bits.INT2IF=0;      IEC0bits.INT2IE=action;     break;  //External Interrupt 2
        case 4:     IFS0bits.INT3IF=0;      IEC0bits.INT3IE=action;     break;  //External Interrupt 3
        case 5:     IFS0bits.INT4IF=0;      IEC0bits.INT4IE=action;     break;  //External Interrupt 4

        //TIMERS
        case 6:     IFS0bits.T1IF=0;        IEC0bits.T1IE=action;       break;  //Timer 1
        case 7:     IFS0bits.T2IF=0;        IEC0bits.T2IE=action;       break;  //Timer 2
        case 8:     IFS0bits.T3IF=0;        IEC0bits.T3IE=action;       break;  //Timer 3
        case 9:     IFS0bits.T4IF=0;        IEC0bits.T4IE=action;       break;  //Timer 4
        case 10:    IFS0bits.T5IF=0;        IEC0bits.T5IE=action;       break;  //Timer 5

        //INPUT CAPTURE
        case 11:    IFS0bits.IC1IF=0;       IEC0bits.IC1IE=action;      break;  //Input Capture 1
        case 12:    IFS1bits.IC1EIF=0;      IEC1bits.IC1EIE=action;     break;  //Input Capture 1 - Error
        case 13:    IFS0bits.IC2IF=0;       IEC0bits.IC2IE=action;      break;  //Input Capture 2
        case 14:    IFS1bits.IC2EIF=0;      IEC1bits.IC2EIE=action;     break;  //Input Capture 2 - Error
        case 15:    IFS0bits.IC3IF=0;       IEC0bits.IC3IE=action;      break;  //Input Capture 3
        case 16:    IFS1bits.IC3EIF=0;      IEC1bits.IC3EIE=action;     break;  //Input Capture 3 - Error
        case 17:    IFS0bits.IC4IF=0;       IEC0bits.IC4IE=action;      break;  //Input Capture 4
        case 18:    IFS2bits.IC4EIF=0;      IEC2bits.IC4EIE=action;     break;  //Input Capture 4 - Error
        case 19:    IFS0bits.IC5IF=0;       IEC0bits.IC5IE=action;      break;  //Input Capture 5
        case 20:    IFS2bits.IC5EIF=0;      IEC2bits.IC5EIE=action;     break;  //Input Capture 5 - Error

        //OUTPUT CAMPARE
        case 21:    IFS0bits.OC1IF=0;       IEC0bits.OC1IE=action;      break;  //Output Compare 1
        case 22:    IFS0bits.OC2IF=0;       IEC0bits.OC2IE=action;      break;  //Output Compare 2
        case 23:    IFS0bits.OC3IF=0;       IEC0bits.OC3IE=action;      break;  //Output Compare 3
        case 24:    IFS0bits.OC4IF=0;       IEC0bits.OC4IE=action;      break;  //Output Compare 4
        case 25:    IFS0bits.OC5IF=0;       IEC0bits.OC5IE=action;      break;  //Output Compare 5

        //COMPARATORS
        case 26:    IFS1bits.CMP1IF=0;      IEC1bits.CMP1IE=action;     break;  //Comparator 1 Interrupt
        case 27:    IFS1bits.CMP2IF=0;      IEC1bits.CMP2IE=action;     break;  //Comparator 2 Interrupt

        //SPI
        case 28:    IFS0bits.SPI1EIF=0;     IEC0bits.SPI1EIE=action;    break;  //SPI 1
        case 29:    IFS0bits.SPI1RXIF=0;    IEC0bits.SPI1RXIE=action;   break;  //SPI 1 - Receive Done
        case 30:    IFS0bits.SPI1TXIF=0;    IEC0bits.SPI1TXIE=action;   break;  //SPI 1 - Transfer Done
        case 31:    IFS1bits.SPI2EIF=0;     IEC1bits.SPI2EIE=action;    break;  //SPI 2
        case 32:    IFS1bits.SPI2RXIF=0;    IEC1bits.SPI2RXIE=action;   break;  //SPI 2 - Receive Done
        case 33:    IFS1bits.SPI2TXIF=0;    IEC1bits.SPI2TXIE=action;   break;  //SPI 2 - Transfer Done
        case 34:    IFS0bits.SPI3EIF=0;     IEC0bits.SPI3EIE=action;    break;  //SPI 3
        case 35:    IFS0bits.SPI3RXIF=0;    IEC0bits.SPI3RXIE=action;   break;  //SPI 3 - Receive Done
        case 36:    IFS0bits.SPI3TXIF=0;    IEC0bits.SPI3TXIE=action;   break;  //SPI 3 - Transfer Done
        case 37:    IFS1bits.SPI4EIF=0;     IEC1bits.SPI4EIE=action;    break;  //SPI 4
        case 38:    IFS1bits.SPI4RXIF=0;    IEC1bits.SPI4RXIE=action;   break;  //SPI 4 - Receive Done
        case 39:    IFS1bits.SPI4TXIF=0;    IEC1bits.SPI4TXIE=action;   break;  //SPI 4 - Transfer Done

        //I2C
        case 40:    IFS0bits.I2C1BIF=0;     IEC0bits.I2C1BIE=action;    break;  //I2C 1 - Bus Collision Event
        case 41:    IFS0bits.I2C1SIF=0;     IEC0bits.I2C1SIE=action;    break;  //I2C 1 - Slave Event
        case 42:    IFS0bits.I2C1MIF=0;     IEC0bits.I2C1MIE=action;    break;  //I2C 1 - Master Event
        case 43:    IFS1bits.I2C2BIF=0;     IEC1bits.I2C2BIE=action;    break;  //I2C 2 - Bus Collision Event
        case 44:    IFS1bits.I2C2SIF=0;     IEC1bits.I2C2SIE=action;    break;  //I2C 2 - Slave Event
        case 45:    IFS1bits.I2C2MIF=0;     IEC1bits.I2C2MIE=action;    break;  //I2C 2 - Master Event
        case 46:    IFS0bits.I2C3BIF=0;     IEC0bits.I2C3BIE=action;    break;  //I2C 3 - Bus Collision Event
        case 47:    IFS0bits.I2C3SIF=0;     IEC0bits.I2C3SIE=action;    break;  //I2C 3 - Slave Event
        case 48:    IFS0bits.I2C3MIF=0;     IEC0bits.I2C3MIE=action;    break;  //I2C 3 - Master Event
        case 49:    IFS1bits.I2C4BIF=0;     IEC1bits.I2C4BIE=action;    break;  //I2C 4 - Bus Collision Event
        case 50:    IFS1bits.I2C4SIF=0;     IEC1bits.I2C4SIE=action;    break;  //I2C 4 - Slave Event
        case 51:    IFS1bits.I2C4MIF=0;     IEC1bits.I2C4MIE=action;    break;  //I2C 4 - Master Event
        case 52:    IFS1bits.I2C5BIF=0;     IEC1bits.I2C5BIE=action;    break;  //I2C 5 - Bus Collision Event
        case 53:    IFS1bits.I2C5SIF=0;     IEC1bits.I2C5SIE=action;    break;  //I2C 5 - Slave Event
        case 54:    IFS1bits.I2C5MIF=0;     IEC1bits.I2C5MIE=action;    break;  //I2C 5 - Master Event

        //UART
        case 55:    IFS0bits.U1EIF=0;       IEC0bits.U1EIE=action;      break;  //UART 1 - Error
        case 56:    IFS0bits.U1RXIF=0;      IEC0bits.U1RXIE=action;     break;  //UART 1 - Receiver
        case 57:    IFS0bits.U1TXIF=0;      IEC0bits.U1TXIE=action;     break;  //UART 1 - Transmitter
        case 58:    IFS1bits.U2EIF=0;       IEC1bits.U2EIE=action;      break;  //UART 2 - Error
        case 59:    IFS1bits.U2RXIF=0;      IEC1bits.U2RXIE=action;     break;  //UART 2 - Receiver
        case 60:    IFS1bits.U2TXIF=0;      IEC1bits.U2TXIE=action;     break;  //UART 2 - Transmitter
        case 61:    IFS1bits.U3EIF=0;       IEC1bits.U3EIE=action;      break;  //UART 3 - Error
        case 62:    IFS1bits.U3RXIF=0;      IEC1bits.U3RXIE=action;     break;  //UART 3 - Receiver
        case 63:    IFS1bits.U3TXIF=0;      IEC1bits.U3TXIE=action;     break;  //UART 3 - Transmitter
        case 64:    IFS2bits.U4EIF=0;       IEC2bits.U4EIE=action;      break;  //UART 4 - Error
        case 65:    IFS2bits.U4RXIF=0;      IEC2bits.U4RXIE=action;     break;  //UART 4 - Receiver
        case 66:    IFS2bits.U4TXIF=0;      IEC2bits.U4TXIE=action;     break;  //UART 4 - Transmitter
        case 67:    IFS2bits.U5EIF=0;       IEC2bits.U5EIE=action;      break;  //UART 5 - Error
        case 68:    IFS2bits.U5RXIF=0;      IEC2bits.U5RXIE=action;     break;  //UART 5 - Receiver
        case 69:    IFS2bits.U5TXIF=0;      IEC2bits.U5TXIE=action;     break;  //UART 5 - Transmitter
        case 70:    IFS2bits.U6EIF=0;       IEC2bits.U6EIE=action;      break;  //UART 6 - Error
        case 71:    IFS2bits.U6RXIF=0;      IEC2bits.U6RXIE=action;     break;  //UART 6 - Receiver
        case 72:    IFS2bits.U6TXIF=0;      IEC2bits.U6TXIE=action;     break;  //UART 6 - Transmitter


        //ADC
        case 73:    IFS1bits.AD1IF=0;       IEC1bits.AD1IE=action;      break;  //ADC 1 Convert Done

        //RTCC
        case 74:    IFS1bits.RTCCIF=0;      IEC1bits.RTCCIE=action;     break;  //Real-Time Clock and Calendar

        //USB
        case 75:    IFS1bits.USBIF=0;       IEC1bits.USBIE=action;      break;  //USB Interrupt

        //DMA
        case 76:    IFS1bits.DMA0IF=0;      IEC1bits.DMA0IE=action;     break;  //DMA Channel 0
        case 77:    IFS1bits.DMA1IF=0;      IEC1bits.DMA1IE=action;     break;  //DMA Channel 1
        case 78:    IFS1bits.DMA2IF=0;      IEC1bits.DMA2IE=action;     break;  //DMA Channel 2
        case 79:    IFS1bits.DMA3IF=0;      IEC1bits.DMA3IE=action;     break;  //DMA Channel 3
        case 80:    IFS1bits.DMA4IF=0;      IEC1bits.DMA4IE=action;     break;  //DMA Channel 4
        case 81:    IFS1bits.DMA5IF=0;      IEC1bits.DMA5IE=action;     break;  //DMA Channel 5
        case 82:    IFS1bits.DMA6IF=0;      IEC1bits.DMA6IE=action;     break;  //DMA Channel 6
        case 83:    IFS1bits.DMA7IF=0;      IEC1bits.DMA7IE=action;     break;  //DMA Channel 7

        //PMP
        case 84:    IFS1bits.PMPIF=0;       IEC1bits.PMPIE=action;      break;  //Parallel Master Port
        case 85:    IFS2bits.PMPEIF=0;      IEC2bits.PMPEIE=action;     break;  //Parallel Master Port - Error

        //CAN
        case 86:    IFS1bits.CAN1IF=0;      IEC1bits.CAN1IE=action;     break;  //Control Area Network 1
        case 87:    IFS1bits.CAN2IF=0;      IEC1bits.CAN2IE=action;     break;  //Control Area Network 2

        //ETHERNET
        case 88:    IFS1bits.ETHIF=0;       IEC1bits.ETHIE=action;      break;  //Ethernet Interrupt

        //OTHERS
        case 89:    IFS0bits.CTIF=0;        IEC0bits.CTIE=action;       break;  //Core Timer Interrupt
        case 90:    IFS0bits.CS0IF=0;       IEC0bits.CS0IE=action;      break;  //Core Software Interrupt 0
        case 91:    IFS0bits.CS1IF=0;       IEC0bits.CS1IE=action;      break;  //Core Software Interrupt 1
        case 92:    IFS1bits.CNIF=0;        IEC1bits.CNIE=action;       break;  //Input Change Interrupt
        case 93:    IFS1bits.FSCMIF=0;      IEC1bits.FSCMIE=action;     break;  //Fail-Safe Clock Monitor
        case 94:    IFS1bits.FCEIF=0;       IEC1bits.FCEIE=action;      break;  //Flash Control Event
    }
}