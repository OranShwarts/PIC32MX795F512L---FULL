//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                       microSD DRIVER - FAT32 - FILE ACTION - DELETE FILE                                 //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_DELETE_FILE(unsigned char mode,unsigned long index,unsigned char *name);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT16 and FAT32 file action DELETE FILE***  ///////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_file_action_DELETE_FILE(unsigned char mode,unsigned long index,unsigned char *name)
{
    unsigned char file_found_flag;
    unsigned long bytes_per_cluster,cluster_to_read=0;
    unsigned long long file_size=0;
    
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
            /*FIND THE SIZE TO READ ALL THE BYTES OF THE FILE*/
            file_size=microSD_ROOT_data[28];                                                    //LSB
            file_size=(file_size + (microSD_ROOT_data[29]<<8));
            file_size=(file_size + (microSD_ROOT_data[30]<<16));
            file_size=(file_size + (microSD_ROOT_data[31]<<24));                                //MSB

            //////////////////////////////////////////////////////////////
            if(file_size!=0)
            {
                file_size=microSD_FAT32_CALCULATE_FILE_SIZE(file_size);                             //Calculate file size as FAT (in cluster)

                /*SAVE THE CHANGES ON THE GLOBAL VARIABLE*/
                microSD_capacity_used=microSD_capacity_used - file_size;
                microSD_capacity_free=microSD_capacity-microSD_capacity_used;
            }
                
            microSD_FAT32_number_of_FILES--;

            /*FIND ALL CLUSTERS OF THE FILE AND PUT '0000'*/
            bytes_per_cluster=microSD_FAT32_Sectors_per_Cluster * 512;

            /*FIND CURRENT CLUSTER NUMBER*/
            cluster_to_read=((microSD_ROOT_data[21]<<24) + (microSD_ROOT_data[20]<<16) + (microSD_ROOT_data[27]<<8) + microSD_ROOT_data[26]);

            while(file_size>0)                                                                  //Read the file to delete
            {
                cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER_AND_REWRITE(cluster_to_read,0);

                if(microSD_flag==microSD_CARD_NOT_ERROR)
                {
                    file_size=file_size - bytes_per_cluster;
                }
                else
                {
                    file_size=0;                                                                //Stop becuase of an error
                }
            }

            if(microSD_flag==microSD_CARD_NOT_ERROR)
            {
                microSD_ROOT_data[0]=0xe5;

                switch(mode)
                {
                    case microSD_MODE_index:    file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_WRITE_ROOT,index,0); break;  //Write the 'SD_ROOT_data[]' to the microSD
                    case microSD_MODE_name:     file_found_flag=microSD_FAT32_ROOT_ACTIONS(mode,microSD_WRITE_ROOT,0,name);  break;  //Write the 'SD_ROOT_data[]' to the microSD
                }
            }

            //////////////////////////////////////////////////////////////
            if(file_found_flag==0)                                                                  //File didn't found
            {
                printf("\r\rCOULDN'T WRITE TO FILE!");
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
