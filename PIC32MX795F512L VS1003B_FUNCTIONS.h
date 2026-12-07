//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                   VS1003B DRIVER - FUNCTIONS                                             //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_HARDWARE_RESET(void);
void VS1003B_SOFTEARE_RESET(void);
void VS1003B_WRITE_COMMAND(unsigned char address,unsigned int command);
unsigned int VS1003B_READ_COMMAND(unsigned char address);
void VS1003B_SDI_WRITE(unsigned char data);
void VS1003B_delay(unsigned int cycles);
void VS1003B_TESTS(void);
void VS1003B_STOP_WAV_DECODING(void);
void VS1003B_SET_VOLUME(unsigned int volume);
void VS1003B_MUTE_VOLUME(void);
void VS1003B_SET_BASS(unsigned int bass);
void VS1003B_MUTE_BASS(void);
void VS1003B_SHOW_SONG_INFO(void);
void VS1003B_ZEROS_AFTER_SONG(void);
void VS1003B_UPDATE_WAVE_HEADER_AFTER_RECORDING(unsigned long wave_cluster);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B HARDWARE RESET***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_HARDWARE_RESET(void)
{
    VS1003B_XRESRT=0;   //Hardware reset

    VS1003B_CS_sci=1;
    VS1003B_CS_sdi=1;

    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_10,1);
    VS1003B_XRESRT=1;
    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_10,1);

    VS1003B_SET_VOLUME(0xffff);//Immediately switch analog off

    VS1003B_WRITE_COMMAND(VS1003B_reg_AUDATA_address,10);  //Slowing down analog parts startup
    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_100,1);

    VS1003B_SET_VOLUME(0xfefe); //Switch on the analog parts
    VS1003B_WRITE_COMMAND(VS1003B_reg_AUDATA_address,44101); // 44.1kHz stereo

    VS1003B_SET_VOLUME(0x2020);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B SOFTEARE RESET***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_SOFTEARE_RESET(void)
{
    VS1003B_CS_sci=1;
    VS1003B_CS_sdi=1;

    VS1003B_WRITE_COMMAND(VS1003B_reg_MODE_address,0x0804);    //SM_SETTOZERO='1' - reset

    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_1,1);
    while(VS1003B_DREQ==0);                         //Wait until DREQ is high
    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_1,1);

    SPI3CONbits.ON      =0;         //Disable SPI 3

    VS1003B_CS_sci=1;
    VS1003B_CS_sdi=0;
    VS1003B_SDI_WRITE(0);
    VS1003B_SDI_WRITE(0);
    VS1003B_SDI_WRITE(0);
    VS1003B_SDI_WRITE(0);
    VS1003B_CS_sdi=1;

    SPI3CONbits.ON      =1;         //Enable SPI 3

    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_50,1);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B WRITE COMMAND***  /////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_WRITE_COMMAND(unsigned char address,unsigned int command)
{
    while(VS1003B_DREQ==0);                     //Wait until DREQ is high

    VS1003B_CS_sdi=1;
    VS1003B_CS_sci=0;
    SPI_3_MASTER_WRITE_READ_BYTE(0x02);         //Write instruction
    SPI_3_MASTER_WRITE_READ_BYTE(address);      //Address
    SPI_3_MASTER_WRITE_READ_BYTE(command>>8);   //MSB - data
    SPI_3_MASTER_WRITE_READ_BYTE(command);      //LSB - data
    VS1003B_CS_sci=1;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B READ COMMAND***  //////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned int VS1003B_READ_COMMAND(unsigned char address)
{
    unsigned int command_1,command_2;

    while(VS1003B_DREQ==0);                         //Wait until DREQ is high

    VS1003B_CS_sdi=1;
    VS1003B_CS_sci=0;
    SPI_3_MASTER_WRITE_READ_BYTE(0x03);             //Write instruction
    SPI_3_MASTER_WRITE_READ_BYTE(address);          //Address
    command_1=SPI_3_MASTER_WRITE_READ_BYTE(0x00);   //MSB - data
    command_1=command_1<<8;
    command_2=SPI_3_MASTER_WRITE_READ_BYTE(0x00);   //LSB - data
    command_1=command_1 | command_2;                //'OR' operation
    VS1003B_CS_sci=1;

    return command_1;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B SDI WRITE***  /////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_SDI_WRITE(unsigned char data)
{
  /*Bit #7 - MSB*/
  VS1003B_CLK = 0;//VS1003B_DELAY(VS_CYCLES_low);
  VS1003B_SDO = (data>>7);
  VS1003B_CLK = 1;//VS1003B_DELAY(VS_CYCLES_high);

  /*Bit #6*/
  VS1003B_CLK = 0;//VS1003B_DELAY(VS_CYCLES_low);
  VS1003B_SDO = (data>>6);
  VS1003B_CLK = 1;//VS1003B_DELAY(VS_CYCLES_high);

  /*Bit #5*/
  VS1003B_CLK = 0;//VS1003B_DELAY(VS_CYCLES_low);
  VS1003B_SDO = (data>>5);
  VS1003B_CLK = 1;//VS1003B_DELAY(VS_CYCLES_high);

  /*Bit #4*/
  VS1003B_CLK = 0;//VS1003B_DELAY(VS_CYCLES_low);
  VS1003B_SDO = (data>>4);
  VS1003B_CLK = 1;//VS1003B_DELAY(VS_CYCLES_high);

  /*Bit #3*/
  VS1003B_CLK = 0;//VS1003B_DELAY(VS_CYCLES_low);
  VS1003B_SDO = (data>>3);
  VS1003B_CLK = 1;//VS1003B_DELAY(VS_CYCLES_high);

  /*Bit #2*/
  VS1003B_CLK = 0;//VS1003B_DELAY(VS_CYCLES_low);
  VS1003B_SDO = (data>>2);
  VS1003B_CLK = 1;//VS1003B_DELAY(VS_CYCLES_high);

  /*Bit #1*/
  VS1003B_CLK = 0;//VS1003B_DELAY(VS_CYCLES_low);
  VS1003B_SDO = (data>>1);
  VS1003B_CLK = 1;//VS1003B_DELAY(VS_CYCLES_high);

  /*Bit #0 - LSB*/
  VS1003B_CLK = 0;//VS1003B_DELAY(VS_CYCLES_low);
  VS1003B_SDO = (data);
  VS1003B_CLK = 1;//VS1003B_DELAY(VS_CYCLES_high);

  VS1003B_CLK = 0;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B DELAY***  /////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_DELAY(unsigned int cycles)
{
    while(cycles>0)
    {
        cycles--;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B TESTS***  /////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_TESTS(void)
{
    unsigned char test_result=0;
    unsigned int test_1,test_2;

    VS1003B_WRITE_COMMAND(VS1003B_reg_MODE_address,0x0824);//SM_SDINEW='1', SM_TESTS='1', SM_RESET='1'
    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_1,1);

    //TEST #1: write to 'HDAT0' and 'HDAT1' and read the value, check if the value as inserted
    VS1003B_WRITE_COMMAND(VS1003B_reg_HDAT0_address,0xABAD);
    VS1003B_WRITE_COMMAND(VS1003B_reg_HDAT1_address,0x1DEA);
    test_1=VS1003B_READ_COMMAND(VS1003B_reg_HDAT0_address);
    test_2=VS1003B_READ_COMMAND(VS1003B_reg_HDAT1_address);
    if(test_1==0xABAD && test_2==0x1DEA)
    {
        test_result=1;  //Good
    }

    //TEST #2: memory test - check the internal memory in vs1003b
    if(test_result==1)  //If tests #1 passed
    {
        while(VS1003B_DREQ==0);                     //Wait until DREQ is high

        printf("\rSTART MEMORY TEST...");
        SPI3CONbits.ON      =0;         //Disable SPI 3
        VS1003B_CS_sci=1;
        VS1003B_CS_sdi=0;
        VS1003B_SDI_WRITE(0x4d); //Command
        VS1003B_SDI_WRITE(0xea); //Command
        VS1003B_SDI_WRITE(0x6d); //Command
        VS1003B_SDI_WRITE(0x54); //Command
        VS1003B_SDI_WRITE(0x00);
        VS1003B_SDI_WRITE(0x00);
        VS1003B_SDI_WRITE(0x00);
        VS1003B_SDI_WRITE(0x00);
        VS1003B_CS_sdi=1;
        SPI3CONbits.ON      =1;         //Enable SPI 3

        PIC32MX795F512L_TIMER_1_SECONDS(2); //Delay to get the results of the test

        test_1=VS1003B_READ_COMMAND(VS1003B_reg_HDAT0_address); //The results
        printf("RESULT:%x",test_1);
        if(test_1==0x807f)
        {
            test_result=2;  //All ok
        }
        else
        {
            test_result=0;  //Error
        }
    }

    //Tests results
    if(test_result==2)  //If tests #1, #2 and #3 passed
    {
        printf("\rTESTTING VS1003B COMPLETE!");

        VS1003B_flag=VS1003B_NOT_ERROR;
    }
    else
    {
        printf("\rTESTTING VS1003B FAILED!");

        VS1003B_flag=VS1003B_ERROR;

        CPU_standby_LED=0;
        CPU_operation_LED=0;
        CPU_error_LED=1;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B STOP WAV DECODING***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_STOP_WAV_DECODING(void)
{
    unsigned int command;
    unsigned char number_of_bytes;

    command=VS1003B_READ_COMMAND(VS1003B_reg_MODE_address);         //Read the current value of MODE register
    command=command | 0x0008;                                       //SM_OUTOFWAV='1' - jump out of WAV decoding
    VS1003B_WRITE_COMMAND(VS1003B_reg_MODE_address,command);        //Write the 'reset' command

    VS1003B_CS_sci=1;
    do                                                              //Send data ('0') honouring DREQ until 'SCI_HDAT1' will clear
    {
        while(VS1003B_DREQ==0);                                     //Wait until DREQ is high

        VS1003B_CS_sdi=0;
        for(number_of_bytes=0;number_of_bytes<32;number_of_bytes++)
        {
            SPI_3_MASTER_WRITE_READ_BYTE(0x00);                     //Write 32 bytes of '0' to VS1003B
        }
        VS1003B_CS_sdi=1;

        command=VS1003B_READ_COMMAND(VS1003B_reg_HDAT1_address);    //Read the current value of MODE register
    }
    while(command!=0);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B SET VOLUME***  ////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_SET_VOLUME(unsigned int volume)
{
    VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,volume);   //Set the volume
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B MUTE VOLUME***  ///////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_MUTE_VOLUME(void)
{
    VS1003B_WRITE_COMMAND(VS1003B_reg_VOL_address,VS1003B_VOL_0);   //Set the volume
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B SET BASS***  //////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_SET_BASS(unsigned int bass)
{
    VS1003B_WRITE_COMMAND(VS1003B_reg_BASS_address,bass); //Bass Enhancer VSBE: SB_AMPLITUDE='f'-15db, SB_FREQLIMIT='2'-20Hz
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B MUTE BASS***  /////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_MUTE_BASS(void)
{
    VS1003B_WRITE_COMMAND(VS1003B_reg_BASS_address,VS1003B_BASS_0);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B SHOW SONG INFO***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_SHOW_SONG_INFO(void)
{
    unsigned char seconds,minutes;
    unsigned int data,hours;

    SPI3CONbits.ON      =1;         //Enable SPI 3

    switch(VS1003B_show_info)
    {
        /*SONG MODE*/
        case 50:    //After 50 clusters
            data=VS1003B_READ_COMMAND(VS1003B_reg_AUDATA_address);
            data=data & 0x0001; //Delet all except bit0 (LSB)
            if(data==1)
            {
                printf("\rQUALITY SOUND:STEREO");
            }
            else
            {
                printf("\rQUALITY SOUND:MONO");
            }
            break;
        //////////////////////////////////////////////////////////////////////////
        /*SONG VERSION*/
        case 100:    //After 100 clusters
            data=VS1003B_READ_COMMAND(VS1003B_reg_HDAT1_address);
            data=(data & 0x0008)>>3; //Delet all except bit3 (MP3 HEADER: version)
            if(data==0)
            {
                printf("\rVERSION: MPEG-2");
            }
            else
            {
                printf("\rVERSION: MPEG-1");
            }
            VS1003B_show_info_MPEG_KIND=data;
            break;
        //////////////////////////////////////////////////////////////////////////
        /*SONG BIT RATE*/
        case 150:    //After 150 clusters
            data=VS1003B_READ_COMMAND(VS1003B_reg_HDAT0_address);
            data=(data & 0xf000)>>12; //Delet all except bit3 (MP3 HEADER: bit rate)
            if(VS1003B_show_info_MPEG_KIND==1)
            {
                switch(data)    //For MPEG-1
                {
                    case 1:  printf("\rBIT RATE: 32kbps");    break;
                    case 2:  printf("\rBIT RATE: 40kbps");    break;
                    case 3:  printf("\rBIT RATE: 48kbps");    break;
                    case 4:  printf("\rBIT RATE: 56kbps");    break;
                    case 5:  printf("\rBIT RATE: 64kbps");    break;
                    case 6:  printf("\rBIT RATE: 80kbps");    break;
                    case 7:  printf("\rBIT RATE: 96kbps");    break;
                    case 8:  printf("\rBIT RATE: 112kbps");   break;
                    case 9:  printf("\rBIT RATE: 128kbps");   break;
                    case 10: printf("\rBIT RATE: 160kbps");   break;
                    case 11: printf("\rBIT RATE: 192kbps");   break;
                    case 12: printf("\rBIT RATE: 224kbps");   break;
                    case 13: printf("\rBIT RATE: 256kbps");   break;
                    case 14: printf("\rBIT RATE: 320kbps");   break;
                }
            }
            else
            {
                switch(data)    //For MPEG-2
                {
                    case 1:  printf("\rBIT RATE: 8kbps");   break;
                    case 2:  printf("\rBIT RATE: 16kbps");   break;
                    case 3:  printf("\rBIT RATE: 24kbps");   break;
                    case 4:  printf("\rBIT RATE: 32kbps");   break;
                    case 5:  printf("\rBIT RATE: 64kbps");   break;
                    case 6:  printf("\rBIT RATE: 80kbps");   break;
                    case 7:  printf("\rBIT RATE: 56kbps");   break;
                    case 8:  printf("\rBIT RATE: 64kbps");   break;
                    case 9:  printf("\rBIT RATE: 128kbps");   break;
                    case 10: printf("\rBIT RATE: 160kbps");   break;
                    case 11: printf("\rBIT RATE: 112kbps");   break;
                    case 12: printf("\rBIT RATE: 128kbps");   break;
                    case 13: printf("\rBIT RATE: 256kbps");   break;
                    case 14: printf("\rBIT RATE: 320kbps");   break;
                }
            }
            break;
        //////////////////////////////////////////////////////////////////////////
        /*SONG FREQUENCY*/
        case 200:    //After 200 clusters
            data=VS1003B_READ_COMMAND(VS1003B_reg_HDAT0_address);
            data=(data & 0x0c00)>>10; //Delet all except bit3 (MP3 HEADER: frequency)
            if(VS1003B_show_info_MPEG_KIND==1)
            {
                switch(data)    //For MPEG-1
                {
                    case 0:  printf("\rFREQUENCY: 44.1KHz");  break;
                    case 1:  printf("\rFREQUENCY: 48KHz");    break;
                    case 2:  printf("\rFREQUENCY: 32KHz");    break;
                }
            }
            else
            {
                switch(data)    //For MPEG-2
                {
                    case 0:  printf("\rFREQUENCY: 22.050Hz"); break;
                    case 1:  printf("\rFREQUENCY: 24KHz");    break;
                    case 2:  printf("\rFREQUENCY: 16KHz");    break;
                }
            }

            VS1003B_show_info=0;    //Reset, to show again all messages
            break;
        //////////////////////////////////////////////////////////////////////////
        /*SONG TIME*/
        default:
            data=VS1003B_READ_COMMAND(VS1003B_reg_DECODE_TIME_address);
            hours=data / 3600;
            data=data-(hours * 3600);   //Decreament the hours from the count
            minutes=data / 60;
            seconds=data-(minutes * 60);//Decreament the minutes from the count
            printf("\rTIME (H.M.S): %d %d %d",hours,minutes,seconds);
            break;
    }

    SPI3CONbits.ON      =0;         //Disable SPI 3
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B ZEROS AFTER SONG***  //////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_ZEROS_AFTER_SONG(void)
{
    unsigned char count;
    unsigned int bytes;

    SPI3CONbits.ON      =0;         //Disable SPI 3

    VS1003B_CS_sci=1;

    for(bytes=0;bytes<2048;bytes++)
    {
        while(VS1003B_DREQ==0);                                     //Wait until DREQ is high
        VS1003B_CS_sdi=0;
        for(count=0;count<32;count++)
        {
            VS1003B_SDI_WRITE(0);
        }
        VS1003B_CS_sdi=1;
    }

    SPI3CONbits.ON      =1;         //Enable SPI 3
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B UPDATE WAVE HEADER AFTER RECORDING***  ////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void VS1003B_UPDATE_WAVE_HEADER_AFTER_RECORDING(unsigned long wave_cluster)
{
    unsigned long address,data,vs_rec_sample_rate=8000; //8Khz

    address=(((wave_cluster - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)

    microSD_CMD_17_READ_BLOCK(address,512);

    printf("\rRECORD MODE: BLOCK: %lu",vs1003b_recording_wav_block_counts);
    /*CALCULATE HERE!!!!!*/
    data=(vs1003b_recording_wav_block_counts * 256) + 52;
    printf("\rRECORD MODE: CALCULATE vs_rec_file_size=%lu",data);
    microSD_data[16+4]=data;
    microSD_data[16+5]=(data>>8);
    microSD_data[16+6]=(data>>16);
    microSD_data[16+7]=(data>>24);
    //////////////////////////////////////////////
    printf("\rRECORD MODE: CALCULATE vs_rec_sample_rate=%lu",vs_rec_sample_rate);
    microSD_data[16+24]=vs_rec_sample_rate;
    microSD_data[16+25]=(vs_rec_sample_rate>>8);
    microSD_data[16+26]=(vs_rec_sample_rate>>16);
    microSD_data[16+27]=(vs_rec_sample_rate>>24);
    //////////////////////////////////////////////
    data=(vs_rec_sample_rate * 256) / 505;
    printf("\rRECORD MODE: CALCULATE vs_rec_byte_rate=%lu",data);
    microSD_data[16+28]=data;
    microSD_data[16+29]=(data>>8);
    microSD_data[16+30]=(data>>16);
    microSD_data[16+31]=(data>>24);
    //////////////////////////////////////////////
    data=vs1003b_recording_wav_block_counts * 505;
    printf("\rRECORD MODE: CALCULATE vs_rec_num_of_samples=%lu",data);
    microSD_data[16+48]=data;
    microSD_data[16+49]=(data>>8);
    microSD_data[16+50]=(data>>16);
    microSD_data[16+51]=(data>>24);
    //////////////////////////////////////////////
    data=vs1003b_recording_wav_block_counts * 256;
    printf("\rRECORD MODE: CALCULATE vs_rec_data_size=%lu",data);
    microSD_data[16+56]=data;
    microSD_data[16+57]=(data>>8);
    microSD_data[16+58]=(data>>16);
    microSD_data[16+59]=(data>>24);

    microSD_CMD_24_WRITE_BLOCK(address,512);
}

