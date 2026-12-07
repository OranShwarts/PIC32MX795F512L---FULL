//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                      VS1003B DRIVER - MAIN                                               //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * VS1003B:
 * Can decode MP3 files with all bit rates:
 * MPEG-1: 32Kbps-320Kbps
 * MPEG-2: 8Kbps-320Kbps
 * WAV: records
 *
 * Can encode WAV files:
 * 8KHz  (32Kbps)
 *
 * Encode can be rom 2 sources:
 * Microphone - record from mic soldered to the PCB
 * Line in    - record from external player (like PC or MP3 player)
 * 
 * Has 2 SPI buses:
 * SCI - COMMANDS - uses PIC32's internal SPI module, speed=5Mhz max
 * SDI - AUDIO DATA - software SPI, so the speed is by the PIC32's speed
 *
 * Earphone = 30hom (max)
 * Microphone=100Khom (max)
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define VS1003B_CLK             P_RD15
#define VS1003B_SDO             P_RF8
#define VS1003B_CS_sci          SPI_CS_3    //RB10 pin
#define VS1003B_CS_sdi          P_RA0
#define VS1003B_XRESRT          P_RC1
#define VS1003B_DREQ            P_RC2
#define VS1003B_STOP_RECORDING  P_RA5
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------***USFULL LIBRARIES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "PIC32MX795F512L VS1003B_VARIABLE.h"
#include "PIC32MX795F512L VS1003B_FUNCTIONS.h"
#include "PIC32MX795F512L VS1003B_PLAY_MUSIC.h"
#include "PIC32MX795F512L VS1003B_RECORDING.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_INITIAL(void); //Initial as 'PLAY MUSIC' mode
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_INITIAL(void)
{
    unsigned int check_chip_version;

    CPU_standby_LED=1;PIC32MX795F512L_TIMER_1_SECONDS(1);CPU_standby_LED=0;

    /*Slow SPI_3 speed*/
    SPI_3_SPEED=SPI_SPEED_1Mhz;
    PIC32MX795F512L_SPI_3_INITIAL();

    VS1003B_HARDWARE_RESET();

    VS1003B_SOFTEARE_RESET();
    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_1,1);

    VS1003B_WRITE_COMMAND(VS1003B_reg_CLOCKF_address,0xc000);//SC_MULT=6 (XTALI*4.0) = 12,288,000*4.0=49.152MHz, SC_ADD=0-unused(MAX SPEED)
    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_1,1);

    /*CHECK CHIP VERSION*/
    check_chip_version=VS1003B_READ_COMMAND(VS1003B_reg_STATUS_address);
    check_chip_version=check_chip_version & 0b0000000000110000; //Delete all bits except 'SS_VER'

    if(check_chip_version==0b0000000000110000)    //Check if the chip is 'VS1003'
    {
        VS1003B_TESTS();

        if(VS1003B_flag==VS1003B_NOT_ERROR)
        {
            VS1003B_HARDWARE_RESET();

            VS1003B_SOFTEARE_RESET();
            PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_1,1);

            VS1003B_WRITE_COMMAND(VS1003B_reg_CLOCKF_address,0xc000);//SC_MULT=6 (XTALI*4.0) = 12,288,000*4.0=49.152MHz, SC_ADD=0-unused(MAX SPEED)
            PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_1,1);

            while(VS1003B_DREQ==0);                                     //Wait until DREQ is high

            /*Speed up SPI_3 speed*/
            SPI_3_SPEED=SPI_SPEED_5Mhz;
            PIC32MX795F512L_SPI_3_INITIAL();

            printf("\rINITIAL VS1003B: MUSIC MODE");
            CPU_operation_LED=1;PIC32MX795F512L_TIMER_1_SECONDS(1);CPU_operation_LED=0; //1 seconds

            VS1003B_SET_VOLUME(VS1003B_VOL_70);   //Set the volume

            VS1003B_MUTE_BASS();

            CPU_standby_LED=1;   //Set the volume

            VS1003B_flag=VS1003B_READY;
        }
        else
        {printf("\rINITIAL VS1003B: ERROR");
            //Error!
            CPU_standby_LED=0;
            CPU_operation_LED=0;
            CPU_error_LED=1;
            VS1003B_flag=VS1003B_ERROR;
        }
    }
    else
    {printf("\rINITIAL VS1003B: ERROR");
        //Error!
        CPU_standby_LED=0;
        CPU_operation_LED=0;
        CPU_error_LED=1;
        VS1003B_flag=VS1003B_ERROR;
    }
}
