//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                         microSD DRIVER - FAT32 - FILE ACTION - READ FILE                                 //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_file_action_READ_FILE(unsigned char mode,unsigned long index,unsigned char *name,unsigned char action_with_data,unsigned char vs1003b_show_info);
void microSD_FAT32_action_with_data_PRINT_ON_PC(signed long long file_size,unsigned long cluster_to_read);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT16 and FAT32 file action READ FILE***  /////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_file_action_READ_FILE(unsigned char mode,unsigned long index,unsigned char *name,unsigned char action_with_data,unsigned char vs1003b_show_info)
{
    unsigned char file_found_flag;
    unsigned long cluster_to_read_fat32;
    signed long long file_size_fat32=0;

    if(microSD_flag==microSD_CARD_READY)
    {
        CPU_standby_LED=0;  CPU_error_LED=0;    CPU_operation_LED=1;

        switch(mode)
        {
            case microSD_MODE_index:    file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_READ_ROOT,index,0); break;  //Read the ROOT of the file we want
            case microSD_MODE_name:     file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_READ_ROOT,0,name);  break;  //Read the ROOT of the file we want
        }

        //////////////////////////////////////////////////////////////
        if(file_found_flag==0)                                                                 //File didn't found
        {
            switch(mode)
            {
                case microSD_MODE_index:    printf("\r\rERROR! THE FILE FOR INDEX %lu ISN'T FOUND!",index); break;
                case microSD_MODE_name:     printf("\r\rERROR! THE FILE FOR NAME '%s' ISN'T FOUND!",name);  break;
            }
        }

        //////////////////////////////////////////////////////////////
        if(microSD_flag==microSD_CARD_NOT_ERROR && file_found_flag==1)                          //If file found
        {
            /*FIND THE SIZE TO READ ALL THE BYTES OF THE FILE*/
            file_size_fat32=microSD_ROOT_data[28];                                          //LSB
            file_size_fat32=(file_size_fat32 + (microSD_ROOT_data[29]<<8));
            file_size_fat32=(file_size_fat32 + (microSD_ROOT_data[30]<<16));
            file_size_fat32=(file_size_fat32 + (microSD_ROOT_data[31]<<24));                //MSB
                
            /*FIND CURRENT CLUSTER NUMBER*/
            cluster_to_read_fat32=((microSD_ROOT_data[21]<<24) + (microSD_ROOT_data[20]<<16) + (microSD_ROOT_data[27]<<8) + microSD_ROOT_data[26]);

            /*READ THE FILE AND DO SOMETHING WITH IT BY THE ACTION*/
            switch(action_with_data)
            {
                case microSD_with_PC:
                    microSD_FAT32_action_with_data_PRINT_ON_PC(file_size_fat32,cluster_to_read_fat32);
                    break;
                case microSD_with_VS1003B:
                    microSD_FAT32_action_with_data_PLAY_MUSIC_WITH_VS1003B(file_size_fat32,cluster_to_read_fat32,vs1003b_show_info);
                    break;
                case microSD_with_ILI9341:
                    microSD_FAT32_action_with_data_SHOW_ON_TFT(file_size_fat32,cluster_to_read_fat32);
                    break;
            }
        }

        //////////////////////////////////////////////
        if(microSD_flag==microSD_CARD_NOT_ERROR)    //
        {                                           //
            microSD_flag=microSD_CARD_READY;        //
        }                                           //
                                                    //
        microSD_STATUS_FLAG();                      //
        //////////////////////////////////////////////

        return file_found_flag; //'0'-didn't found the file, '1'-file found
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 action with data PRINT ON PC***  ////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_action_with_data_PRINT_ON_PC(signed long long file_size,unsigned long cluster_to_read)
{
    unsigned int data_byte_number;
    unsigned long sector_number;

    while(file_size>0)                                                                                              //Read the file
    {
        microSD_temp_address_in_SECTORS=cluster_to_read - 2;                                                        //First cluster is '2' ('0' and '1' doesn't exist!)
        microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS * microSD_FAT32_Sectors_per_Cluster;
        microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS + microSD_FAT32_ROOT_and_DATA_Region_start;

        for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster && file_size>0;sector_number++)   //Read the cluster
        {
            microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);
            microSD_temp_address_in_SECTORS++;

            if(microSD_flag==microSD_CARD_NOT_ERROR)
            {
                for(data_byte_number=16;data_byte_number<528 && file_size>0;data_byte_number++)
                {
                    printf("%c",microSD_data[data_byte_number]);

                    file_size--;
                }
            }
            else
            {
                file_size=0;                                                                                        //Stop because error
                microSD_flag==microSD_CARD_ERROR;
            }
        }

        cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_to_read);
        if(microSD_flag==microSD_CARD_ERROR && cluster_to_read==0x00000000 && cluster_to_read==0x00000001 && (cluster_to_read>=0x0ffffff0 || cluster_to_read<=0x0ffffff7))
        {
            file_size=0;                                                                                            //Stop because error
            microSD_flag==microSD_CARD_ERROR;
        }
    }
}