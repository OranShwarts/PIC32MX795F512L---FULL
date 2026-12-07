//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                microSD DRIVER - FAT32 - INITIAL                                          //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * FAT32:
 * To find all the data we need to find the files on microSD, there are 2 ways:
 * 1) If on the first sector (=0) contain the string "FAT32    " - it's the 'BOOT SECTOR', that contains the data to find the files.
 * 2) If way #1 didn't work, the first sector is the 'MBR' (like FAT16).
 * 3) If way #1 and way #2 didn't work, there is an error, and the microSD is unused.
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_INITIAL_AS_FAT32(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD INITIAL AS FAT32***  //////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_INITIAL_AS_FAT32(void)
{
    unsigned char way_of_init,number_of_partitions=0,data_byte_number,file_system_type[10]="0";
    unsigned int check_bytes;
    unsigned long address;
    
    if(microSD_flag==microSD_CARD_INITIALIZE)
    {
        microSD_flag=microSD_CARD_NOT_ERROR;                            //Reset the flag

        PIC32MX795F512L_TIMER_1_SECONDS(1);
        CPU_standby_LED=0;  CPU_error_LED=0;    CPU_operation_LED=1;
        PIC32MX795F512L_TIMER_1_SECONDS(1);

        microSD_CMD_13_SEND_STATUS();

        if(microSD_flag==microSD_CARD_NOT_ERROR)
        {
            //********//
            // WAY #1 //
            //********//
            
            way_of_init=1;

            /*Reading BOOT sector, address (sector)=0*/
            microSD_CMD_17_READ_BLOCK(0,512);

            /*Check if the last two bytes on BOOT are 0x55 and 0xAA*/
            if(microSD_flag==microSD_CARD_NOT_ERROR && microSD_data[526]==0x55 && microSD_data[527]==0xaa)
            {
                /*Check if the string in 'file system type' is correct*/
                for(data_byte_number=0;data_byte_number<8;data_byte_number++)
                {
                    file_system_type[data_byte_number]=microSD_data[data_byte_number + 98]; //The first byte is offset 98
                }

                data_byte_number=strcmp(file_system_type,"FAT32   ");
                if(data_byte_number==0) //Way #1 is truth
                {
                    /*Save the important data from BOOT sector*/
                    microSD_FAT32_Sectors_per_Cluster              =   (microSD_data[29]);
                    microSD_FAT32_FAT_Region_start                 =   ((microSD_data[31]<<8) + microSD_data[30]);
                    microSD_FAT32_Number_of_FAT_copies             =   microSD_data[32];
                    microSD_FAT32_Sectors_per_FAT                  =   ((microSD_data[55]<<24) + (microSD_data[54]<<16) + (microSD_data[53]<<8) + microSD_data[52]);
                    microSD_FAT32_ROOT_first_cluster               =   ((microSD_data[63]<<24) + (microSD_data[62]<<16) + (microSD_data[61]<<8) + microSD_data[60]);

                    //ALL IN SECTORS:
                    microSD_FAT32_ROOT_and_DATA_Region_start       =   microSD_FAT32_FAT_Region_start + (microSD_FAT32_Number_of_FAT_copies * microSD_FAT32_Sectors_per_FAT);   //ROOT and DATA address

                    //ALL IN SECTORS:
                    microSD_FAT32_FAT_Region_size                  =   microSD_FAT32_Number_of_FAT_copies * microSD_FAT32_Sectors_per_FAT;                                //FAT table size
                    microSD_FAT32_ROOT_and_DATA_Region_size        =   microSD_number_of_sectors_on_card - (microSD_FAT32_FAT_Region_start + microSD_FAT32_FAT_Region_size);    //ROOT and DATA size

                    /*Calculate total capacity on microSD as FAT32*/
                    microSD_capacity=microSD_FAT32_ROOT_and_DATA_Region_size*10;
                    microSD_capacity=microSD_capacity*10;
                    microSD_capacity=microSD_capacity*5;
                    microSD_capacity=microSD_capacity+(microSD_FAT32_ROOT_and_DATA_Region_size*12);
                }
                else //Way #2 is truth?                                                   //There is an error
                {
                    //********//
                    // WAY #2 //
                    //********//

                    way_of_init=2;
                    
                    /*We are at MBR sector*/
                    for(check_bytes=466;check_bytes<515;)//Check bytes: 466(446+16+4),482,498,514
                    {
                        if(microSD_data[check_bytes]==0x0b || microSD_data[check_bytes]==0x0c)
                        {
                            number_of_partitions++;
                        }

                        check_bytes=check_bytes + 16;
                    }

                    if(number_of_partitions==1)//We want that the SD has only one partion!
                    {
                        /*BOOT address = 'number of sectors between the MBR and the first sector of the partition' (4 bytes)*/
                        address=microSD_data[473];                                                      //MSB, byte no.12
                        address=address<<8;     address=address + microSD_data[472];                    //Byte no.11
                        address=address<<8;     address=address + microSD_data[471];                    //Byte no.10
                        address=address<<8;     address=address + microSD_data[470];                    //LSB, byte no.9

                        microSD_CMD_17_READ_BLOCK(address,512); //Read the BOOT sector
            
                        /*Check if the last two bytes on BOOT are 0x55 and 0xAA*/
                        if(microSD_flag==microSD_CARD_NOT_ERROR && microSD_data[526]==0x55 && microSD_data[527]==0xaa)
                        {
                            /*Check if the string in 'file system type' is correct*/
                            for(data_byte_number=0;data_byte_number<8;data_byte_number++)
                            {
                                file_system_type[data_byte_number]=microSD_data[data_byte_number + 98]; //The first byte is offset 98
                            }

                            data_byte_number=strcmp(file_system_type,"FAT32   ");
                            if(data_byte_number==0) //Way #2 is truth
                            {
                                /*Save the important data from BOOT sector*/
                                microSD_FAT32_Sectors_per_Cluster              =   (microSD_data[29]);
                                microSD_FAT32_FAT_Region_start                 =   ((microSD_data[31]<<8) + microSD_data[30])+address;
                                microSD_FAT32_Number_of_FAT_copies             =   microSD_data[32];
                                microSD_FAT32_Sectors_per_FAT                  =   ((microSD_data[55]<<24) + (microSD_data[54]<<16) + (microSD_data[53]<<8) + microSD_data[52]);
                                microSD_FAT32_ROOT_first_cluster                     =   ((microSD_data[63]<<24) + (microSD_data[62]<<16) + (microSD_data[61]<<8) + microSD_data[60]);

                                //ALL IN SECTORS:
                                microSD_FAT32_ROOT_and_DATA_Region_start       =   microSD_FAT32_FAT_Region_start + (microSD_FAT32_Number_of_FAT_copies * microSD_FAT32_Sectors_per_FAT);   //ROOT and DATA address

                                //ALL IN SECTORS:
                                microSD_FAT32_FAT_Region_size                  =   microSD_FAT32_Number_of_FAT_copies * microSD_FAT32_Sectors_per_FAT;                                //FAT table size
                                microSD_FAT32_ROOT_and_DATA_Region_size        =   microSD_number_of_sectors_on_card - (microSD_FAT32_FAT_Region_start + microSD_FAT32_FAT_Region_size);    //ROOT and DATA size
                                /*Calculate total capacity on microSD as FAT32*/
                                microSD_capacity=microSD_FAT32_ROOT_and_DATA_Region_size*10;
                                microSD_capacity=microSD_capacity*10;
                                microSD_capacity=microSD_capacity*5;
                                microSD_capacity=microSD_capacity+(microSD_FAT32_ROOT_and_DATA_Region_size*12);
                            }
                            else    //There is an error
                            {
                                microSD_flag=microSD_CARD_ERROR;
                            }
                        }
                        else    //There is an error
                        {
                            microSD_flag=microSD_CARD_ERROR;
                        }
                    }
                    else    //There is an error
                    {
                        microSD_flag=microSD_CARD_ERROR;
                    }
                }
            }
            else    //There is an error
            {
                microSD_flag=microSD_CARD_ERROR;
            }
        }
        else    //There is an error
        {
            microSD_flag=microSD_CARD_ERROR;
        }
    }

    if(microSD_flag==microSD_CARD_NOT_ERROR)                                            //No error
    {
        microSD_flag=microSD_CARD_READY;

        switch(way_of_init)
        {
            case 1: printf("\rmicroSD initial by WAY #1"); break;
            case 2: printf("\rmicroSD initial by WAY #2"); break;
        }
    }

    microSD_STATUS_FLAG();
}
