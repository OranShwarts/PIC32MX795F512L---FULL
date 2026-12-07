//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                   microSD DRIVER - FUNCTIONS                                             //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CHECK_IF_INSERTED(void);
void microSD_INITIAL(void);
void microSD_STATUS_FLAG(void);
unsigned char microSD_CHECK_FIRST_CHARACTER_NAME(unsigned char first_char);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CHECK_IF_INSERTED(void)
{
    /*
     * Check the 'CARD DETECT pin' of microSD, and checking/setting the 'microSD_flag' value
     */

    if(microSD_CD==0)
    {
        if(microSD_flag==microSD_CARD_NO_SD)
        {
            microSD_INITIAL_CARD();             //The microSD inserted now, so we change the 'SD_flag' and doing initial and if need doing FAT16/FAT32
        }
        if(microSD_flag!=microSD_CARD_ERROR)    //If there is an error - keep the 'SD_flag' on 'error' state
        {
            microSD_flag=microSD_CARD_READY;    //The initial complete, and no errors - so we can make operation with the microSD
        }
    }
    else
    {
        microSD_flag=microSD_CARD_NO_SD;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_INITIAL(void)
{    
    unsigned char initial_clock;

    CPU_standby_LED=0;      CPU_operation_LED=0;        CPU_error_LED=0;        PIC32MX795F512L_TIMER_1_SECONDS(1);
    CPU_standby_LED=1;      CPU_operation_LED=1;        CPU_error_LED=1;        PIC32MX795F512L_TIMER_1_SECONDS(1);
    CPU_standby_LED=0;      CPU_operation_LED=0;        CPU_error_LED=0;        PIC32MX795F512L_TIMER_1_SECONDS(1);
    
    CPU_operation_LED=1;

    SPI_1_SPEED=SPI_SPEED_400Khz;                                   //For microSD initialization we need speed up to 400Khz
    PIC32MX795F512L_SPI_1_INITIAL();                                //Reset SPI for microSD with the new speed

    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_100,1);   //Delay for SD to power up

    microSD_CS=1;                                                   //Disable CS
    for(initial_clock=0;initial_clock<10;initial_clock++)           //80 clocks for initial
    {
        SPI_1_MASTER_WRITE_READ_BYTE(0xff);
    }

    microSD_flag=microSD_CARD_NOT_ERROR;                            //Reset the flag

                                                microSD_CMD_0_GO_IDLE_STATE();
    if(microSD_flag==microSD_CARD_NOT_ERROR)  { microSD_CMD_8_SEND_IF_COND();           }
    if(microSD_flag==microSD_CARD_NOT_ERROR)  { microSD_CMD_55_ACMD_41_INITIALIZATION();}
    if(microSD_flag==microSD_CARD_NOT_ERROR)  { microSD_CMD_58_READ_OCR();              }
    if(microSD_flag==microSD_CARD_NOT_ERROR)  { microSD_CMD_13_SEND_STATUS();           }
    if(microSD_flag==microSD_CARD_NOT_ERROR)  { microSD_CMD_59_CRC_ON_OFF();            }
    if(microSD_flag==microSD_CARD_NOT_ERROR)  { microSD_CMD_9_SEND_CSD();               }
    if(microSD_flag==microSD_CARD_NOT_ERROR)  { microSD_CALCULATE_CAPACITY_AND_SPEED(); }

    if(microSD_flag==microSD_CARD_NOT_ERROR)
    {
        microSD_flag=microSD_CARD_INITIALIZE;
    }

    microSD_STATUS_FLAG();
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD STATUS FLAG***  ///////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_STATUS_FLAG(void)
{
    /*
     * LED's actions
     */
    
    CPU_standby_LED=0;
    CPU_operation_LED=0;
    CPU_error_LED=0;

    switch(microSD_flag)
    {
        case microSD_CARD_INITIALIZE:    CPU_standby_LED=1;                         break;
        case microSD_CARD_READY:         CPU_standby_LED=1;  CPU_operation_LED=0;   break;
        case microSD_CARD_NOT_ERROR:     CPU_standby_LED=1;  CPU_operation_LED=1;   break;
        case microSD_CARD_NO_SD:         CPU_error_LED=1;                           break;
        case microSD_CARD_ERROR:         CPU_standby_LED=1;  CPU_error_LED=1;       break;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD_CHECK_FIRST_CHARACTER_NAME***  ////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_CHECK_FIRST_CHARACTER_NAME(unsigned char first_char)
{
    /*
     * Check the first character in the ROOT
     */

    if(first_char>=0x30 && first_char<=0x39 ||      //0-9 (ascii)
       first_char>=0x41 && first_char<=0x5a   )     //A-Z (ascii)
    {
        return 1;
    }
    else
        return 0;
}



 