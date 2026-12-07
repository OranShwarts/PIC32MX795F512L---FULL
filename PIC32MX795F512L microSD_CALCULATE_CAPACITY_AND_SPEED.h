//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                          microSD DRIVER - CALCULATE CAPACITY AND SPEED                                   //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CALCULATE_CAPACITY_AND_SPEED(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CALCULATE CAPACITY AND SPEED***  //////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_CALCULATE_CAPACITY_AND_SPEED(void)
{
    /*
     * Calculating block size, max speed, and microSD total capacity, using CSD data we recieved from CMD 9
     */

    unsigned int block_length;
    unsigned char data_1,data_2;
    unsigned long c_size;

    //********** READ_BL_LEN **********
    data_1=microSD_data[10];                                    //CSD Bits 80-83 ver 1 + ver 2 (SDSC+SDHC)
    data_1=data_1 & 0x0f;                                       //Delete the high bits

    switch(data_1)
    {
        case 0x09:  block_length=512;   break;                  //Block size=512 bytes
        default:    microSD_flag=microSD_CARD_ERROR;            //Error
    }

    //********** TRAN_SPEED **********
    data_1=microSD_data[12];                                    //CSD Bits 96-103 ver 1 + ver 2 (SDSC+SDHC)
    data_2=data_1 & 0x07;                                       //Delete all bits except bit0-bit2

    data_1=data_1 & 0b01111000;                                 //Delete all bits except bit3-bit6
    data_1=data_1>>3;                                           //Move to the right

    if(data_2==2)                                               //In MB/s
    {
        switch(data_1)
        {
            case 0x01: SPI_1_SPEED=SPI_SPEED_10Mhz;       break;  //1.0 * 10 =10Mhz
            case 0x02: SPI_1_SPEED=SPI_SPEED_10Mhz;       break;  //1.0 * 10 =12Mhz
            case 0x03: SPI_1_SPEED=SPI_SPEED_10Mhz;       break;  //1.0 * 10 =13Mhz
            case 0x04: SPI_1_SPEED=SPI_SPEED_10Mhz;       break;  //1.0 * 10 =15Mhz
            case 0x05: SPI_1_SPEED=SPI_SPEED_10Mhz;       break;  //1.0 * 10 =20Mhz
            /////////////////////////////////////////////////////////////////////
            /*THE DEFAULT SPEED FOR ALL microSD*/
            case 0x06: SPI_1_SPEED=SPI_SPEED_10Mhz;       break;  //1.0 * 10 =25Mhz
            /////////////////////////////////////////////////////////////////////
            case 0x07: SPI_1_SPEED=SPI_SPEED_20MhzMAX;    break;  //1.0 * 10 =30Mhz
            case 0x08: SPI_1_SPEED=SPI_SPEED_20MhzMAX;    break;  //1.0 * 10 =35Mhz
            case 0x09: SPI_1_SPEED=SPI_SPEED_20MhzMAX;    break;  //1.0 * 10 =40Mhz
            case 0x0a: SPI_1_SPEED=SPI_SPEED_20MhzMAX;    break;  //1.0 * 10 =45Mhz
            case 0x0b: SPI_1_SPEED=SPI_SPEED_20MhzMAX;    break;  //1.0 * 10 =50Mhz
            case 0x0c: SPI_1_SPEED=SPI_SPEED_20MhzMAX;    break;  //1.0 * 10 =55Mhz, but the PIC's limit is 50Mhz
            case 0x0d: SPI_1_SPEED=SPI_SPEED_20MhzMAX;    break;  //1.0 * 10 =60Mhz, but the PIC's limit is 50Mhz
            case 0x0e: SPI_1_SPEED=SPI_SPEED_20MhzMAX;    break;  //1.0 * 10 =70Mhz, but the PIC's limit is 50Mhz
            case 0x0f: SPI_1_SPEED=SPI_SPEED_20MhzMAX;    break;  //1.0 * 10 =80Mhz, but the PIC's limit is 50Mhz
        }
    }
    else
    {
        SPI_1_SPEED=SPI_SPEED_10Mhz;                              //50Mhz - PIC's limit is 50Mhz
    }

    PIC32MX795F512L_SPI_1_INITIAL();                            //Re-initial the SPI with the new speed

    //********** C_SIZE **********
    data_1=microSD_data[6];                                 //CSD Bits 48-55 ver 2 (SDHC)
    c_size=0;
    c_size=c_size+data_1;

    data_1=microSD_data[7];                                 //CSD Bits 56-63 ver 2 (SDHC)
    c_size=(c_size+(data_1<<8));

    data_1=microSD_data[8];                                 //CSD Bits 64-69 ver 2 (SDHC)
    data_1=data_1 & 0x3f;                                   //Delete bit6+bit7
    c_size=(c_size+(data_1<<16))+1;

    /* Final */
    microSD_capacity= c_size * 512;                         //'528,288' = 512*512*2 = 512Kbytes
    microSD_capacity= microSD_capacity * 512;
    microSD_capacity= microSD_capacity * 2;

    microSD_number_of_sectors_on_card=microSD_capacity / 512;

    printf("\rblock_length     = %d",block_length);
    printf("\rmicroSD_capacity = %llu",microSD_capacity);
    printf("\rmicroSD_sectors  = %llu",microSD_number_of_sectors_on_card);
}

