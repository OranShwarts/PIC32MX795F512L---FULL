//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                              PIC32MX795F512L   -   SPI - INITIAL                                         //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
SPI:
---
The SPI module is a synchronous serial interface that is useful for communicating with external peripherals
and other microcontroller devices.

SPI MODES:
---------
1) NORMAL MODE - (SCKx) Output clock pulses ONLY when transfering data.
2) FRAMED MODE - (SCKx) Output clock pulses continuously running, even when not transfering data - NOT USING!

POWER MODES:
-----------
 * The FIFO is reset during any device Reset, but is not affected when the device enters a Power-Saving mode or
wakes up from a Power-Saving mode.

SLEEP MODE - In SLEEP mode, the SPI module is disabled.
IDLE MODE  - If SIDL=0 - Continue to operate in Idle mode - SPI acts as normal.
	     If SIDL=1 - Halt in Idle mode - SPI acts as in SLEEP mode.
*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define SPI_MASTER                      1
#define SPI_SLAVE                       0
//////////SET HERE MASTER/SLAVE:
#define SPI_SET_MODE                    SPI_MASTER
/////////////////////////////////////////
#define SPI_SPEED_20MhzMAX              0
#define SPI_SPEED_10Mhz                 1
#define SPI_SPEED_5Mhz                  3
#define SPI_SPEED_4Mhz                  4
#define SPI_SPEED_2Mhz                  9
#define SPI_SPEED_1Mhz                  19
#define SPI_SPEED_800Khz                24
#define SPI_SPEED_500Khz                39
#define SPI_SPEED_400Khz                49
#define SPI_SPEED_200Khz                99
#define SPI_SPEED_100Khz                199
#define SPI_SPEED_78p125KhzMIN          255
//////////SET HERE THE CLOCK:
unsigned char SPI_1_SPEED=              SPI_SPEED_10Mhz;
unsigned char SPI_3_SPEED=              SPI_SPEED_1Mhz;
unsigned char SPI_2_SPEED=              SPI_SPEED_10Mhz;
/////////////////////////////////////////
#define SPI_CS_1                        P_RB8   //microSD
#define SPI_CS_2                        P_RB9   //ILI9341
#define SPI_CS_3                        P_RB10  //VS1003B
/////////////////////////////////////////
unsigned char spi_data[];      //For write + read
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_SPI_1_INITIAL(void);   //microSD
void PIC32MX795F512L_SPI_3_INITIAL(void);   //VS1003B
void PIC32MX795F512L_SPI_2_INITIAL(void);   //ILI9341
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***UART 1 INITIAL***  ////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_SPI_1_INITIAL(void)
{
    if(PIC32MX795F512L_SPIno1==ENABLE_MODULE)
    {
        INTDisableInterrupts(); //Disables system wide interrupts

        SPI1CONbits.ON      =0;         //Disable SPI 1
        //SPI1CONbits.SIDL    =IDLE_SPI_1;  //CPU Idle does not affect SPI 1 operation

        //////////////////////////////////////////////NOT IN USE:
        //Not using FRAMED MODE!
        SPI1CONbits.FRMEN=0;// Framed SPI support is disabled
        SPI1CONbits.FRMSYNC=0;//Frame sync pulse output (Master mode)
        SPI1CONbits.FRMPOL=0;//Frame pulse is active-low
        SPI1CONbits.MSSEN=0;//Slave select SPI support is disabled
        SPI1CONbits.FRMSYPW=0;//Frame sync pulse is one clock wide
        SPI1CONbits.FRMCNT=0;//Generate a frame sync pulse on every data character
        SPI1CONbits.SPIFE=0;//Frame synchronization pulse precedes the first bit clock
        //////////////////////////////////////////////
        
        SPI1CONbits.ENHBUF=0;//Enhanced Buffer mode is disabled

        //////////////////////////////////////////////
        /*
         * 8 BIT 
         */
        SPI1CONbits.MODE16=0;SPI1CONbits.MODE32=0;//8-bit 
        /*
         * FSCK - Clock on SCKx pin
         * SPIxBRG=0 - MAX
         * 
         * FSCK=FPBCK/(2*(SPIxBRG+1))
         * FSCK=40,000,000/(2*(0+1))=40,000,000/2=20Mhz
         * 
         * BAUD RATE=20Mhz!
         */
        SPI1BRG=SPI_1_SPEED;
        //////////////////////////////////////////////

        SPI1CONbits.SMP=0;//Input data sampled at middle of data output time
        SPI1CONbits.CKE=1;//Serial output data changes on transition from active clock state to Idle clock state
        SPI1CONbits.CKP=0;//Idle state for clock is a low level; active state is a high level

        SPI1CONbits.MSTEN=SPI_SET_MODE;
        //////////////////////////////////////////////DEFINE PINS:
        /*
         * If we ONLY want to use SPI for transmitting data, set 'SPI1CONbits.DISSDO'='1'!!!
         */
        SPI1CONbits.DISSDO=0;//SDOx pin is controlled by the module
        
        //if(SPI1CONbits.MSTEN==SPI_MASTER)
        //{
            SPI1CONbits.SSEN=0;//SSx pin not used for Slave mode
        //}
        //else    //For SLAVE:
        //{
            //SPI1CONbits.SSEN=1;//SSx pin used for Slave mode
        //}
        //////////////////////////////////////////////
        
        spi_data[0]=SPI1BUF;    //Read to clear
        SPI1STATbits.SPIROV=0;  //Clear

        /*
         * We use interrupts for SLAVE only!
         */
        SPI1CONbits.STXISEL=0;//Interrupt is generated when the last transfer is shifted out of SPISR
                              //and transmit operations are complete
        SPI1CONbits.SRXISEL=0;//Interrupt is generated when the last word in the receive buffer is read

        //////////////////////////////////////////////
        /*
         * Set here all CS pins to high:
         */
        SPI_CS_1=1;
        //////////////////////////////////////////////

        SPI1CONbits.ON      =1;         //Enable SPI 1

        PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_SPI_FAULT_1,INTERRUPT_DISABLE);//For 'SPI1STATbits.SPIROV' (full buffer flag)
        PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_SPI_RX_1,INTERRUPT_DISABLE);
        PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_SPI_TX_1,INTERRUPT_DISABLE);
        
        INTEnableSystemMultiVectoredInt();  //ENABLE multy_vector mode
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***UART 3 INITIAL***  ////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_SPI_3_INITIAL(void)
{
    if(PIC32MX795F512L_SPIno1==ENABLE_MODULE)
    {
        INTDisableInterrupts(); //Disables system wide interrupts

        SPI3CONbits.ON      =0;         //Disable SPI 3
        //SPI1CONbits.SIDL    =IDLE_SPI_1;  //CPU Idle does not affect SPI 1 operation

        //////////////////////////////////////////////NOT IN USE:
        //Not using FRAMED MODE!
        SPI3CONbits.FRMEN=0;// Framed SPI support is disabled
        SPI3CONbits.FRMSYNC=0;//Frame sync pulse output (Master mode)
        SPI3CONbits.FRMPOL=0;//Frame pulse is active-low
        SPI3CONbits.MSSEN=0;//Slave select SPI support is disabled
        SPI3CONbits.FRMSYPW=0;//Frame sync pulse is one clock wide
        SPI3CONbits.FRMCNT=0;//Generate a frame sync pulse on every data character
        SPI3CONbits.SPIFE=0;//Frame synchronization pulse precedes the first bit clock
        //////////////////////////////////////////////

        SPI3CONbits.ENHBUF=0;//Enhanced Buffer mode is disabled

        //////////////////////////////////////////////
        /*
         * 8 BIT
         */
        SPI3CONbits.MODE16=0;SPI3CONbits.MODE32=0;//8-bit
        /*
         * FSCK - Clock on SCKx pin
         * SPIxBRG=0 - MAX
         *
         * FSCK=FPBCK/(2*(SPIxBRG+1))
         * FSCK=40,000,000/(2*(0+1))=40,000,000/2=20Mhz
         *
         * BAUD RATE=20Mhz!
         */
        SPI3BRG=SPI_3_SPEED;
        //////////////////////////////////////////////

        SPI3CONbits.SMP=0;//Input data sampled at middle of data output time
        SPI3CONbits.CKE=1;//Serial output data changes on transition from active clock state to Idle clock state
        SPI3CONbits.CKP=0;//Idle state for clock is a low level; active state is a high level

        SPI3CONbits.MSTEN=SPI_SET_MODE;
        //////////////////////////////////////////////DEFINE PINS:
        /*
         * If we ONLY want to use SPI for transmitting data, set 'SPI1CONbits.DISSDO'='1'!!!
         */
        SPI3CONbits.DISSDO=0;//SDOx pin is controlled by the module

        //if(SPI1CONbits.MSTEN==SPI_MASTER)
        //{
            SPI3CONbits.SSEN=0;//SSx pin not used for Slave mode
        //}
        //else    //For SLAVE:
        //{
            //SPI1CONbits.SSEN=1;//SSx pin used for Slave mode
        //}
        //////////////////////////////////////////////

        spi_data[0]=SPI3BUF;    //Read to clear
        SPI3STATbits.SPIROV=0;  //Clear

        /*
         * We use interrupts for SLAVE only!
         */
        SPI3CONbits.STXISEL=0;//Interrupt is generated when the last transfer is shifted out of SPISR
                              //and transmit operations are complete
        SPI3CONbits.SRXISEL=0;//Interrupt is generated when the last word in the receive buffer is read

        //////////////////////////////////////////////
        /*
         * Set here all CS pins to high:
         */
        SPI_CS_3=1;
        //////////////////////////////////////////////

        SPI3CONbits.ON      =1;         //Enable SPI 3

        PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_SPI_FAULT_3,INTERRUPT_DISABLE);//For 'SPI1STATbits.SPIROV' (full buffer flag)
        PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_SPI_RX_3,INTERRUPT_DISABLE);
        PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_SPI_TX_3,INTERRUPT_DISABLE);

        INTEnableSystemMultiVectoredInt();  //ENABLE multy_vector mode
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***UART 1 INITIAL***  ////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_SPI_2_INITIAL(void)
{
    if(PIC32MX795F512L_SPIno1==ENABLE_MODULE)
    {
        INTDisableInterrupts(); //Disables system wide interrupts

        SPI2CONbits.ON      =0;         //Disable SPI 2
        //SPI1CONbits.SIDL    =IDLE_SPI_1;  //CPU Idle does not affect SPI 1 operation

        //////////////////////////////////////////////NOT IN USE:
        //Not using FRAMED MODE!
        SPI2CONbits.FRMEN=0;// Framed SPI support is disabled
        SPI2CONbits.FRMSYNC=0;//Frame sync pulse output (Master mode)
        SPI2CONbits.FRMPOL=0;//Frame pulse is active-low
        SPI2CONbits.MSSEN=0;//Slave select SPI support is disabled
        SPI2CONbits.FRMSYPW=0;//Frame sync pulse is one clock wide
        SPI2CONbits.FRMCNT=0;//Generate a frame sync pulse on every data character
        SPI2CONbits.SPIFE=0;//Frame synchronization pulse precedes the first bit clock
        //////////////////////////////////////////////

        SPI2CONbits.ENHBUF=0;//Enhanced Buffer mode is disabled

        //////////////////////////////////////////////
        /*
         * 8 BIT
         */
        SPI2CONbits.MODE16=0;SPI2CONbits.MODE32=0;//8-bit
        /*
         * FSCK - Clock on SCKx pin
         * SPIxBRG=0 - MAX
         *
         * FSCK=FPBCK/(2*(SPIxBRG+1))
         * FSCK=40,000,000/(2*(0+1))=40,000,000/2=20Mhz
         *
         * BAUD RATE=20Mhz!
         */
        SPI2BRG=SPI_2_SPEED;
        //////////////////////////////////////////////

        SPI2CONbits.SMP=0;//Input data sampled at middle of data output time
        SPI2CONbits.CKE=1;//Serial output data changes on transition from active clock state to Idle clock state
        SPI2CONbits.CKP=0;//Idle state for clock is a low level; active state is a high level

        SPI2CONbits.MSTEN=SPI_SET_MODE;
        //////////////////////////////////////////////DEFINE PINS:
        /*
         * If we ONLY want to use SPI for transmitting data, set 'SPI1CONbits.DISSDO'='1'!!!
         */
        SPI2CONbits.DISSDO=0;//SDOx pin is controlled by the module

        //if(SPI1CONbits.MSTEN==SPI_MASTER)
        //{
            SPI2CONbits.SSEN=0;//SSx pin not used for Slave mode
        //}
        //else    //For SLAVE:
        //{
            //SPI1CONbits.SSEN=1;//SSx pin used for Slave mode
        //}
        //////////////////////////////////////////////

        spi_data[0]=SPI2BUF;    //Read to clear
        SPI2STATbits.SPIROV=0;  //Clear

        /*
         * We use interrupts for SLAVE only!
         */
        SPI2CONbits.STXISEL=0;//Interrupt is generated when the last transfer is shifted out of SPISR
                              //and transmit operations are complete
        SPI2CONbits.SRXISEL=0;//Interrupt is generated when the last word in the receive buffer is read

        //////////////////////////////////////////////
        /*
         * Set here all CS pins to high:
         */
        SPI_CS_2=1;
        //////////////////////////////////////////////

        SPI2CONbits.ON      =1;         //Enable SPI 2

        PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_SPI_FAULT_2,INTERRUPT_DISABLE);//For 'SPI1STATbits.SPIROV' (full buffer flag)
        PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_SPI_RX_2,INTERRUPT_DISABLE);
        PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_SPI_TX_2,INTERRUPT_DISABLE);

        INTEnableSystemMultiVectoredInt();  //ENABLE multy_vector mode
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------***USFULL LIBRARIES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "PIC32MX795F512L SPI_FUNCTIONS.h"

