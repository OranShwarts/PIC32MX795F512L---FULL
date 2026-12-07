//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                   VS1003B DRIVER - RECORDING                                             //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_RECORDING(unsigned char recording_source,unsigned char echo);
unsigned long microSD_FAT32_file_action_WRITE_TO_FILE_FROM_VS1003B(unsigned char *name,unsigned char recording_source);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B RECORDING***  /////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_RECORDING(unsigned char recording_source,unsigned char echo)
{
    unsigned char file_flag;
    unsigned long vs1003b_recording_wav_header_cluster;

    if(VS1003B_flag==VS1003B_READY)
    {
        printf("\rINITIAL VS1003B: RECORD MODE");
        CPU_operation_LED=1;PIC32MX795F512L_TIMER_1_SECONDS(2);CPU_operation_LED=0; //2 seconds

        file_flag=microSD_FAT32_file_action_CREATE_NEW_FILE();  //Create an empty new file

        if(file_flag==1)    //There is at least one empty space for a new file
        {
            /*Initial VS1003B for RECORDING*/
            VS1003B_MUTE_BASS();            //Disable bass

            switch(echo)
            {
                case VS1003B_RECORDING_ECHO:    VS1003B_SET_VOLUME(0x1414); break;
                case VS1003B_RECORDING_NO_ECHO: VS1003B_MUTE_VOLUME();      break;
            }

            VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL0_address,24);  //49,152,000/(256*24)=8Khz -> 8,000*4=32Kbps
            PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_100,1);

            switch(recording_source)
            {
                case VS1003B_RECORDING_SOURCE_MIC:      VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL1_address,512); break;//Gain=0.5
                case VS1003B_RECORDING_SOURCE_LINE_IN:  VS1003B_WRITE_COMMAND(VS1003B_reg_AICTRL1_address,0);   break;//Auto gain
            }
            
            PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_100,1);

            vs1003b_recording_wav_block_counts=0;   //Reset counter

            /*RECORDING*/
            vs1003b_recording_wav_header_cluster=microSD_FAT32_file_action_WRITE_TO_FILE_FROM_VS1003B(new_file_name,recording_source);  //Write in the file (by name) we created

            /*AFTER RECORDING*/
            VS1003B_UPDATE_WAVE_HEADER_AFTER_RECORDING(vs1003b_recording_wav_header_cluster);

            //////////////////////////////////////////////
            if(microSD_flag==microSD_CARD_NOT_ERROR)    //
            {                                           //
                microSD_flag=microSD_CARD_READY;        //
            }                                           //
                                                        //
            microSD_STATUS_FLAG();                      //
            //////////////////////////////////////////////

            while(VS1003B_DREQ==0);                                     //Wait until DREQ is high
            PIC32MX795F512L_TIMER_1_SECONDS(3);
            
            /*RESET VS1003B and return to PLAY mode*/
            VS1003B_SOFTEARE_RESET();

            VS1003B_SET_VOLUME(VS1003B_VOL_70);   //Set the volume

            printf("\rINITIAL VS1003B: MUSIC MODE");
        }        
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 action with data WRITE FROM VS1003B***  /////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned long microSD_FAT32_file_action_WRITE_TO_FILE_FROM_VS1003B(unsigned char *name,unsigned char recording_source)
{
    unsigned char file_found_flag,stop_flag=0,seconds,minutes;
    unsigned int data_byte_number,vs1003b_data,hours;
    unsigned long vs1003b_recording_wav_header_cluster,bytes_counter=0,sector_number,temp_cap,cluster_to_read,timer=0,back_cluster=0x0fffffff,check_size;

    if(microSD_flag==microSD_CARD_READY)
    {
        CPU_standby_LED=0;  CPU_error_LED=0;    CPU_operation_LED=1;

        file_found_flag=microSD_FAT32_ROOT_ACTIONS(microSD_MODE_name,microSD_READ_ROOT,0,name);  //Read the ROOT of the file we want

        if(file_found_flag==0)                                                                      //File didn't found
        {
            printf("\r\rERROR! THE FILE FOR NAME '%s' ISN'T FOUND!",name);
        }

        if(microSD_flag==microSD_CARD_NOT_ERROR && file_found_flag==1)                              //If file found
        {
            /*FIND A NEW FIRST CLUSTER*/
            cluster_to_read=microSD_FAT32_FIND_EMPTY_CLUSTER_ON_FAT_TABLE(0);

            temp_cap=cluster_to_read;
            vs1003b_recording_wav_header_cluster=temp_cap;                                  //Save the WAV HEADER cluster, to update after finish recirding
            microSD_ROOT_data[26]=temp_cap;                                                 //LSB
            temp_cap=(temp_cap>>8);   microSD_ROOT_data[27]=temp_cap;
            temp_cap=(temp_cap>>8);   microSD_ROOT_data[20]=temp_cap;
            temp_cap=(temp_cap>>8);   microSD_ROOT_data[21]=temp_cap;                       //MSB

            /*WRITE TO THE FILE ON microSD THE WAV HEADER*/
            for(data_byte_number=16;data_byte_number<76;data_byte_number++)
            {
                microSD_data[data_byte_number]=vs1003b_wav_header[data_byte_number-16]; //Write the WAVE HEADER (60 bytes)
            }
      
            /*COMPARE WITCH ONE IS SMALLER - MAX FILE SIZE=4GB (2^32)*/
            if(microSD_capacity_free<0xffffffff)    //'0xffffffff' is the limit of 'bytes_counter' (unsigned long)
            {
                check_size=microSD_capacity_free;
            }
            else
            {
                check_size=0xffffffff;
            }
               
            /*START RECORDING*/
            printf("\rRECORD MODE: START RECORDING... (PUSH RA5 TO STOP)");
            switch(recording_source)
            {
                case VS1003B_RECORDING_SOURCE_MIC:
                    VS1003B_WRITE_COMMAND(0x00,0x1804);
                    break;
                case VS1003B_RECORDING_SOURCE_LINE_IN:
                    VS1003B_WRITE_COMMAND(0x00,0x5804);
                    break;
            }

            PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_1,1); //???

            /*READ FROM VS1003B AND WRITE TO THE FILE, UNTILL microSD CAPACITY IS FULL, OR UNTILL THE KEY PRESSED*/
            while(bytes_counter<check_size && stop_flag==0)
            {
                /*TIMER AND SIZE*/
                timer++;
                hours=timer / 3600;
                timer=timer-(hours * 3600);   //Decreament the hours from the count
                minutes=timer / 60;
                seconds=timer-(minutes * 60);//Decreament the minutes from the count
                printf("\rTIME (H.M.S): %d %d %d",hours,minutes,seconds);
                printf("\rSIZE OF FILE: %lu/%lu",bytes_counter,check_size);

                /*WRITE THE FILE*/
                microSD_temp_address_in_SECTORS=(((cluster_to_read - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)

                for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster;sector_number++)     //Write all sectors in current cluster
                {
                    if(bytes_counter!=0)
                    {
                        data_byte_number=16;
                    }

                    do
                    {
                        vs1003b_data=VS1003B_READ_COMMAND(VS1003B_reg_HDAT1_address);
                    }
                    while (vs1003b_data < 256 || vs1003b_data >= 896); /* wait until 512 bytes available */

                    vs1003b_recording_wav_block_counts=vs1003b_recording_wav_block_counts+2;

                    for(;data_byte_number<528;)
                    {
                        vs1003b_data=VS1003B_READ_COMMAND(VS1003B_reg_HDAT0_address);
                        microSD_data[data_byte_number]=(vs1003b_data>>8);   //High byte
                        data_byte_number++;
                        microSD_data[data_byte_number]=(vs1003b_data);      //Low byte
                        data_byte_number++;
                    }
                    
                    microSD_CMD_24_WRITE_BLOCK(microSD_temp_address_in_SECTORS,512);            //Write current sector to microSD
                    microSD_temp_address_in_SECTORS++;
                    bytes_counter=bytes_counter+512;
                }

                if(VS1003B_STOP_RECORDING==1)
                {
                    printf("\rRECORD MODE: STOPPED...");
                    stop_flag=1;   //STOP RECORDING...
                    microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(cluster_to_read,0x0fffffff);    //Mark the last cluster on FAT table with '0fffffffh'
                }
                else
                {
                    back_cluster=cluster_to_read;
                    cluster_to_read=microSD_FAT32_FIND_EMPTY_CLUSTER_ON_FAT_TABLE(back_cluster);
                    microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(back_cluster,cluster_to_read);  //Write the cluster on FAT table with cluster number
                }
            };

            /*UPDATE THE FILE'S ROOT AND TOTAL CAPACITY ON microSD*/
            if(microSD_flag==microSD_CARD_NOT_ERROR)
            {
                microSD_ROOT_data[28]=bytes_counter;                             //LSB
                microSD_ROOT_data[29]=(bytes_counter>>8);
                microSD_ROOT_data[30]=(bytes_counter>>16);
                microSD_ROOT_data[31]=(bytes_counter>>24);                       //MSB

                bytes_counter=microSD_FAT32_CALCULATE_FILE_SIZE(bytes_counter);   //Calculate the file's size on disk after write
                microSD_capacity_used=microSD_capacity_used + bytes_counter;      //Updating the total microSD capacity

                /*CALCULATE FREE CAPACITY ON microSD*/
                microSD_capacity_free=microSD_capacity-microSD_capacity_used;

                file_found_flag=microSD_FAT32_ROOT_ACTIONS(microSD_MODE_name,microSD_WRITE_ROOT,0,name); //Write the 'SD_ROOT_data[]' to the microSD

                if(file_found_flag==0)                                                                  //File didn't found
                {
                    printf("\r\rCOULDN'T WRITE TO FILE!");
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

        return vs1003b_recording_wav_header_cluster;
    }
}





