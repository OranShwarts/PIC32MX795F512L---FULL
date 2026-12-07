//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                    microSD DRIVER - COMMANDS                                             //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * SDSC need CMD16 to set the block to 512 bytes.
 * SDHC doesn't need CMD16, because 512 bytes for block is the default and only option.
 *
 * The argument of CMD17/CMD24:
 * SDSC - byte unit address.
 * SDHC - block (512 bytes) unit address.
*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CMD_0_GO_IDLE_STATE(void);
void microSD_CMD_8_SEND_IF_COND(void);
void microSD_CMD_55_ACMD_41_INITIALIZATION(void);
void microSD_CMD_58_READ_OCR(void);
void microSD_CMD_13_SEND_STATUS(void);
void microSD_CMD_59_CRC_ON_OFF(void);
void microSD_CMD_9_SEND_CSD(void);
void microSD_CMD_16_SET_BLOCKLEN(unsigned long block_len);
void microSD_CMD_17_READ_BLOCK(unsigned long address,unsigned long block_len);  //SDSC=Address in bytes!
                                                                                //SDHC=Address in sectors (multiply of 512)!
void microSD_CMD_24_WRITE_BLOCK(unsigned long address,unsigned long block_len); //SDSC=Address in bytes!
                                                                                //SDHC=Address in sectors (multiply of 512)!
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CMD 0 GO IDLE STATE***  ///////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CMD_0_GO_IDLE_STATE(void)
{
    /*
     * Command 0 - Resets the SD Card
     */
    
    unsigned char respons_R1;

    microSD_CS=0;                                       //Enable CS
    SPI_1_MASTER_WRITE_READ_BYTE(0x40);                 //Command
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 4 (MSB)
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 3
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 2
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 1 (LSB)
    SPI_1_MASTER_WRITE_READ_BYTE(0x95);                 //CRC

    while(respons_R1!=0x01)
    {
        respons_R1=SPI_1_MASTER_WRITE_READ_BYTE(0xff);  //Dummy data (0xff) to get the response R1
    }

    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                 //Dummy data (0xff) to finish the command+response
    microSD_CS=1;                                       //Disable CS

    if(respons_R1==0x01)                                //No error + IDLE_STATE bit0='1'
    {
        microSD_flag=microSD_CARD_NOT_ERROR;
    }
    else                                                //There is an error
    {
        microSD_flag=microSD_CARD_ERROR;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CMD 8 SEND IF COND***  ////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CMD_8_SEND_IF_COND(void)
{
    /*
     * Command 8 - Check voltage on microSD
     */

    unsigned char respons_R1=0xff,data_byte_number;

    microSD_CS=0;                                                               //Enable CS
    SPI_1_MASTER_WRITE_READ_BYTE(0x48);                                         //Command
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                                         //Argument byte 4 (MSB)
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                                         //Argument byte 3
    SPI_1_MASTER_WRITE_READ_BYTE(0x01);                                         //Argument byte 2
    SPI_1_MASTER_WRITE_READ_BYTE(0xaa);                                         //Argument byte 1 (LSB)
    SPI_1_MASTER_WRITE_READ_BYTE(0x87);                                         //CRC

    while(respons_R1==0xff)                                                     //Response R1 always starts with '0' (bit 7 - MSB) - so we wait to this bit!
    {
        respons_R1=SPI_1_MASTER_WRITE_READ_BYTE(0xff);                          //Dummy data (0xff) to get the response R1
    }

    for(data_byte_number=4;data_byte_number>0;data_byte_number--)               //Read the 4 bytes of DATA of CMD8
    {
        microSD_data[data_byte_number-1]=SPI_1_MASTER_WRITE_READ_BYTE(0xff);    //Dummy data (0xff) to get the DATA
    }

    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                         //Dummy data (0xff) to finish the command+response
    microSD_CS=1;                                                               //Disable CS

    if(respons_R1==0x01 && microSD_data[1]==0x01 && microSD_data[0]==0xaa)      //No error + IDLE_STATE bit0='1'
    {
        microSD_flag=microSD_CARD_NOT_ERROR;
    }
    else                                                                        //There is an error
    {
        microSD_flag=microSD_CARD_ERROR;         
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CMD 55 ACMD 41 INITIALIZATION***  /////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CMD_55_ACMD_41_INITIALIZATION(void)
{
    /*
     * Command 55+ACMD 41 - Initial the SD Card, with limit time by counter
     */

    unsigned char respons_R1=0xff;
    unsigned int check_1=1000,check_2;

    microSD_CS=0;                                           //Enable CS

    while(respons_R1!=0x00 && check_1!=0)
    {
        check_1--;

        /* CMD55 */
        SPI_1_MASTER_WRITE_READ_BYTE(0x77);                 //Command
        SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 4 (MSB)
        SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 3
        SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 2
        SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 1 (LSB)
        SPI_1_MASTER_WRITE_READ_BYTE(0xff);                 //CRC

        check_2=1000;
        respons_R1=0xff;
        while(respons_R1==0xff && check_2!=0)                             //Response R1 always starts with '0' (bit 7 - MSB) - so we wait to this bit!
        {
            respons_R1=SPI_1_MASTER_WRITE_READ_BYTE(0xff);  //Dummy data (0xff) to get the response R1
            check_2--;
        }

        SPI_1_MASTER_WRITE_READ_BYTE(0xff);                 //Dummy data (0xff) to finish the command+response

        if(check_2!=0)
        {
            /* ACMD41 */
            SPI_1_MASTER_WRITE_READ_BYTE(0x69);                 //Command
            SPI_1_MASTER_WRITE_READ_BYTE(0x40);                 //Argument byte 4 (MSB)
            SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 3
            SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 2
            SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 1 (LSB)
            SPI_1_MASTER_WRITE_READ_BYTE(0xff);                 //CRC

            check_2=1000;
            respons_R1=0xff;
            while(respons_R1==0xff && check_2!=0)                             //Response R1 always starts with '0' (bit 7 - MSB) - so we wait to this bit!
            {
                respons_R1=SPI_1_MASTER_WRITE_READ_BYTE(0xff);  //Dummy data (0xff) to get the response R1
                check_2--;
            }

            SPI_1_MASTER_WRITE_READ_BYTE(0xff);                 //Dummy data (0xff) to finish the command+response
        }
        else
        {
            check_1=0;  //Stop loop
        }
    }

    microSD_CS=1;                                           //Disable CS

    if(check_1==0)                                            //There is an error
    {
        microSD_flag=microSD_CARD_ERROR;
        printf("\rERROR - CAN'T INITIAL THE microSD!");
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CMD 58 READ OCR***  ///////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CMD_58_READ_OCR(void)
{
    /*
     * Command 58 - Reads the OCR register of a card, and find out the kind of the SD (SDSC or SDHC)
     */

    unsigned char respons_R1=0xff,data_byte_number;

    microSD_CS=0;                                                               //Enable CS
    SPI_1_MASTER_WRITE_READ_BYTE(0x7a);                                         //Command
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                                         //Argument byte 4 (MSB)
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                                         //Argument byte 3
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                                         //Argument byte 2
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                                         //Argument byte 1 (LSB)
    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                         //CRC

    while(respons_R1==0xff)                                                     //Response R1 always starts with '0' (bit 7 - MSB) - so we wait to this bit!
    {
        respons_R1=SPI_1_MASTER_WRITE_READ_BYTE(0xff);                          //Dummy data (0xff) to get the response R1
    }

    for(data_byte_number=4;data_byte_number>0;data_byte_number--)               //Read the 4 bytes of OCR register
    {
        microSD_data[data_byte_number-1]=SPI_1_MASTER_WRITE_READ_BYTE(0xff);    //Dummy data (0xff) to get the DATA
    }

    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                         //Dummy data (0xff) to finish the command+response
    microSD_CS=1;                                                               //Disable CS

    if(respons_R1==0x00)                                                        //No error  => than we find the kind of the SD
    {
        microSD_flag=microSD_CARD_NOT_ERROR;
        
        //********** Here we find out the SD kind **********
        respons_R1=microSD_data[3];
        respons_R1=respons_R1 & 0b11000000;                                     //keep bit 31 (busy/ready)  +   bit 30 (CCS0-card capacity select)

        if(respons_R1==0b10000000)                                              //The SD is ready and SD standard capacity (SDSC)
        {
            microSD_flag=microSD_CARD_ERROR;                               //SDSC
        }

        if(respons_R1==0b11000000)                                              //The SD is ready and SD high capacity (SDHC)
        {
            microSD_flag=microSD_CARD_NOT_ERROR;                                //SDHC
        }

        if(respons_R1==0b01000000 && respons_R1==0b00000000)                    //Bit 31='0' - there is an error
        {
            microSD_flag=microSD_CARD_ERROR;
        }
    }

    else                                                                        //There is an error
    {
        microSD_flag=microSD_CARD_ERROR;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CMD 13 SEND STATUS***  ////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CMD_13_SEND_STATUS(void)
{
    /*
     * Command 13 - Asks the selected card to send its Status register
     */

    unsigned char respons_R1=0xff,data;

    microSD_CS=0;                                       //Enable CS
    SPI_1_MASTER_WRITE_READ_BYTE(0x4d);                 //Command
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 4 (MSB)
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 3
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 2
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 1 (LSB)
    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                 //CRC

    while(respons_R1==0xff)                             //Response R1 always starts with '0' (bit 7 - MSB) - so we wait to this bit!
    {
        respons_R1=SPI_1_MASTER_WRITE_READ_BYTE(0xff);  //Dummy data (0xff) to get the response R1
    }

    data=SPI_1_MASTER_WRITE_READ_BYTE(0xff);            //Dummy data (0xff) to get the DATA

    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                 //Dummy data (0xff) to finish the command+response
    microSD_CS=1;                                       //Disable CS

    if(respons_R1==0x00 && data==0x00)                  //No error
    {
        microSD_flag=microSD_CARD_NOT_ERROR;
    }
    else                                                //There is an error if the 2 bytes doesn't '0'
    {
        microSD_flag=microSD_CARD_ERROR;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CMD 59 CRC ON OFF***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CMD_59_CRC_ON_OFF(void)
{
    /*
     * Command 59 - Turns the CRC option on or off
     */

    unsigned char respons_R1=0xff;

    microSD_CS=0;                                       //Enable CS
    SPI_1_MASTER_WRITE_READ_BYTE(0x7b);                 //Command
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 4 (MSB)
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 3
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 2
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                 //Argument byte 1 (LSB) = 0x00-crc off for SPI mode
    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                 //CRC

    while(respons_R1==0xff)                             //Response R1 always starts with '0' (bit 7 - MSB) - so we wait to this bit!
    {
        respons_R1=SPI_1_MASTER_WRITE_READ_BYTE(0xff);  //Dummy data (0xff) to get the response R1
    }

    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                 //Dummy data (0xff) to finish the command+response
    microSD_CS=1;                                       //Disable CS

    if(respons_R1==0x00)                                //No error
    {
        microSD_flag=microSD_CARD_NOT_ERROR;
    }
    else                                                //There is an error
    {
        microSD_flag=microSD_CARD_ERROR;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CMD 9 SEND CSD***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CMD_9_SEND_CSD(void)
{
    /*
     * Command 9 - Asks the selected card to send its card specific data(CSD), the data is use with the 'microSD_CALCULATE_CAPACITY_AND_SPEED()' function
     */

    unsigned char respons_R1=0xff,data_byte_number;

    microSD_CS=0;                                                                       //Enable CS
    SPI_1_MASTER_WRITE_READ_BYTE(0x49);                                                 //Command
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                                                 //Argument byte 4 (MSB)
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                                                 //Argument byte 3
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                                                 //Argument byte 2
    SPI_1_MASTER_WRITE_READ_BYTE(0x00);                                                 //Argument byte 1 (LSB)
    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                                 //CRC

    while(respons_R1==0xff)                                                             //Response R1 always starts with '0' (bit 7 - MSB) - so we wait to this bit!
    {
        respons_R1=SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                  //Dummy data (0xff) to get the response R1
    }

    if(respons_R1==0x00)                                                                //No error
    {
        respons_R1=0xff;
        while(respons_R1==0xff)                                                         //'START_BLOCK' always ends with '0' (bit 0 - LSB) - so we wait to this bit - '11111110'
        {
            respons_R1=SPI_1_MASTER_WRITE_READ_BYTE(0xff);                              //Dummy data (0xff) to get the 'START_BLOCK'
        }

        if(respons_R1==0xfe)                                                            //If 'START_BLOCK'
        {
            for(data_byte_number=16;data_byte_number>0;data_byte_number--)
            {
                microSD_data[data_byte_number-1]=SPI_1_MASTER_WRITE_READ_BYTE(0xff);    //Dummy data (0xff) to get the DATA
            }
                
            SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                         //Dummy data (0xff) to get the CRC
            SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                         //Dummy data (0xff) to get the CRC
                
            microSD_flag=microSD_CARD_NOT_ERROR;
        }

        else                                                                            //There is an error
        {
            microSD_flag=microSD_CARD_ERROR;
        }
    }

    else                                                                                //There is an error
    {
        microSD_flag=microSD_CARD_ERROR;
    }

    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                                 //Dummy data (0xff) to finish the command+response
    microSD_CS=1;                                                                       //Disable CS
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CMD 16 SET BLOCKLEN***  ///////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CMD_16_SET_BLOCKLEN(unsigned long block_len)
{
    /*
     * Command 16 - Selects a block length (in bytes) for all following block commands (read & write)
     */

    unsigned char respons_R1=0xff,byte_0,byte_1,byte_2,byte_3;

    byte_0=block_len;                                   //LSB
    block_len=(block_len>>8);   byte_1=block_len;
    block_len=(block_len>>8);   byte_2=block_len;
    block_len=(block_len>>8);   byte_3=block_len;       //MSB

    microSD_CS=0;                                       //Enable CS
    SPI_1_MASTER_WRITE_READ_BYTE(0x50);                 //Command
    SPI_1_MASTER_WRITE_READ_BYTE(byte_3);               //Argument byte 4 (MSB)
    SPI_1_MASTER_WRITE_READ_BYTE(byte_2);               //Argument byte 3
    SPI_1_MASTER_WRITE_READ_BYTE(byte_1);               //Argument byte 2
    SPI_1_MASTER_WRITE_READ_BYTE(byte_0);               //Argument byte 1 (LSB)
    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                 //CRC

    while(respons_R1==0xff)                             //Response R1 always starts with '0' (bit 7 - MSB) - so we wait to this bit!
    {
        respons_R1=SPI_1_MASTER_WRITE_READ_BYTE(0xff);  //Dummy data (0xff) to get the response R1
    }

    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                 //Dummy data (0xff) to finish the command+response
    microSD_CS=1;                                       //Disable CS

    if(respons_R1==0x00)                                //No error
    {
        microSD_flag=microSD_CARD_NOT_ERROR;
    }
    else                                                //There is an error
    {
        microSD_flag=microSD_CARD_ERROR;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CMD 17 READ BLOCK***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CMD_17_READ_BLOCK(unsigned long address,unsigned long block_len)
{
    /*
     * Command 17 - Read a block
     */

    unsigned char respons_R1=0xff,byte_0,byte_1,byte_2,byte_3;
    unsigned int data_byte_number;

    byte_0=address;                                                                     //LSB
    address=(address>>8);   byte_1=address;
    address=(address>>8);   byte_2=address;
    address=(address>>8);   byte_3=address;                                             //MSB

    microSD_CS=0;                                                                       //Enable CS
    SPI_1_MASTER_WRITE_READ_BYTE(0x51);                                                 //Command
    SPI_1_MASTER_WRITE_READ_BYTE(byte_3);                                               //Argument byte 4 (MSB)
    SPI_1_MASTER_WRITE_READ_BYTE(byte_2);                                               //Argument byte 3
    SPI_1_MASTER_WRITE_READ_BYTE(byte_1);                                               //Argument byte 2
    SPI_1_MASTER_WRITE_READ_BYTE(byte_0);                                               //Argument byte 1 (LSB)
    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                                 //CRC

    while(respons_R1==0xff)                                                             //Response R1 always starts with '0' (bit 7 - MSB) - so we wait to this bit!
    {
        respons_R1=SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                  //Dummy data (0xff) to get the response R1
    }

    if(respons_R1==0x00)                                                                //No error
    {
        respons_R1=0xff;
        while(respons_R1==0xff)                                                         //'START_BLOCK' always ends with '0' (bit 0 - LSB) - so we wait to this bit - '11111110'
        {
            respons_R1=SPI_1_MASTER_WRITE_READ_BYTE(0xff);                              //Dummy data (0xff) to get the 'START_BLOCK'
        }

        if(respons_R1==0xfe)                                                            //If 'START_BLOCK'
        {
            for(data_byte_number=16;data_byte_number<block_len+16;data_byte_number++)   //The data start from place 16!
            {
                microSD_data[data_byte_number]=SPI_1_MASTER_WRITE_READ_BYTE(0xff);      //Dummy data (0xff) to get the DATA
            }

            SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                         //Dummy data (0xff) to get the CRC
            SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                         //Dummy data (0xff) to get the CRC
        
            microSD_flag=microSD_CARD_NOT_ERROR;
        }
        
        else                                                                            //There is an error
        {
            microSD_flag=microSD_CARD_ERROR;
        }
    }

    else                                                                                //There is an error
    {
        microSD_flag=microSD_CARD_ERROR;
    }

    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                                 //Dummy data (0xff) to finish the command+response
    microSD_CS=1;                                                                       //Disable CS
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CMD 24 WRITE BLOCK***  ////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CMD_24_WRITE_BLOCK(unsigned long address,unsigned long block_len)
{
    /*
     * Command 24 - Write a block
     */

    unsigned char respons_R1=0xff,byte_0,byte_1,byte_2,byte_3;
    unsigned int data_byte_number;

    byte_0=address;                                                                 //LSB
    address=(address>>8);   byte_1=address;
    address=(address>>8);   byte_2=address;
    address=(address>>8);   byte_3=address;                                         //MSB

    microSD_CS=0;                                                                   //Enable CS
    SPI_1_MASTER_WRITE_READ_BYTE(0x58);                                             //Command
    SPI_1_MASTER_WRITE_READ_BYTE(byte_3);                                           //Argument byte 4 (MSB)
    SPI_1_MASTER_WRITE_READ_BYTE(byte_2);                                           //Argument byte 3
    SPI_1_MASTER_WRITE_READ_BYTE(byte_1);                                           //Argument byte 2
    SPI_1_MASTER_WRITE_READ_BYTE(byte_0);                                           //Argument byte 1 (LSB)
    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                             //CRC

    while(respons_R1==0xff)                                                         //Response R1 always starts with '0' (bit 7 - MSB) - so we wait to this bit!
    {
        respons_R1=SPI_1_MASTER_WRITE_READ_BYTE(0xff);                              //Dummy data (0xff) to get the response R1
    }

    if(respons_R1==0x00)                                                            //No error
    {
        SPI_1_MASTER_WRITE_READ_BYTE(0b11111110);                                   //'START_BLOCK' - '11111110'

        for(data_byte_number=16;data_byte_number<block_len+16;data_byte_number++)   //The data start from place 16!
        {
            SPI_1_MASTER_WRITE_READ_BYTE(microSD_data[data_byte_number]);           //The PIC write to the microSD the DATA
        }

        SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                         //The PIC write to the microSD the CRC
        SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                         //The PIC write to the microSD the CRC

        respons_R1=0xff;
        while(respons_R1==0xff)                                                     //Wait to get the 'DATA RESPONSE'
        {
            respons_R1=SPI_1_MASTER_WRITE_READ_BYTE(0xff);                          //Dummy data (0xff) to get the 'DATA RESPONSE'
        }

        respons_R1= respons_R1 & 0b00011111;                                        //Delete 3 high bits
        if(respons_R1==0b00000101)                                                  //If data accepted (microSD confirm)
        {
            microSD_flag=microSD_CARD_NOT_ERROR;

            respons_R1=0;                                                           //If 'respons_R1'='0x00' - microSD busy, when it be '0xff' - not busy
            while(respons_R1==0)                                                    //Wait here because microSD is busy
            {
                respons_R1=SPI_1_MASTER_WRITE_READ_BYTE(0xff);
            }
        }

        else                                                                        //There is an error
        {
            microSD_flag=microSD_CARD_ERROR;
        }
    }

    else                                                                            //There is an error
    {
        microSD_flag=microSD_CARD_ERROR;
    }

    SPI_1_MASTER_WRITE_READ_BYTE(0xff);                                             //Dummy data (0xff) to finish the command+response
    microSD_CS=1;                                                                   //Disable CS
}
