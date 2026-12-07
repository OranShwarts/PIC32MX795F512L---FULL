//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                microSD DRIVER - FAT32 FUNCTIONS                                          //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned long long microSD_FAT32_CALCULATE_FILE_SIZE(unsigned long size);    //In bytes only!
unsigned long microSD_FAT32_FIND_NEXT_CLUSTER(unsigned long current_cluster);   //For ROOT and DATA clusters
unsigned char microSD_FAT32_ROOT_ACTIONS(unsigned char mode,unsigned char action,unsigned long index,unsigned char *name);
unsigned long microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(unsigned long current_cluster,unsigned long data);
unsigned long microSD_FAT32_FIND_EMPTY_CLUSTER_ON_FAT_TABLE(unsigned long except_cluster);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 CALCULATE FILE SIZE***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned long long microSD_FAT32_CALCULATE_FILE_SIZE(unsigned long size)
{
    unsigned int bytes_per_cluster;
    unsigned long total=0,number_of_clusters;

    bytes_per_cluster=microSD_FAT32_Sectors_per_Cluster * 512;

    number_of_clusters=(size / bytes_per_cluster) + 1;  //Divide the size of the file to clusters

    while(number_of_clusters>0)
    {
        total=total + bytes_per_cluster;

        number_of_clusters--;
    }

    return total;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 FIND NEXT CLUSTER***  ///////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned long microSD_FAT32_FIND_NEXT_CLUSTER(unsigned long current_cluster)
{
    unsigned long next_cluster='\0',fat_sector;

    fat_sector=current_cluster / 128;                                                   //Every cluster is 4 bytes on FAT table so: 512 bytes/4=128

    microSD_temp_address_in_SECTORS=microSD_FAT32_FAT_Region_start + fat_sector;  //Adrress of the 4 bytes of current cluster

    microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);

    if(microSD_flag==microSD_CARD_NOT_ERROR)
    {
        for(;fat_sector>0;fat_sector--)
        {
            current_cluster=current_cluster - 128;                                      //Every sector has 128 'clusters'
        }

        current_cluster=current_cluster * 4;                                            //Every cluster is 4 bytes on FAT table
        
        next_cluster=((microSD_data[current_cluster+19]<<24) + (microSD_data[current_cluster+18]<<16) + (microSD_data[current_cluster+17]<<8) + microSD_data[current_cluster+16]);    //'next_cluster' can be between 0x0002 to 0xffef
    }

    return next_cluster;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 ROOT ACTIONS***  ////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_FAT32_ROOT_ACTIONS(unsigned char mode,unsigned char action,unsigned long index,unsigned char *name)
{
    unsigned int sector_number,first_char,place,mach_ans=1;
    unsigned char check_first_character,file_flag=0,byte_number,root_arr[13]="0";
    unsigned long file_counter=0,cluster_number;
    unsigned long long root_capacity;
    
    if(mode==microSD_MODE_check_NEW_name)
    {
        check_first_character=microSD_CHECK_FIRST_CHARACTER_NAME(name[0]);
        if(check_first_character==0)
        {
            file_flag=1;                                                //Error
        }
    }

    if(mode==microSD_MODE_empty_ROOT)
    {
        microSD_FAT32_new_FILE_cluster=0;                               //Reset
        microSD_FAT32_new_FILE_address_sector=0;                        //Reset
        microSD_FAT32_new_FILE_place=0;                           //Reset
    }

    cluster_number=microSD_FAT32_ROOT_first_cluster;

    if(file_flag==0)                                                    //When mode='microSD_MODE_check_NEW_name', don't do this loop if the first character is wrong (upstairs)
    {
        while(cluster_number!=0x0fffffff)                               //Read all ROOT's clusters untill the last (0x0fffffff sign)
        {
            microSD_temp_address_in_SECTORS=cluster_number - 2;         //First cluster is '2' ('0' and '1' doesn't exist!)
            microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS * microSD_FAT32_Sectors_per_Cluster;
            microSD_temp_address_in_SECTORS=microSD_temp_address_in_SECTORS + microSD_FAT32_ROOT_and_DATA_Region_start;

            for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster;sector_number++)    //Read the cluster
            {
                microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);
                microSD_temp_address_in_SECTORS++;

                if(microSD_flag==microSD_CARD_ERROR)
                {
                    sector_number=microSD_FAT32_Sectors_per_Cluster;                              //Error, so stop to search
                    cluster_number=0x0fffffff;                                                          //Error, so stop to search
                }
                else
                {
                    if(mode==microSD_MODE_empty_ROOT && cluster_number==microSD_FAT32_ROOT_first_cluster && sector_number==0)    //Don't check ROOT no.0 ,ROOT no.1 and ROOT no.2
                    {
                        first_char=16 + 32 + 32 + 32;
                    }
                    else
                    {
                        first_char=16;
                    }
                
                    for(;first_char<528;)                                                               //Read the sector
                    {
                        ///////////////////////////////////////////////For search for ROOT (read) and write to ROOT, by index or by name and for creating a new file
                        if(mode==microSD_MODE_index || mode==microSD_MODE_name || mode==microSD_MODE_check_NEW_name)
                        {
                            check_first_character=microSD_CHECK_FIRST_CHARACTER_NAME(microSD_data[first_char]);
                            if(check_first_character==1)
                            {
                                if(mode==microSD_MODE_index)
                                {
                                    file_counter++;                                                     //Count the files
                                }
                                if(mode==microSD_MODE_name || mode==microSD_MODE_check_NEW_name)
                                {
                                    for(byte_number=0;byte_number<11;byte_number++)                     //Copy the 11 characters of the 'name' from the ROOT
                                    {
                                        root_arr[byte_number]=microSD_data[first_char+byte_number];
                                    }

                                    mach_ans=strcmp(name,root_arr);                                     //Compare the strings to find a mach
                                }

                                if((mode==microSD_MODE_index && file_counter==index) || (mode==microSD_MODE_name && mach_ans==0) || (mode==microSD_MODE_check_NEW_name && mach_ans==0))                                                     //Check if we found the file we want (by index)
                                {
                                    switch(action)
                                    {
                                        case microSD_READ_ROOT:
                                            for(place=0;place<32;place++)
                                            {
                                                microSD_ROOT_data[place]=microSD_data[first_char];                  //Save only the ROOT we want to arr (32 bytes)
                                                first_char++;                                                       //Increment to the next byte in ROOT
                                            }
                                            break;
                                        case microSD_WRITE_ROOT:
                                            for(place=0;place<32;place++)
                                            {
                                                microSD_data[first_char]=microSD_ROOT_data[place];                  //Save only the ROOT we want to arr (32 bytes)
                                                first_char++;                                                       //Increment to the next byte in ROOT
                                            }

                                            /*WRITE THE ROOT TO THE microSD*/
                                            microSD_temp_address_in_SECTORS--;
                                            microSD_CMD_24_WRITE_BLOCK(microSD_temp_address_in_SECTORS,512);
                                            break;
                                    }

                                    first_char=528;                                                                 //To stop loop
                                    sector_number=microSD_FAT32_Sectors_per_Cluster;                          //To stop loop
                                    cluster_number=0x0fffffff;                                                      //To stop loop

                                    file_flag=1;                                                                    //To indicates that we found the file
                                }
                            }

                            if(microSD_data[first_char]==0x00 && (file_counter!=index || mach_ans!=0))              //The ROOT's end, and didn't found the file
                            {
                                first_char=528;                                                                     //To stop loop
                                sector_number=microSD_FAT32_Sectors_per_Cluster;                              //To stop loop
                            }
                        }

                        ///////////////////////////////////////////////For search for empty ROOT
                        if(mode==microSD_MODE_empty_ROOT)
                        {
                            microSD_FAT32_new_FILE_cluster=cluster_number;                                          //Point to the current cluster

                            if( microSD_data[first_char]==0xe5 || microSD_data[first_char]==0x00)                   //Ascii of 'E5' (file deleted - available) or '00' (available)
                            {
                                microSD_FAT32_new_FILE_address_sector=sector_number;                                //Point to the sector we found available ROOT
                                microSD_FAT32_new_FILE_place=(first_char-16) / 32;                            //Point to the place on current sector (every sector has 16 ROOTs)

                                first_char=528;                                                                     //To stop loop
                                sector_number=microSD_FAT32_Sectors_per_Cluster;                              //To stop loop
                                cluster_number=0x0fffffff;                                                          //To stop loop

                                file_flag=1;                                                                        //To indicates that we found empty ROOT
                            }
                        }

                        first_char=first_char+32;                                                                   //Increament to the next ROOT
                    }
                }
            }

            if(cluster_number!=0x0fffffff)                                                                          //Find the next cluster, except when we did found the file we searched for
            {
                cluster_number=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_number);
            }

            if(microSD_flag==microSD_CARD_ERROR && cluster_number==0x00000000 && cluster_number==0x00000001 && (cluster_number>=0x0ffffff0 || cluster_number<=0x0ffffff7))
            {
                cluster_number=0x0fffffff;                                                                          //To stop loop
            }
        }
    }
    ///////////////////////////////////////////////
    //If all the ROOT's clusters are full:
    if(mode==microSD_MODE_empty_ROOT && file_flag==0)                                                               //We didn't found empty space on current ROOT cluster
    {
        cluster_number=microSD_FAT32_new_FILE_cluster;                                                              //Save the last ROOT cluster
        
        microSD_FAT32_new_FILE_cluster=microSD_FAT32_FIND_EMPTY_CLUSTER_ON_FAT_TABLE(0);

        if(microSD_FAT32_new_FILE_cluster==0)
        {
            file_flag=0;                                                                                            //No empty cluster
        }
        else
        {
            file_flag=1;                                                                                            //There is free space for a new ROOT

            /*Update the FAT table with the new ROOT cluster*/
            microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(cluster_number,microSD_FAT32_new_FILE_cluster);             //Write the last cluster on FAT table
            microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(microSD_FAT32_new_FILE_cluster,0x0fffffff);                 //Write the new cluster on FAT table
            
            root_capacity=microSD_FAT32_Sectors_per_Cluster * 512;                                            //One ROOT cluster= sectors per cluster * 512
            microSD_capacity_used=microSD_capacity_used + root_capacity;                                            //Add total ROOT bytes
            microSD_capacity_free=microSD_capacity-microSD_capacity_used;
        }
    }

    return file_flag;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 FIND NEXT CLUSTER AND REWRITE***  ///////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned long microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(unsigned long current_cluster,unsigned long data)
{
    unsigned long next_cluster='\0',fat_sector;

    fat_sector=current_cluster / 128;                                                   //Every cluster is 4 bytes on FAT table so: 512 bytes/4=128

    microSD_temp_address_in_SECTORS=microSD_FAT32_FAT_Region_start + fat_sector;  //Adrress of the 4 bytes of current cluster

    microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);

    if(microSD_flag==microSD_CARD_NOT_ERROR)
    {
        for(;fat_sector>0;fat_sector--)
        {
            current_cluster=current_cluster - 128;                                      //Every sector has 128 'clusters'
        }

        current_cluster=current_cluster * 4;                                            //Every cluster is 4 bytes on FAT table

        next_cluster=((microSD_data[current_cluster+19]<<24) + (microSD_data[current_cluster+18]<<16) + (microSD_data[current_cluster+17]<<8) + microSD_data[current_cluster+16]);  //'next_cluster' can be between 0x0002 to 0xffef

        microSD_data[current_cluster+16]=data;                                          //LSB
        data=(data>>8);                         microSD_data[current_cluster+17]=data;
        data=(data>>8);                         microSD_data[current_cluster+18]=data;
        data=(data>>8);                         microSD_data[current_cluster+19]=data;  //MSB

        microSD_CMD_24_WRITE_BLOCK(microSD_temp_address_in_SECTORS,512);                //Rewrite the sector including the NEW 2 bytes
    }

    return next_cluster;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 FIND EMPTY CLUSTER ON FAT TABLE***  /////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned long microSD_FAT32_FIND_EMPTY_CLUSTER_ON_FAT_TABLE(unsigned long except_cluster)
{
    unsigned int sector_number,FAT_first_byte;
    unsigned long FAT_Region_size,cluster_number=0;

    microSD_temp_address_in_SECTORS=microSD_FAT32_FAT_Region_start;

    FAT_Region_size=microSD_FAT32_FAT_Region_size / microSD_FAT32_Number_of_FAT_copies;

    for(sector_number=0;sector_number<FAT_Region_size;sector_number++)                          //Do this loop as FAT's sectors number
    {
        microSD_CMD_17_READ_BLOCK(microSD_temp_address_in_SECTORS,512);
        microSD_temp_address_in_SECTORS++;                                                      //Adress to the next sector

        if(microSD_flag==microSD_CARD_ERROR)
        {
            sector_number=FAT_Region_size;                                                      //Error, so stop to search
        }
        else                                                                                    //Check the current sector in ROOT
        {
            for(FAT_first_byte=16;FAT_first_byte<528;)
            {
                /*Calculate the cluster number we check now*/
                cluster_number=sector_number * 128;                                         //Every sector on FAT has 128 'fat's' (each 4 bytes)
                cluster_number=cluster_number + ((FAT_first_byte - 16) / 4);

                if(cluster_number!=except_cluster)
                {
                    if( microSD_data[FAT_first_byte]==0x00 && microSD_data[FAT_first_byte+1]==0x00 && microSD_data[FAT_first_byte+2]==0x00 && microSD_data[FAT_first_byte+3]==0x00) //Ascii of '00000000' - available
                    {
                        FAT_first_byte=528;                                                         //To stop loop
                        sector_number=FAT_Region_size;                                              //To stop loop
                    }
                    else
                    {
                        cluster_number=0;
                    }
                }

                FAT_first_byte=FAT_first_byte+4;
            }
        }
    }

    return cluster_number;
}
