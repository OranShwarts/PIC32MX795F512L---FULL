//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                   microSD DRIVER - VARIABLES                                             //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~MAIN FLAG:
#define microSD_CARD_NOT_ERROR              0                                               //No error
#define microSD_CARD_INITIALIZE             1                                               //Sign after microSD initial complete successfully, so we can initial as FAT16 or FAT32
#define microSD_CARD_READY                  2                                               //Sign after microSD initial as FAT16 or FAT32 complete successfully, so we can use 'file actions'
#define microSD_CARD_NO_SD                  3                                               //No microSD connected
#define microSD_CARD_ERROR                  4                                               //Error
unsigned char microSD_flag                  =microSD_CARD_NO_SD;                            //Use with 'SDcard_SD_flag(void)' function
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~GENERAL USE:
unsigned char                               microSD_data[530]="0";                          //VERY IMPORTANT: start to put data from 'SD_arr[16]' only! holds the data
unsigned char                               microSD_ROOT_data[34]="0";                      //Holds the ROOT data
unsigned long long                          microSD_number_of_sectors_on_card=0;            //Sectors
unsigned long                               microSD_temp_address_in_SECTORS=0;              //Sectors
unsigned long long                          microSD_capacity=0;                             //Bytes
unsigned long long                          microSD_capacity_used=0;                        //Bytes
unsigned long long                          microSD_capacity_free=0;                        //Bytes
////////////////////
#define microSD_MODE_index                  1                                               //For 'file actions'
#define microSD_MODE_name                   2                                               //For 'file actions'
#define microSD_MODE_empty_ROOT             3                                               //For 'file actions'
#define microSD_MODE_check_NEW_name         4                                               //For 'file actions'
////////////////////
#define microSD_READ_ROOT                   1                                               //For 'FAT16 FUNCTIONS'/'FAT32 FUNCTIONS'
#define microSD_WRITE_ROOT                  2                                               //For 'FAT16 FUNCTIONS'/'FAT32 FUNCTIONS'
////////////////////
#define microSD_with_PC                     0                                               //Read the file and print on pc
#define microSD_with_VS1003B                1                                               //Read the file and play with VS1003B
#define microSD_with_ILI9341                2                                               //Read the file and show on ILI9341

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~FAT32
unsigned long                               microSD_FAT32_ROOT_first_cluster=0;             //Cluster number
unsigned long                               microSD_FAT32_ROOT_and_DATA_Region_start=0;     //Sectors
unsigned long                               microSD_FAT32_FAT_Region_size=0;                //Sectors
unsigned long                               microSD_FAT32_ROOT_and_DATA_Region_size=0;      //Sectors
unsigned long                               microSD_FAT32_new_FILE_cluster=0;               //Cluster with empty ROOT
unsigned long                               microSD_FAT32_new_FILE_address_sector=0;        //Address for 'empty ROOT'
unsigned char                               microSD_FAT32_Sectors_per_Cluster=0;      //Sectors
unsigned long                               microSD_FAT32_Sectors_per_FAT=0;          //Sectors
unsigned char                               microSD_FAT32_Number_of_FAT_copies=0;     //FAT copies
unsigned long                               microSD_FAT32_FAT_Region_start=0;         //FAT16: bytes , FAT32: sectors
unsigned int                                microSD_FAT32_new_FILE_place=0;           //Place in sector for 'empty root' - ROOT in sector (jumps of 32 bytes each)
////////////////////
unsigned long                               microSD_FAT32_number_of_FILES=0;          //Total files
unsigned long                               microSD_FAT32_file_INDEX=0;               //Index for files

unsigned char new_file_name[13]="\0";




