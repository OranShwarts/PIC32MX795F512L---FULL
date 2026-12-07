//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                     microSD DRIVER - FAT32 - FILE ACTION - WRITE TO FILE                                 //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_WRITE_TO_FILE(unsigned char mode,unsigned long index,unsigned char *name);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT16 file action WRITE TO FILE***  ///////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_WRITE_TO_FILE(unsigned char mode,unsigned long index,unsigned char *name)
{
    unsigned long file_size_master,start_write_address_sector,start_write_address_place,bytes_counter,sector_number,bytes_per_cluster,temp_cap,cluster_to_read,last_cluster_master,back_cluster;
    unsigned int data_byte_number;
    unsigned char stop_flag,file_found_flag;
    signed long file_size,temp;
    unsigned long long keep_capacity=0;

    /////////////////////////////////////////////Read the whole file to find the last byte (character)
    if(microSD_flag==microSD_CARD_READY)
    {
        CPU_standby_LED=0;  CPU_error_LED=0;    CPU_operation_LED=1;

        //////////////////////////////////////////////////////////////
        switch(mode)
        {
            case microSD_MODE_index:    file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_READ_ROOT,index,0); break;  //Read the ROOT of the file we want
            case microSD_MODE_name:     file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_READ_ROOT,0,name);  break;  //Read the ROOT of the file we want
        }
        //////////////////////////////////////////////////////////////
        if(file_found_flag==0)                                                                      //File didn't found
        {
            switch(mode)
            {
                case microSD_MODE_index:    printf("\r\rERROR! THE FILE FOR INDEX %lu ISN'T FOUND!",index); break;
                case microSD_MODE_name:     printf("\r\rERROR! THE FILE FOR NAME '%s' ISN'T FOUND!",name);  break;
            }
        }

        //////////////////////////////////////////////////////////////
        if(microSD_flag==microSD_CARD_NOT_ERROR && file_found_flag==1)                              //If file found
        {
            /*FIND THE SIZE TO READ ALL THE BYTES OF THE FILE*/
            file_size=microSD_ROOT_data[28];                                                        //LSB
            file_size=(file_size + (microSD_ROOT_data[29]<<8));
            file_size=(file_size + (microSD_ROOT_data[30]<<16));
            file_size=(file_size + (microSD_ROOT_data[31]<<24));                                    //MSB
            file_size_master=file_size;

            /*FIND CURRENT CLUSTER NUMBER*/
            cluster_to_read=((microSD_ROOT_data[21]<<24) + (microSD_ROOT_data[20]<<16) + (microSD_ROOT_data[27]<<8) + microSD_ROOT_data[26]);

            bytes_per_cluster=microSD_FAT32_Sectors_per_Cluster * 512;

            /*RESET VARIABLES*/
            last_cluster_master         =0;                                                         //Reset
            start_write_address_sector  =0;                                                         //Reset
            start_write_address_place   =16;                                                        //Reset

            /*FIND WHERE THE FILE ENDS*/
            while(file_size>0)
            {
                temp=file_size - bytes_per_cluster;
                if(temp<=0)                                                                         //Check if we came to last cluster
                {
                    last_cluster_master=cluster_to_read;                                            //Last cluster
                }

                microSD_temp_address_in_SECTORS=cluster_to_read - 2;                                //First cluster is '2' ('0' and '1' doesn't exist!)
                microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS * microSD_FAT32_Sectors_per_Cluster;
                microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS + microSD_FAT32_ROOT_and_DATA_Region_start;

                for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster && file_size>0;sector_number++)
                {
                    microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);

                    microSD_temp_address_in_SECTORS++;

                    if(microSD_flag==microSD_CARD_NOT_ERROR)
                    {
                        for(data_byte_number=16;data_byte_number<528 && file_size>0;data_byte_number++)
                        {
                            //printf("%c",microSD_data[data_byte_number]);

                            file_size--;
                        }
                    }
                    else
                    {
                        file_size=0;                                                                    //Stop because error
                        microSD_flag==microSD_CARD_ERROR;
                    }
                }

                cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_to_read);
                if(microSD_flag==microSD_CARD_ERROR && cluster_to_read==0x00000000 && cluster_to_read==0x00000001 && (cluster_to_read>=0x0ffffff0 || cluster_to_read<=0x0ffffff7))
                {
                    file_size=0;                                                                        //Stop because error
                    microSD_flag==microSD_CARD_ERROR;
                }
            }

            if(microSD_flag==microSD_CARD_NOT_ERROR)
            {
                if(file_size_master>0)
                {
                    start_write_address_sector=sector_number - 1;                                       //Last sector
                    start_write_address_place=data_byte_number;                                         //Place on last sector
                }

                /////////////////////////////////////////////Write from the last byte
                bytes_counter=0;                                                                        //Reset
                stop_flag=0;
                cluster_to_read=last_cluster_master;
                back_cluster=0x0fffffff;

                while(microSD_flag==microSD_CARD_NOT_ERROR && microSD_capacity_used<microSD_capacity && stop_flag==0)
                {
                    if(microSD_flag==microSD_CARD_NOT_ERROR && cluster_to_read==0)                      //If there isn't any cluster belong to this file
                    {
                        cluster_to_read=microSD_FAT32_FIND_EMPTY_CLUSTER_ON_FAT_TABLE(0);

                        temp_cap=cluster_to_read;
                        microSD_ROOT_data[26]=temp_cap;                                                 //LSB
                        temp_cap=(temp_cap>>8);   microSD_ROOT_data[27]=temp_cap;
                        temp_cap=(temp_cap>>8);   microSD_ROOT_data[20]=temp_cap;
                        temp_cap=(temp_cap>>8);   microSD_ROOT_data[21]=temp_cap;                       //MSB
                    }

                    microSD_temp_address_in_SECTORS=cluster_to_read - 2;                                //First cluster is '2' ('0' and '1' doesn't exist!)
                    microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS * microSD_FAT32_Sectors_per_Cluster;
                    microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS + microSD_FAT32_ROOT_and_DATA_Region_start;

                    if(bytes_counter==0)                                                                //Only for the first cluster (to continue the cluster)
                    {
                        microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS + start_write_address_sector;   //Get to the last sector with data
                        microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);                 //Read the last sector to upload 'SD_arr[]'
                        sector_number=start_write_address_sector;
                    }
                    else                                                                                //For the other clusters
                    {
                        sector_number=0;                                                                //From the 1th sector
                    }

                    if(microSD_flag==microSD_CARD_NOT_ERROR)
                    {
                        for(;sector_number<microSD_FAT32_Sectors_per_Cluster;sector_number++)     //Write all sectors in current cluster
                        {
                            if(sector_number==start_write_address_sector && bytes_counter==0)           //Only for the first cluster AND first sector
                            {
                                data_byte_number=start_write_address_place;
                            }
                            else
                            {
                                data_byte_number=16;
                            }

                            for(;data_byte_number<528;data_byte_number++)
                            {
                                //microSD_data[data_byte_number]=microSD_test[bytes_counter];             //CHANGE THE STRING HERE!!! ('microSD_test[]')
                                printf("%c",microSD_data[data_byte_number]);
                                bytes_counter++;

                                if(microSD_data[data_byte_number]=='\0')                                //NULL ascii
                                {
                                    bytes_counter--;
                                    microSD_data[data_byte_number]=0;
                                    data_byte_number=528;                                               //Stop loop
                                    sector_number=microSD_FAT32_Sectors_per_Cluster;              //Stop loop
                                    stop_flag=1;                                                        //Stop loop
                                }
                            }

                            microSD_CMD_24_WRITE_BLOCK(microSD_temp_address_in_SECTORS,512);            //Write current sector to microSD

                            microSD_temp_address_in_SECTORS++;
                        }

                        if(microSD_flag==microSD_CARD_NOT_ERROR)
                        {
                            if(stop_flag==1)
                            {
                                microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(cluster_to_read,0x0fffffff);    //Mark the last cluster on FAT table with '0fffffffh'
                            }
                            else
                            {
                                back_cluster=cluster_to_read;
                                cluster_to_read=microSD_FAT32_FIND_EMPTY_CLUSTER_ON_FAT_TABLE(back_cluster);
                                microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(back_cluster,cluster_to_read);  //Write the cluster on FAT table with cluster number
                            }
                        }
                    }
                };

                /////////////////////////////////////////////Update the file's ROOT and total microSD capacity
                if(microSD_flag==microSD_CARD_NOT_ERROR)
                {
                    if(file_size_master!=0)
                    {
                        temp_cap=microSD_FAT32_CALCULATE_FILE_SIZE(file_size_master);   //Calculate the file's size on disk BEFOR write
                        keep_capacity=microSD_capacity_used - temp_cap;                 //Decrease the file's size from total capacity
                    }
                    else
                    {
                        keep_capacity=microSD_capacity_used;                            //If the file's size=0
                    }

                    file_size_master=file_size_master+bytes_counter;                    //Updating the file's size and save to the file's ROOT

                    microSD_ROOT_data[28]=file_size_master;                             //LSB
                    microSD_ROOT_data[29]=(file_size_master>>8);
                    microSD_ROOT_data[30]=(file_size_master>>16);
                    microSD_ROOT_data[31]=(file_size_master>>24);                       //MSB

                    file_size_master=microSD_FAT32_CALCULATE_FILE_SIZE(file_size_master);   //Calculate the file's size on disk AFTER write
                    microSD_capacity_used=keep_capacity + file_size_master;                 //Updating the total microSD capacity

                    /*CALCULATE FREE CAPACITY ON microSD*/
                    microSD_capacity_free=microSD_capacity-microSD_capacity_used;

                    switch(mode)
                    {
                        case microSD_MODE_index:    file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_WRITE_ROOT,index,0); break;  //Write the 'SD_ROOT_data[]' to the microSD
                        case microSD_MODE_name:     file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_WRITE_ROOT,0,name);  break;  //Write the 'SD_ROOT_data[]' to the microSD
                    }

                    //////////////////////////////////////////////////////////////
                    if(file_found_flag==0)                                                                  //File didn't found
                    {
                        printf("\r\rCOULDN'T WRITE TO FILE!");
                    }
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
    }
}
