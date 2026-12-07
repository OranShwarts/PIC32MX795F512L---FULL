//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                   VS1003B DRIVER - PLAY MUSIC                                            //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char VS1003B_PLAY_SONG(unsigned char mode,unsigned long index,unsigned char *name,unsigned char show_info);
void VS1003B_PLAY_ALL(unsigned long index);
void microSD_FAT32_action_with_data_PLAY_MUSIC_WITH_VS1003B(signed long long file_size,unsigned long cluster_to_read,unsigned char show_info);
void microSD_READ_BLOCK_AND_SEND_TO_VS1003B(unsigned long address,unsigned long block_len);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY SONG***  /////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char VS1003B_PLAY_SONG(unsigned char mode,unsigned long index,unsigned char *name,unsigned char show_info)
{
    unsigned char file_found_flag=1;
    unsigned int command_1,command_2;

    if(VS1003B_flag==VS1003B_READY)
    {
        VS1003B_WRITE_COMMAND(VS1003B_reg_DECODE_TIME_address,0x0000);//Reset

        /*PLAY THE MUSIC - READ THE FILE FROM microSD*/
        file_found_flag=microSD_FAT32_file_action_READ_FILE(mode,index,name,microSD_with_VS1003B,show_info);

        /*AFTER THE SONG - SEND 2048 BYTES OF '0h'*/
        VS1003B_ZEROS_AFTER_SONG();

        if(file_found_flag==1)  //If file found/*.MP3/*.WAV
        {
            /*WAIT THE DECODING OF THE SONG COMPLETE*/
            do
            {
                command_1=VS1003B_READ_COMMAND(VS1003B_reg_HDAT0_address);
                command_2=VS1003B_READ_COMMAND(VS1003B_reg_HDAT1_address);
            }
                while(command_1!=0 && command_2!=0);

            VS1003B_SOFTEARE_RESET();
        }
    }

    return file_found_flag; //'0'-didn't found the file/not MP3 or WAV, '1'-file found
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B PLAY ALL***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_PLAY_ALL(unsigned long index)
{
    unsigned char file_found_flag,i;

    if(VS1003B_flag==VS1003B_READY)
    {
        for(i=0;i<10;i++)    //Play 10 songs
        {
            printf("\rindex=%lu",index);
            file_found_flag=VS1003B_PLAY_SONG(microSD_MODE_index,index,0,VS1003B_PLAY_MP3_and_SHOW_INFO);

            index++;    //Next song

            if(file_found_flag==0)
            {
                index=1;    //We came to the last song
            }
        }
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD FAT32 action with data PLAY MUSIC WITH VS1003B***  ////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_action_with_data_PLAY_MUSIC_WITH_VS1003B(signed long long file_size,unsigned long cluster_to_read,unsigned char show_info)
{
    unsigned long sector_number;

    /*CHECK IF THE SONG IS MP3/WAV*/
    if(((show_info==VS1003B_PLAY_MP3_and_SHOW_INFO || show_info==VS1003B_PLAY_MP3_without_SHOW_INFO) &&
      (((microSD_ROOT_data[8]=='M' && microSD_ROOT_data[9]=='P') ||  (microSD_ROOT_data[8]=='m' && microSD_ROOT_data[9]=='p')) && microSD_ROOT_data[10]=='3')) ||
      ((show_info==VS1003B_PLAY_WAV_and_SHOW_INFO || show_info==VS1003B_PLAY_WAV_without_SHOW_INFO) &&
      ((microSD_ROOT_data[8]=='W' && microSD_ROOT_data[9]=='A' && microSD_ROOT_data[10]=='V') ||  (microSD_ROOT_data[8]=='w' && microSD_ROOT_data[9]=='a' && microSD_ROOT_data[10]=='v'))))
    {
        VS1003B_CS_sci=1;
        VS1003B_CS_sdi=1;

        SPI3CONbits.ON      =0;         //Disable SPI 3

        VS1003B_show_info=0;    //Reset, to show all messages

        while(file_size>0)                                                                                              //Read the file
        {
            microSD_temp_address_in_SECTORS=(((cluster_to_read - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)

            for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster && file_size>0;sector_number++)   //Read the cluster
            {
                microSD_READ_BLOCK_AND_SEND_TO_VS1003B(microSD_temp_address_in_SECTORS,512);
                microSD_temp_address_in_SECTORS++;
                file_size=file_size-512;
            }

            cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_to_read);

            /*SHOW INFORMATION ON THE CURRENT SONG (not for 'sounds'), MP3: ALL INFO, WAV: ONLY TIME*/
            if(show_info==VS1003B_PLAY_MP3_and_SHOW_INFO || show_info==VS1003B_PLAY_WAV_and_SHOW_INFO)
            {
                if(show_info==VS1003B_PLAY_MP3_and_SHOW_INFO)
                {
                    VS1003B_show_info++;
                }
                
                VS1003B_SHOW_SONG_INFO();
            }
        }

        SPI3CONbits.ON      =1;         //Enable SPI 3
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD READ BLOCK AND SEND TO VS1003B***  ////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_READ_BLOCK_AND_SEND_TO_VS1003B(unsigned long address,unsigned long block_len)
{
    /*
     * Command 17 - Read a block
     */
    unsigned char i;
    unsigned char respons_R1=0xff;
    unsigned int data_byte_number;

    microSD_CS=0;                                                                       //Enable CS
    SPI_1_MASTER_WRITE_READ_BYTE(0x51);                                                 //Command
    SPI_1_MASTER_WRITE_READ_BYTE(address>>24);                                          //Argument byte 4 (MSB)
    SPI_1_MASTER_WRITE_READ_BYTE(address>>16);                                          //Argument byte 3
    SPI_1_MASTER_WRITE_READ_BYTE(address>>8);                                           //Argument byte 2
    SPI_1_MASTER_WRITE_READ_BYTE(address);                                              //Argument byte 1 (LSB)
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
            for(data_byte_number=16;data_byte_number<block_len+16;)   //The data start from place 16!
            {
                while(VS1003B_DREQ==0);                     //Wait until DREQ is high
                VS1003B_CS_sdi=0;

                /*We can send to VS1003B 32 bytes befor checking DREQ pin on the next time*/
                for(i=0;i<16;i++)
                {
                    microSD_data[data_byte_number]=SPI_1_MASTER_WRITE_READ_BYTE(0xff);
                    VS1003B_SDI_WRITE(microSD_data[data_byte_number]);
                    data_byte_number++;
                    microSD_data[data_byte_number]=SPI_1_MASTER_WRITE_READ_BYTE(0xff);
                    VS1003B_SDI_WRITE(microSD_data[data_byte_number]);
                    data_byte_number++;
                }

                VS1003B_CS_sdi=1;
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
    microSD_CS=1;
}





