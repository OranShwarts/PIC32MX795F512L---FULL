//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                              PIC32MX795F512L   -   INTERRUPT -   INITIAL                                 //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_INTERRUPT_INITIAL(void);
void PIC32MX795F512L_INTERRUPT_PRIORITY(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***INITIAL INTERRUPTS***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_INTERRUPT_INITIAL(void)
{
    IEC0CLR=0xffffffff;    //disable all interrupts
    IEC1CLR=0xffffffff;    //disable all interrupts
    IEC2CLR=0xffffffff;    //disable all interrupts

    IFS0CLR=0xffffffff;    //reset the interrupt's flags
    IFS1CLR=0xffffffff;    //reset the interrupt's flags
    IFS2CLR=0xffffffff;    //reset the interrupt's flags

    PIC32MX795F512L_INTERRUPT_PRIORITY();

    INTDisableInterrupts(); //Disables system wide interrupts
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***SETTING THE PRIORITIES FOR THE INTERRUPTS***  /////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_INTERRUPT_PRIORITY(void)
{
    //PRIORITY:                                         //SUB PRIORITY:

    //EXTERNAL INTERRUPTS
    IPC0bits.INT0IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC0bits.INT0IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //External Interrupt 0
    IPC1bits.INT1IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC1bits.INT1IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //External Interrupt 1
    IPC2bits.INT2IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC2bits.INT2IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //External Interrupt 2
    IPC3bits.INT3IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC3bits.INT3IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //External Interrupt 3
    IPC4bits.INT4IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC4bits.INT4IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //External Interrupt 4

    //TIMERS
    IPC1bits.T1IP=INTERRUPT_PRIORITY_LEVEL_1;           IPC1bits.T1IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;           //Timer 1
    IPC2bits.T2IP=INTERRUPT_PRIORITY_LEVEL_1;           IPC2bits.T2IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;           //Timer 2
    IPC3bits.T3IP=INTERRUPT_PRIORITY_LEVEL_1;           IPC3bits.T3IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;           //Timer 3
    IPC4bits.T4IP=INTERRUPT_PRIORITY_LEVEL_1;           IPC4bits.T4IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;           //Timer 4
    IPC5bits.T5IP=INTERRUPT_PRIORITY_LEVEL_1;           IPC5bits.T5IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;           //Timer 5

    //INPUT CAPTURE
    IPC1bits.IC1IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC1bits.IC1IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //Input Capture 1
    IPC2bits.IC2IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC2bits.IC2IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //Input Capture 2
    IPC3bits.IC3IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC3bits.IC3IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //Input Capture 3
    IPC4bits.IC4IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC4bits.IC4IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //Input Capture 4
    IPC5bits.IC5IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC5bits.IC5IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //Input Capture 5

    //OUTPUT CAMPARE
    IPC1bits.OC1IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC1bits.OC1IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //Output Compare 1
    IPC2bits.OC2IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC2bits.OC2IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //Output Compare 2
    IPC3bits.OC3IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC3bits.OC3IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //Output Compare 3
    IPC4bits.OC4IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC4bits.OC4IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //Output Compare 4
    IPC5bits.OC5IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC5bits.OC5IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //Output Compare 5

    //COMPARATORS
    IPC7bits.CMP1IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC7bits.CMP1IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //Comparator 1 Interrupt
    IPC7bits.CMP2IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC7bits.CMP2IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //Comparator 2 Interrupt

    //SPI
    IPC5bits.SPI1IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC5bits.SPI1IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //SPI 1
    IPC7bits.SPI2IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC7bits.SPI2IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //SPI 2
    IPC6bits.SPI3IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC6bits.SPI3IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //SPI 3
    IPC8bits.SPI4IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC8bits.SPI4IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //SPI 4

    //I2C
    IPC6bits.I2C1IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC6bits.I2C1IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //I2C 1
    IPC8bits.I2C2IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC8bits.I2C2IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //I2C 2
    IPC6bits.I2C3IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC6bits.I2C3IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //I2C 3
    IPC7bits.I2C4IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC7bits.I2C4IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //I2C 4
    IPC8bits.I2C5IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC8bits.I2C5IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //I2C 5

    //UART
    IPC6bits.U1IP=INTERRUPT_PRIORITY_LEVEL_1;           IPC6bits.U1IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;           //UART 1
    IPC8bits.U2IP=INTERRUPT_PRIORITY_LEVEL_1;           IPC8bits.U2IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;           //UART 2
    IPC7bits.U3IP=INTERRUPT_PRIORITY_LEVEL_1;           IPC7bits.U3IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;           //UART 3
    IPC12bits.U4IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC12bits.U4IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //UART 4
    IPC12bits.U5IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC12bits.U5IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //UART 5
    IPC12bits.U6IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC12bits.U6IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //UART 6

    //ADC
    IPC6bits.AD1IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC6bits.AD1IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //ADC 1 Convert Done

    //RTCC
    IPC8bits.RTCCIP=INTERRUPT_PRIORITY_LEVEL_1;         IPC8bits.RTCCIS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //Real-Time Clock and Calendar

    //USB
    IPC11bits.USBIP=INTERRUPT_PRIORITY_LEVEL_1;         IPC11bits.USBIS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //USB Interrupt

    //DMA
    IPC9bits.DMA0IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC9bits.DMA0IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //DMA Channel 0
    IPC9bits.DMA1IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC9bits.DMA1IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //DMA Channel 1
    IPC9bits.DMA2IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC9bits.DMA2IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //DMA Channel 2
    IPC9bits.DMA3IP=INTERRUPT_PRIORITY_LEVEL_1;         IPC9bits.DMA3IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //DMA Channel 3
    IPC10bits.DMA4IP=INTERRUPT_PRIORITY_LEVEL_1;        IPC10bits.DMA4IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;        //DMA Channel 4
    IPC10bits.DMA5IP=INTERRUPT_PRIORITY_LEVEL_1;        IPC10bits.DMA5IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;        //DMA Channel 5
    IPC10bits.DMA6IP=INTERRUPT_PRIORITY_LEVEL_1;        IPC10bits.DMA6IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;        //DMA Channel 6
    IPC10bits.DMA7IP=INTERRUPT_PRIORITY_LEVEL_1;        IPC10bits.DMA7IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;        //DMA Channel 7

    //PMP
    IPC7bits.PMPIP=INTERRUPT_PRIORITY_LEVEL_1;          IPC7bits.PMPIS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //Parallel Master Port

    //CAN
    IPC11bits.CAN1IP=INTERRUPT_PRIORITY_LEVEL_1;        IPC11bits.CAN1IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;        //Control Area Network 1
    IPC11bits.CAN2IP=INTERRUPT_PRIORITY_LEVEL_1;        IPC11bits.CAN2IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;        //Control Area Network 2

    //ETHERNET
    IPC12bits.ETHIP=INTERRUPT_PRIORITY_LEVEL_1;         IPC12bits.ETHIS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //Ethernet Interrupt

    //OTHERS
    IPC0bits.CTIP=INTERRUPT_PRIORITY_LEVEL_1;           IPC0bits.CTIS=INTERRUPT_SUB_PRIORITY_LEVEL_0;           //Core Timer Interrupt
    IPC0bits.CS0IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC0bits.CS0IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //Core Software Interrupt 0
    IPC0bits.CS1IP=INTERRUPT_PRIORITY_LEVEL_1;          IPC0bits.CS1IS=INTERRUPT_SUB_PRIORITY_LEVEL_0;          //Core Software Interrupt 1
    IPC6bits.CNIP=INTERRUPT_PRIORITY_LEVEL_1;           IPC6bits.CNIS=INTERRUPT_SUB_PRIORITY_LEVEL_0;           //Input Change Interrupt
    IPC8bits.FSCMIP=INTERRUPT_PRIORITY_LEVEL_1;         IPC8bits.FSCMIS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //Fail-Safe Clock Monitor
    IPC11bits.FCEIP=INTERRUPT_PRIORITY_LEVEL_1;         IPC11bits.FCEIS=INTERRUPT_SUB_PRIORITY_LEVEL_0;         //Flash Control Event
}
