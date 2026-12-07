//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                      microSD DRIVER - FAT32 - FILE ACTION - FILE PROPERTIES                              //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_FILE_PROPERTIES(unsigned char mode,unsigned long index,unsigned char *name);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT16 and FAT32 file action FILE PROPERTIES***  ///////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_FILE_PROPERTIES(unsigned char mode,unsigned long index,unsigned char *name)
{    
    unsigned char file_name[15]="0",data_byte_number,file_found_flag;
    unsigned long file_size;
    unsigned long long file_size_in_disk=0;

    if(microSD_flag==microSD_CARD_READY)
    {
        CPU_standby_LED=0;  CPU_error_LED=0;    CPU_operation_LED=1;

        switch(mode)
        {
            case microSD_MODE_index:    file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_READ_ROOT,index,0); break;  //Read the ROOT of the file we want
            case microSD_MODE_name:     file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_READ_ROOT,0,name);  break;  //Read the ROOT of the file we want
        }

        //////////////////////////////////////////////////////////////
        if(file_found_flag==0)                                                                  //File didn't found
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
            /*THE NAME OF THE FILE*/
            for(data_byte_number=0;data_byte_number<8;data_byte_number++)
            {
                file_name[data_byte_number]=microSD_ROOT_data[data_byte_number];
            }
            file_name[8]='.';
            for(data_byte_number=9;data_byte_number<12;data_byte_number++)
            {
                file_name[data_byte_number]=microSD_ROOT_data[data_byte_number-1];
            }
            printf("\rfile_name = %s",file_name);

            /*THE SIZE OF THE FILE*/
            file_size=microSD_ROOT_data[28];                                                    //LSB
            file_size=(file_size + (microSD_ROOT_data[29]<<8));
            file_size=(file_size + (microSD_ROOT_data[30]<<16));
            file_size=(file_size + (microSD_ROOT_data[31]<<24));                                //MSB
            printf("\rfile_size = %lu bytes",file_size);

            /*THE SIZE OF THE FILE ON DISK*/
            if(file_size!=0)
            {
                file_size_in_disk=microSD_FAT32_CALCULATE_FILE_SIZE(file_size);             //Calculate file size as FAT (in cluster)
            }

            if(microSD_flag==microSD_CARD_NOT_ERROR)
            {
                printf("\rfile_size_in_disk = %llu bytes",file_size_in_disk);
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
    }
}