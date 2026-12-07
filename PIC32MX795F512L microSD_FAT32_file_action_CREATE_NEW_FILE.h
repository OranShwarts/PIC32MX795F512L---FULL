//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                      microSD DRIVER - FAT32 - FILE ACTION - CREATE NEW FILE                              //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_file_action_CREATE_NEW_FILE(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT16 and FAT32 file action CREATE NEW FILE***  ///////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_file_action_CREATE_NEW_FILE(void)
{
    unsigned int data_byte_number;
    unsigned char check_ans=0,file_flag;

    if(microSD_flag==microSD_CARD_READY)
    {
        CPU_standby_LED=0;  CPU_error_LED=0;    CPU_operation_LED=1;
        
        file_flag=microSD_FAT32_ROOT_ACTIONS(microSD_MODE_empty_ROOT,0,0,0);

        if(microSD_flag==microSD_CARD_NOT_ERROR)
        {
            if(file_flag==0)
            {
                printf("\rSD is full");
            }
            else
            {
                ///////////////////////////////////////////////SETTING THE DATA - and after that writing to microSD
                /*FILE'S NAME*/
                printf("\rPLEASE ENTER NAME FOR NEW FILE:\r");
                do
                {
                    for(data_byte_number=0;data_byte_number<11;data_byte_number++)
                    {
                        do
                        {
                            new_file_name[data_byte_number]=PIC32MX795F512L_UART_2_READ_BYTE();
                        }
                        while(new_file_name[data_byte_number]=='\0');

                        if(data_byte_number==7)
                        {
                            printf(".");
                        }
                    }
        
                    check_ans=microSD_FAT32_ROOT_ACTIONS(microSD_MODE_check_NEW_name,0,0,new_file_name);    //Checking the name we entered

                    if(check_ans==1)
                    {
                        printf("\rERROR! YOUR FILE'S NAME IS ALREADY EXIST!");
                        printf("\rPLEASE ENTER NAME FOR NEW FILE:\r");
                    }
                }
                while(check_ans==1);


                //Continue to here ONLY if the file name is good!
                for(data_byte_number=0;data_byte_number<11;data_byte_number++)
                {
                    microSD_ROOT_data[data_byte_number]=new_file_name[data_byte_number];
                }

                /*FILE'S ATTRIBUTES*/
                microSD_ROOT_data[11]=0x20;  //Archive

                /*RESERVED*/
                microSD_ROOT_data[12]=0;

                /*FILE'S TIMES*/
                microSD_ROOT_data[13]=0;                                                //File Creation Time (ms portion)
                microSD_ROOT_data[15]=0x00;      microSD_ROOT_data[14]=0x00;            //File Creation Time (hours, minutes and seconds)
                microSD_ROOT_data[17]=0x00;      microSD_ROOT_data[16]=0x21;            //File Creation Date
                microSD_ROOT_data[19]=0x00;      microSD_ROOT_data[18]=0x21;            //Last Access Date

                /*UNUSED*/
                microSD_ROOT_data[21]=0;         microSD_ROOT_data[20]=0;

                /*FILE'S TIMES*/
                microSD_ROOT_data[23]=0x00;      microSD_ROOT_data[22]=0x00;            //Last Update Time (hours, minutes and seconds)
                microSD_ROOT_data[25]=0x00;      microSD_ROOT_data[24]=0x21;            //Last Update Date

                /*FILE'S FIRST CLUSTER & SIZE*/
                for(data_byte_number=26;data_byte_number<32;data_byte_number++)
                {
                    microSD_ROOT_data[data_byte_number]=0;
                }

                /*The cluster with empty ROOT*/
                microSD_temp_address_in_SECTORS=microSD_FAT32_new_FILE_cluster - 2;                             //First cluster is '2' ('0' and '1' doesn't exist!)
                microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS * microSD_FAT32_Sectors_per_Cluster;
                microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS + microSD_FAT32_ROOT_and_DATA_Region_start;

                /*The sector on this cluster*/
                microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS + microSD_FAT32_new_FILE_address_sector;
                            
                /*Now read this sector*/
                microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);

                if(microSD_flag==microSD_CARD_NOT_ERROR)
                {
                    microSD_FAT32_new_FILE_place=16 + (32 * microSD_FAT32_new_FILE_place);          //Calculate the place in sector

                    for(data_byte_number=0;data_byte_number<32;data_byte_number++)
                    {
                        microSD_data[microSD_FAT32_new_FILE_place]=microSD_ROOT_data[data_byte_number];
                        microSD_FAT32_new_FILE_place++;
                    }
                    
                    microSD_CMD_24_WRITE_BLOCK(microSD_temp_address_in_SECTORS,512);

                    /*SAVE THE CHANGES ON THE GLOBAL VARIABLE*/
                    microSD_FAT32_number_of_FILES++;
                }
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

        return file_flag;   //'0'-microSD is full, '1'-there is at least one empty space for a new file
    }
}
