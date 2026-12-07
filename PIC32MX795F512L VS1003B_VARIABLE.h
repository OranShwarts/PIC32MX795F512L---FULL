//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                   VS1003B DRIVER - VARIABLES                                             //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~MAIN FLAG:
#define VS1003B_NOT_ERROR                   0                                               //No error
#define VS1003B_READY                       1                                               //After initial complete
#define VS1003B_ERROR                       2                                               //Error
unsigned char VS1003B_flag                  =VS1003B_NOT_ERROR;                             //The defualt
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~GENERAL USE:

/*VS1003B REGISTER'S ADDRESSES*/
#define VS1003B_reg_MODE_address        0x00
#define VS1003B_reg_STATUS_address      0x01
#define VS1003B_reg_BASS_address        0x02
#define VS1003B_reg_CLOCKF_address      0x03
#define VS1003B_reg_DECODE_TIME_address 0x04
#define VS1003B_reg_AUDATA_address      0x05
#define VS1003B_reg_HDAT0_address       0x08
#define VS1003B_reg_HDAT1_address       0x09
#define VS1003B_reg_VOL_address         0x0b
#define VS1003B_reg_AICTRL0_address     0x0c
#define VS1003B_reg_AICTRL1_address     0x0d

/*SPI BUSES*/
#define VS1003B_CS_SCI                  VS1003B_CS=0;
#define VS1003B_CS_SDI                  VS1003B_CS=1;

/*VOLUME*/
/*
 * '0xfefe' -> 0x fe fe -> 'fe' - left channel, 'fe' - right channel
 */
#define VS1003B_VOL_0                   0xfefe
#define VS1003B_VOL_10                  0x6c6c
#define VS1003B_VOL_20                  0x6060
#define VS1003B_VOL_30                  0x5454
#define VS1003B_VOL_40                  0x4848
#define VS1003B_VOL_50                  0x3c3c
#define VS1003B_VOL_60                  0x3030
#define VS1003B_VOL_70                  0x2424
#define VS1003B_VOL_80                  0x1818
#define VS1003B_VOL_90                  0x0c0c
#define VS1003B_VOL_100                 0x0000

#define VS1003B_BASS_0                  0x0000
#define VS1003B_BASS_10                 0x0022
#define VS1003B_BASS_20                 0x0042
#define VS1003B_BASS_30                 0x0062
#define VS1003B_BASS_40                 0x0082
#define VS1003B_BASS_50                 0x00a2
#define VS1003B_BASS_60                 0x00b2
#define VS1003B_BASS_70                 0x00c2
#define VS1003B_BASS_80                 0x00d2
#define VS1003B_BASS_90                 0x00e2
#define VS1003B_BASS_100                0x00f2

unsigned long VS1003B_song_INDEX        =0;               //Index for songs in microSD

unsigned char VS1003B_show_info         =0;
unsigned char VS1003B_show_info_MPEG_KIND=0;

#define VS1003B_PLAY_MP3_and_SHOW_INFO      1
#define VS1003B_PLAY_MP3_without_SHOW_INFO  2
#define VS1003B_PLAY_WAV_and_SHOW_INFO      3
#define VS1003B_PLAY_WAV_without_SHOW_INFO  4

/*For delays - function: 'VS1003B_delay()'*/
#define VS_CYCLES_low   2
#define VS_CYCLES_high  2

unsigned long vs1003b_recording_wav_block_counts=0;

#define VS1003B_RECORDING_SOURCE_MIC        1
#define VS1003B_RECORDING_SOURCE_LINE_IN    2

#define VS1003B_RECORDING_ECHO              1
#define VS1003B_RECORDING_NO_ECHO           2

const unsigned char vs1003b_wav_header[60] = {
  'R', 'I', 'F', 'F',
  0xFF, 0xFF, 0xFF, 0xFF,
  'W', 'A', 'V', 'E',
  'f', 'm', 't', ' ',
  0x14, 0, 0, 0,          /* 20 */
  0x11, 0,                /* IMA ADPCM */
  0x1, 0,                 /* chan */
  0x0, 0x0, 0x0, 0x0,     /* sampleRate */
  0x0, 0x0, 0x0, 0x0,     /* byteRate */
  0, 1,                   /* blockAlign */
  4, 0,                   /* bitsPerSample */
  2, 0,                   /* byteExtraData */
  0xf9, 0x1,              /* samplesPerBlock = 505 */
  'f', 'a', 'c', 't',     /* subChunk2Id */
  0x4, 0, 0, 0,           /* subChunk2Size */
  0xFF, 0xFF, 0xFF, 0xFF, /* numOfSamples */
  'd', 'a', 't', 'a',
  0xFF, 0xFF, 0xFF, 0xFF
};




