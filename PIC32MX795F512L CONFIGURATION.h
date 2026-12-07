//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                              PIC32MX795F512L   -   CONFIGURATION                                         //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------
//CPU indicates LED & BUZZER:
#define CPU_standby_LED     PORTBbits.RB3   //GREEN
#define CPU_operation_LED   PORTBbits.RB4   //YELLOW
#define CPU_error_LED       PORTBbits.RB5   //RED

#define CPU_BUZZER          PORTBbits.RB2   //BUZZER
#define BUZZER_VOLUME_MUTE  1
#define BUZZER_VOLUME_20    2
#define BUZZER_VOLUME_40    3
#define BUZZER_VOLUME_60    4
#define BUZZER_VOLUME_80    5
#define BUZZER_VOLUME_100   6
unsigned char buzzer_set_volume=BUZZER_VOLUME_60;
//---------------------------------------------


#define ENABLE_MODULE   1
#define DISABL_MODULE   0
/*
 * MAKE HERE ALL THE CONFIGURATIONS YOU WANT!
 */
//INTERNAL:
#define PIC32MX795F512L_SECONDARYoscillator         ENABLE_MODULE   //Oscillator 32.768Khz only
#define PIC32MX795F512L_PREFECHchace                ENABLE_MODULE   //Use this module with high speed only!
#define PIC32MX795F512L_POWERmodes                  ENABLE_MODULE   //SLEEP+IDLE modes
#define PIC32MX795F512L_TIMERno1                    ENABLE_MODULE   //Delays in sec, msec, usec
#define PIC32MX795F512L_EXTERNALinterrupts          DISABL_MODULE   //External interrupts
#define PIC32MX795F512L_CHANGEnotification          DISABL_MODULE   //Interrups-on-change
#define PIC32MX795F512L_INPUTcaptureNO2             DISABL_MODULE   //Input capture 2 + TIMER_2
#define PIC32MX795F512L_OUTPUTcompareNO2            ENABLE_MODULE   //Output compare 2 + TIMER_3
#define PIC32MX795F512L_ADC                         DISABL_MODULE   //A/D converter
#define PIC32MX795F512L_COMPARATORno2               DISABL_MODULE   //Comparator 2
#define PIC32MX795F512L_COMPARATORno1ANDcvref       DISABL_MODULE   //Comparator 1 + CVREF
#define PIC32MX795F512L_RTCC                        ENABLE_MODULE   //Real time clock and calendar
#define PIC32MX795F512L_DMA                         DISABL_MODULE   //Direct memory access
#define PIC32MX795F512L_UARTno1                     ENABLE_MODULE   //Uart communication
#define PIC32MX795F512L_SPIno1                      ENABLE_MODULE   //Spi communication
#define PIC32MX795F512L_I2Cno2                      DISABL_MODULE   //I2c communication
#define PIC32MX795F512L_PMP                         DISABL_MODULE   //Pmp communication
//EXTERNAL:
#define PIC32MX795F512L_LCDcharacter1602            DISABL_MODULE   //LCD 16*2
#define PIC32MX795F512L_LCDgraphic12864             DISABL_MODULE   //GLCD 128*64
#define PIC32MX795F512L_ADCmcp3202                  DISABL_MODULE   //A/D spi 2 channels
#define PIC32MX795F512L_ADCmcp3208                  DISABL_MODULE   //A/D spi 8 channels
#define PIC32MX795F512L_DACmcp4922                  DISABL_MODULE   //D/A spi 2 channels
#define PIC32MX795F512L_PORTmcp23S17                DISABL_MODULE   //Port spi - 16 bits
#define PIC32MX795F512L_EEPROM25lc1024              DISABL_MODULE   //EEPROM spi 1Mbit
#define PIC32MX795F512L_EEPROM24lc512               DISABL_MODULE   //EEPROM i2c 512Kbit
#define PIC32MX795F512L_PORTmcp23017                DISABL_MODULE   //Port i2c - 16 bits
#define PIC32MX795F512L_EEPROM24fc1026              DISABL_MODULE   //EEPROM i2c 1Mbit
#define PIC32MX795F512L_RTCCmcp7940n                DISABL_MODULE   //Rtcc + sram 64 bytes
#define PIC32MX795F512L_FLASHsst39vf040             DISABL_MODULE   //Flash pmp 512Kbyte
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------***USFULL LIBRARIES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//CONFIGURATION:
#include "PIC32MX795F512L CONFIG_WORDS.h"
#include "PIC32MX795F512L DELAYS.h"
#include "PIC32MX795F512L PREFETCH_CACHE.h"
#include "PIC32MX795F512L INTERRUPT.h"
#include "PIC32MX795F512L PORTS.h"
#include "PIC32MX795F512L TIMER_1.h"
#include "PIC32MX795F512L UART_INITIAL.h"
#include "PIC32MX795F512L SPI_INITIAL.h"
#include "PIC32MX795F512L TIMERS.h"
#include "PIC32MX795F512L OUTPUT_COMPARE.h"
#include "PIC32MX795F512L microSD_MAIN.h"
#include "PIC32MX795F512L VS1003B_MAIN.h"
#include "PIC32MX795F512L ILI9341_MAIN.h"
#include "PIC32MX795F512L 74922_KEYBOARD_4_4.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_CONFIGURATION(void);
void BUZZER_MAKE_SOUND(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***CONFIGURATING THE PIC***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_CONFIGURATION(void)
{
    DELAY_1msec;    //Delay for power-up
    
    PIC32MX795F512L_PREFECH_CACHE_INITIAL();
    PIC32MX795F512L_INTERRUPT_INITIAL();
    PIC32MX795F512L_PORTS_INITIAL();
    PIC32MX795F512L_UART_2_INITIAL();
    PIC32MX795F512L_SPI_1_INITIAL();    //microSD
    PIC32MX795F512L_SPI_3_INITIAL();    //VS1003B
    PIC32MX795F512L_SPI_2_INITIAL();    //ILI9341
    VS1003B_INITIAL();
    PIC32MX795F512L_OUTPUT_COMPARE_2_INITIAL();
    //ILI9341_INITIAL();
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***CONFIGURATING THE PIC***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void BUZZER_MAKE_SOUND(void)
{
    /*The delay between '1' and '0' is the volume!*/
    switch(buzzer_set_volume)
    {
        case BUZZER_VOLUME_MUTE:    break;
        case BUZZER_VOLUME_20:      CPU_BUZZER=1;  PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_1,1);     CPU_BUZZER=0;    break;
        case BUZZER_VOLUME_40:      CPU_BUZZER=1;  PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_5,1);     CPU_BUZZER=0;    break;
        case BUZZER_VOLUME_60:      CPU_BUZZER=1;  PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_10,1);    CPU_BUZZER=0;    break;
        case BUZZER_VOLUME_80:      CPU_BUZZER=1;  PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_50,1);    CPU_BUZZER=0;    break;
        case BUZZER_VOLUME_100:     CPU_BUZZER=1;  PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_100,1);   CPU_BUZZER=0;    break;
    }
}
