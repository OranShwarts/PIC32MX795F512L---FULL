//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                              PIC32MX795F512L   -   CONFIG WORDS                                          //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//ICSP 
#pragma config ICESEL       =ICS_PGx1       //In-Circuit Emulator/Debugger Communication Channel Select
/*
 * ICESEL = ICS_PGx1    => ICE EMUC1/EMUD1 pins shared with PGC1/PGD1
 * ICESEL = ICS_PGx2    => ICE EMUC2/EMUD2 pins shared with PGC2/PGD2
 */

//POSC - setting the Posc
/*
 * Posc SPEED IS: 80 Mhz
 */
#pragma config POSCMOD      =HS             //Primary Oscillator Configuration
#pragma config FNOSC        =PRIPLL         //Oscillator Selection
#pragma config FPLLIDIV     =DIV_2          //PLL Input Divider                 
#pragma config FPLLMUL      =MUL_20         //PLL Multiplier
#pragma config FPLLODIV     =DIV_1          //PLL Output Divider
/*
----------------------------------------------------------------------------------------------------------
Action: |   OSCILLATOR=8Mhz   |   FPLLIDIV=DIV_2  |     FPLLMUL     |   FPLLODIV     |       SPEED       |
Value : |         8Mhz        |   8Mhz / 2 = 4Mhz |4Mhz * MUL_x = ? |? / DIV_x = Posc|       Posc        |
----------------------------------------------------------------------------------------------------------
                                                        MUL_16          DIV_64          POSC_1_MHZmin
                                                        MUL_16          DIV_32          POSC_2_MHZ
                                                        MUL_24          DIV_32          POSC_3_MHZ
                                                        MUL_16          DIV_16          POSC_4_MHZ
                                                        MUL_20          DIV_16          POSC_5_MHZ
                                                        MUL_24          DIV_16          POSC_6_MHZ
                                                        MUL_16          DIV_8           POSC_8_MHZ
                                                        MUL_18          DIV_8           POSC_9_MHZ
                                                        MUL_20          DIV_8           POSC_10_MHZ
                                                        MUL_24          DIV_8           POSC_12_MHZ
                                                        MUL_15          DIV_4           POSC_15_MHZ
                                                        MUL_16          DIV_4           POSC_16_MHZ
                                                        MUL_17          DIV_4           POSC_17_MHZ
                                                        MUL_18          DIV_4           POSC_18_MHZ
                                                        MUL_19          DIV_4           POSC_19_MHZ
                                                        MUL_20          DIV_4           POSC_20_MHZ
                                                        MUL_21          DIV_4           POSC_21_MHZ
                                                        MUL_24          DIV_4           POSC_24_MHZ
                                                        MUL_15          DIV_2           POSC_30_MHZ
                                                        MUL_16          DIV_2           POSC_32_MHZ
                                                        MUL_17          DIV_2           POSC_34_MHZ
                                                        MUL_18          DIV_2           POSC_36_MHZ
                                                        MUL_19          DIV_2           POSC_38_MHZ
                                                        MUL_20          DIV_2           POSC_40_MHZ
                                                        MUL_21          DIV_2           POSC_42_MHZ
                                                        MUL_24          DIV_2           POSC_48_MHZ
                                                        MUL_15          DIV_1           POSC_60_MHZ
                                                        MUL_16          DIV_1           POSC_64_MHZ
                                                        MUL_17          DIV_1           POSC_68_MHZ
                                                        MUL_18          DIV_1           POSC_72_MHZ
                                                        MUL_19          DIV_1           POSC_76_MHZ
                                                        MUL_20          DIV_1           POSC_80_MHZmin
*/

//PERIPHERAL BUS CLOCK
#pragma config FPBDIV       =DIV_2          //Peripheral Bus Clock Divisor Default Value
/*
 * FPBDIV = DIV_1    => Pb_Clk is Posc/1
 * FPBDIV = DIV_2    => Pb_Clk is Posc/2
 * FPBDIV = DIV_4    => Pb_Clk is Posc/4
 * FPBDIV = DIV_8    => Pb_Clk is Posc/8
 */

//SOSC
#pragma config FSOSCEN      =ON             //Secondary Oscillator Enable
/*
 * FSOSCEN = OFF    => Disabled
 * FSOSCEN = ON     => Enabled
 */

//WATCHDOT TIMER
#pragma config FWDTEN       =OFF            //Watchdog Timer Enable
#pragma config WDTPS        =PS1048576      //Watchdog Timer Postscale Select

//USB
#pragma config UPLLEN       =OFF            //USB PLL Enable
#pragma config UPLLIDIV     =DIV_2          //USB PLL Input Divider => Posc=8Mhz/2=4*24=96/2=48Mhz
#pragma config FVBUSONIO    =OFF            //USB VBUSON Selection
#pragma config FUSBIDIO     =OFF            //USB USBID Selection

//CAN
#pragma config FCANIO       =OFF            //CAN I/O Pin Selection

//ETHERNET
#pragma config FETHIO       =OFF            //Ethernet I/O Pin Selection
#pragma config FMIIEN       =OFF            //Ethernet MII Enable

//MEMORY PROTECT
#pragma config CP           =OFF            //Code-Protect
#pragma config BWP          =OFF            //Boot Flash Write-Protect
#pragma config PWP          =OFF            //Program Flash Write-Protect
#pragma config DEBUG        =OFF            //Background Debugger Enable

//OTHERS
#pragma config FCKSM        =CSDCMD         //Clock Switching and Monitor Selection Configuration
#pragma config OSCIOFNC     =OFF            //CLKO Enable Configuration
#pragma config IESO         =OFF            //Internal External Switchover
#pragma config FSRSSEL      =PRIORITY_0     //SRS Select
