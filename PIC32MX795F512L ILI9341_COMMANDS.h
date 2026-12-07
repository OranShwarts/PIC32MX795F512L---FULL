//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                    ILI9341 DRIVER - COMMANDS                                             //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*FOR INITIAL*/
void ILI9341_DISPLAY_OFF(void);
void ILI9341_DISPLAY_ON(void);
void ILI9341_HARDWARE_RESET(void);
void ILI9341_POWER_CONTROL_A(void);
void ILI9341_POWER_CONTROL_B(void);
void ILI9341_DRIVER_TIMING_CONTROL_A(void);
void ILI9341_DRIVER_TIMING_CONTROL_B(void);
void ILI9341_POWER_ON_SWQUENCE_CONTROL(void);
void ILI9341_PUMP_RATIO_CONTROL(void);
void ILI9341_POWER_CONTROL_1(void);
void ILI9341_POWER_CONTROL_2(void);
void ILI9341_VCOM_CONTROL_1(void);
void ILI9341_VCOM_CONTROL_2(void);
void ILI9341_FRAME_RATE_CONTROL_NORMAL_MODE(void);
void ILI9341_FRAME_RATE_CONTROL_IDLE_MODE(void);
void ILI9341_DISPLAY_FUNCTION_CONTROL(void);
void ILI9341_COLMOD_PIXEL_FORMAT_SET(void);
void ILI9341_ENABLE_3G(void);
void ILI9341_POSITIVE_GAMMA_CORRECTION(void);
void ILI9341_NEGATIVE_GAMMA_CORRECTION(void);
void ILI9341_DISPLAY_INVERSION_CONTROL(void);
void ILI9341_GAMMA_SET(void);
unsigned char ILI9341_READ_SELF_DIAGNOSTIC_RESULT(void);

/*FOR OPERATION*/
void ILI9341_NORMAL_DISPLAY_MODE_ON(void);
void ILI9341_MEMORY_ACCESS_CONTROL(unsigned char mode);
void ILI9341_SLEEP_OUT(void);
void ILI9341_ENTER_SLEEP_MODE(void);
void ILI9341_IDLE_MODE_OFF(void);
void ILI9341_IDLE_MODE_ON(void);
void ILI9341_DISPLAY_INVERSION_OFF(void);
void ILI9341_DISPLAY_INVERSION_ON(void);
void ILI9341_VERTICAL_SCROLLING_DEFINITION(unsigned int top_fixed_area,unsigned int height_area,unsigned int bottom_fixed_area);
void ILI9341_VERTICAL_SCROLLING_START_ADDRESS(unsigned int page_address);
void ILI9341_PICTURE_SLIDESHOWE(unsigned char *pixel);
void ILI9341_PICTURE_SLIDESHOWE_EXIT(void);
void ILI9341_SET_BACKLIGHT_BY_PWM(unsigned char duty_cycle);

/*FOR DRAW*/
void ILI9341_COLUMN_ADDRESS_SET(unsigned int column_start,unsigned int column_end);
void ILI9341_PAGE_ADDRESS_SET(unsigned int page_start,unsigned int page_end);
void ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL(unsigned char *pixel);
void ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_INVERT(unsigned char *pixel);
void ILI9341_MEMORY_WRITE_PICTURE_NORMAL(unsigned char *pixel,unsigned int column_s,unsigned int column_e,unsigned int page_s,unsigned int page_e);
void ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(unsigned int color);
void ILI9341_MEMORY_WRITE_DRAW_SQUARE(unsigned int color,unsigned int page_start,unsigned int column_start);
void ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL_FROM_microSD(unsigned long index);
void ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(unsigned long index,unsigned int column_s,unsigned int column_e,unsigned int page_s);
void ILI9341_WRITE_CHARACTER(unsigned char *arr,unsigned int color,unsigned int column,unsigned int page);
void ILI9341_NOTE_PAD(unsigned int color);

/*PART OF 'microSD_FAT32_file_action_READ_FILE'*/
void microSD_FAT32_action_with_data_SHOW_ON_TFT(signed long long file_size,unsigned long cluster_to_read);
unsigned char microSD_READ_BLOCK_AND_SEND_TO_ILI9341_FULL_SCREEN(unsigned long address,unsigned long block_len);
unsigned char microSD_READ_BLOCK_AND_SEND_TO_ILI9341_NOT_FULL_SCREEN(unsigned long address,unsigned long block_len);


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_WRITE_CHARACTER(unsigned char *arr,unsigned int color,unsigned int column,unsigned int page)
{
    /*SIZE: 10*13 (column*page)*/
    unsigned char position,x;
 
    x=column;

    for(position=0;position<130;position++)//10*13=130
    {
        if(arr[position]==0xf)
        {
            ILI9341_COLUMN_ADDRESS_SET(x,x);
            ILI9341_PAGE_ADDRESS_SET(page,page);
            ILI9341_CS=0;   //Enable
            ILI9341_D_C=0;  //Command strob
            SPI_2_MASTER_WRITE_READ_BYTE(0x2c);  //Command
            ILI9341_D_C=1;  //Data strob
            SPI_2_MASTER_WRITE_READ_BYTE(color>>8);  //Data, high byte
            SPI_2_MASTER_WRITE_READ_BYTE(color);     //Data, low byte
            ILI9341_CS=1;   //Disable
        }
        
        x++;
        if(x==(column+10))
        {
            x=column;
            page++;
        }
    }  
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL_FROM_microSD(unsigned long index)
{
    ILI9341_PAGE_ADDRESS_SET(0,319);    //Start pixel
    ILI9341_COLUMN_ADDRESS_SET(0,239);  //Start pixel

    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x2c);  //Command
    ILI9341_D_C=1;  //Data strob
   
    ili9341_picture_from_microsd_kind=ILI9341_PICTURE_FULL_SCREEN;
    microSD_FAT32_file_action_READ_FILE(microSD_MODE_index,index,0,microSD_with_ILI9341,0);

    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(unsigned long index,unsigned int column_s,unsigned int column_e,unsigned int page_s)
{
    page_number_for_microsd=page_s;
    calculate_column_for_microsd=column_e-column_s;

    /*
     * The column pointer start/end is const, the only value that change (increments), is the page pointer
     */
    ILI9341_COLUMN_ADDRESS_SET(column_s,column_e);  //Start pixel
    ILI9341_PAGE_ADDRESS_SET(page_s,page_s);    //Start pixel

    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x2c);  //Command
    ILI9341_D_C=1;  //Data strob
    
    ili9341_picture_from_microsd_kind=ILI9341_PICTURE_NOT_FULL_SCREEN;
    microSD_FAT32_file_action_READ_FILE(microSD_MODE_index,index,0,microSD_with_ILI9341,0);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_NOTE_PAD(unsigned int color)
{
    unsigned char character,c,i;
    unsigned int column,page;

    column=10;//column
    page=0;//page

    do
    {
        ILI9341_WRITE_CHARACTER(character_POINTER,color,column,page);

        do
        {
            character=PIC32MX795F512L_UART_2_READ_BYTE();
        }
        while(character=='\0');

        ILI9341_COLUMN_ADDRESS_SET(column,column+10);
        for(c=page;c<(page+13);c++)
        {
            ILI9341_PAGE_ADDRESS_SET(c,c);
            ILI9341_CS=0;   //Enable
            ILI9341_D_C=0;  //Command strob
            SPI_2_MASTER_WRITE_READ_BYTE(0x2c);  //Command
            ILI9341_D_C=1;  //Data strob
            for(i=1;i<10;i++)
            {
                SPI_2_MASTER_WRITE_READ_BYTE(ILI9341_WHITE>>8);  //Data, high byte
                SPI_2_MASTER_WRITE_READ_BYTE(ILI9341_WHITE);     //Data, low byte
            }
            ILI9341_CS=1;   //Disable
        }

    ILI9341_WRITE_CHARACTER(character_W,ILI9341_YELLOW,0,0);
    ILI9341_WRITE_CHARACTER(character_0,ILI9341_YELLOW,10,0);
        switch(character)
        {
            case '0':   ILI9341_WRITE_CHARACTER(character_0,color,column,page);break;
            case '1':   ILI9341_WRITE_CHARACTER(character_1,color,column,page);break;
            case '2':   ILI9341_WRITE_CHARACTER(character_2,color,column,page);break;
            case '3':   ILI9341_WRITE_CHARACTER(character_3,color,column,page);break;
            case '4':   ILI9341_WRITE_CHARACTER(character_4,color,column,page);break;
            case '5':   ILI9341_WRITE_CHARACTER(character_5,color,column,page);break;
            case '6':   ILI9341_WRITE_CHARACTER(character_6,color,column,page);break;
            case '7':   ILI9341_WRITE_CHARACTER(character_7,color,column,page);break;
            case '8':   ILI9341_WRITE_CHARACTER(character_8,color,column,page);break;
            case '9':   ILI9341_WRITE_CHARACTER(character_9,color,column,page);break;

            case 'A':   ILI9341_WRITE_CHARACTER(character_A,color,column,page);break;
            case 'B':   ILI9341_WRITE_CHARACTER(character_B,color,column,page);break;
            case 'C':   ILI9341_WRITE_CHARACTER(character_C,color,column,page);break;
            case 'D':   ILI9341_WRITE_CHARACTER(character_D,color,column,page);break;
            case 'E':   ILI9341_WRITE_CHARACTER(character_E,color,column,page);break;
            case 'F':   ILI9341_WRITE_CHARACTER(character_F,color,column,page);break;
            case 'G':   ILI9341_WRITE_CHARACTER(character_G,color,column,page);break;
            case 'H':   ILI9341_WRITE_CHARACTER(character_H,color,column,page);break;
            case 'I':   ILI9341_WRITE_CHARACTER(character_I,color,column,page);break;
            case 'J':   ILI9341_WRITE_CHARACTER(character_J,color,column,page);break;
            case 'K':   ILI9341_WRITE_CHARACTER(character_K,color,column,page);break;
            case 'L':   ILI9341_WRITE_CHARACTER(character_L,color,column,page);break;
            case 'M':   ILI9341_WRITE_CHARACTER(character_M,color,column,page);break;
            case 'N':   ILI9341_WRITE_CHARACTER(character_N,color,column,page);break;
            case 'O':   ILI9341_WRITE_CHARACTER(character_O,color,column,page);break;
            case 'P':   ILI9341_WRITE_CHARACTER(character_P,color,column,page);break;
            case 'Q':   ILI9341_WRITE_CHARACTER(character_K,color,column,page);break;
            case 'R':   ILI9341_WRITE_CHARACTER(character_R,color,column,page);break;
            case 'S':   ILI9341_WRITE_CHARACTER(character_S,color,column,page);break;
            case 'T':   ILI9341_WRITE_CHARACTER(character_T,color,column,page);break;
            case 'U':   ILI9341_WRITE_CHARACTER(character_U,color,column,page);break;
            case 'V':   ILI9341_WRITE_CHARACTER(character_V,color,column,page);break;
            case 'W':   ILI9341_WRITE_CHARACTER(character_W,color,column,page);break;
            case 'X':   ILI9341_WRITE_CHARACTER(character_X,color,column,page);break;
            case 'Y':   ILI9341_WRITE_CHARACTER(character_Y,color,column,page);break;
            case 'Z':   ILI9341_WRITE_CHARACTER(character_Z,color,column,page);break;
            
            case '%':   ILI9341_WRITE_CHARACTER(character_ACHUZIM,color,column,page);break;
            case '+':   ILI9341_WRITE_CHARACTER(character_PLUS,color,column,page);break;
            case '-':   ILI9341_WRITE_CHARACTER(character_MINUS,color,column,page);break;
            case '.':   ILI9341_WRITE_CHARACTER(character_POINT,color,column,page);break;
            case ',':   ILI9341_WRITE_CHARACTER(character_PSIK,color,column,page);break;
            case '=':   ILI9341_WRITE_CHARACTER(character_SHAVE,color,column,page);break;
            case '?':   ILI9341_WRITE_CHARACTER(character_SIMAN_SHEHELA,color,column,page);break;
            case '/':   ILI9341_WRITE_CHARACTER(character_KAV_NATUY,color,column,page);break;
            case '!':   ILI9341_WRITE_CHARACTER(character_SIMAN_KRIHA,color,column,page);break;
            case '(':   ILI9341_WRITE_CHARACTER(character_LEFT_SOGRAIM,color,column,page);break;
            case ')':   ILI9341_WRITE_CHARACTER(character_RIGHT_SOGRAIM,color,column,page);break;
            case '@':   ILI9341_WRITE_CHARACTER(character_SHTRUDEL,color,column,page);break;
            case '#':   ILI9341_WRITE_CHARACTER(character_SULAMIT,color,column,page);break;
            case ':':   ILI9341_WRITE_CHARACTER(character_TWO_POINTS,color,column,page);break;

            case 0x0d:  /*ENTER key*/
                        if(page<300)
                        {
                            page=page+13;//increment page
                            column=10;    //start of column
                        }
                        break;
            case 0x08:  /*DELETE key*/
                        ILI9341_COLUMN_ADDRESS_SET(column,column+10);
                        for(c=page;c<(page+13);c++)
                        {
                            ILI9341_PAGE_ADDRESS_SET(c,c);
                            ILI9341_CS=0;   //Enable
                            ILI9341_D_C=0;  //Command strob
                            SPI_2_MASTER_WRITE_READ_BYTE(0x2c);  //Command
                            ILI9341_D_C=1;  //Data strob
                            for(i=1;i<10;i++)
                            {
                                SPI_2_MASTER_WRITE_READ_BYTE(ILI9341_WHITE>>8);  //Data, high byte
                                SPI_2_MASTER_WRITE_READ_BYTE(ILI9341_WHITE);     //Data, low byte
                            }
                            ILI9341_CS=1;   //Disable
                        }

                        ILI9341_WRITE_CHARACTER(character_W,ILI9341_YELLOW,0,0);
                        ILI9341_WRITE_CHARACTER(character_0,ILI9341_YELLOW,10,0);
                        
                        if(column==20)
                        {
                            if(page>0)
                            {
                                column=200;
                                page=page-13;
                            }
                        }
                        else
                        {
                            column=column-10;
                        }
                        break;
        }

        if(column==220)
        {
            if(page<300)
            {
                page=page+13;//increment page
                column=10;    //start of column
            }
        }
        else
        {
            column=column+10;//increment column
        }
    }
    while(character!='e');
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_SET_BACKLIGHT_BY_PWM(unsigned char duty_cycle)
{
    /*
     * The value is between 0 to 100 (duty_cycle=0 - black screen, duty_cycle=100 - max light)
     * *Using 'output compare 5'!
     */
    PIC32MX795F512L_OUTPUT_COMPARE_2_PWM_SET(duty_cycle);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_HARDWARE_RESET(void)
{
    ILI9341_RESET=0;
    PIC32MX795F512L_TIMER_1_MICROSECONDS(DELAY_MICROSECONDS_10,1);
    ILI9341_RESET=1;
    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_5,1);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_GAMMA_SET(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x26);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x01);    //Data
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_COLUMN_ADDRESS_SET(unsigned int column_start,unsigned int column_end)
{
    /*
     * column (when MADCTL?s B5 = 0):  MIN=0 (0x0000)  MAX=239 (0x00ef) - normal
     * column (when MADCTL?s B5 = 1):  MIN=0 (0x0000)  MAX=319 (0x013f) - 90*
     */
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x2a);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(column_start>>8);  //Data, high byte, SC15-SC8
    SPI_2_MASTER_WRITE_READ_BYTE(column_start);     //Data, low byte,  SC7-SC0
    SPI_2_MASTER_WRITE_READ_BYTE(column_end>>8);    //Data, high byte, EC15-EC8
    SPI_2_MASTER_WRITE_READ_BYTE(column_end);       //Data, low byte,  EC7-EC0
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PAGE_ADDRESS_SET(unsigned int page_start,unsigned int page_end)
{
    /*
     * page (when MADCTL?s B5 = 0):  MIN=0 (0x0000)  MAX=239 (0x013f) - normal
     * page (when MADCTL?s B5 = 1):  MIN=0 (0x0000)  MAX=319 (0x00ef) - 90*
     */
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x2b);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(page_start>>8);  //Data, high byte, SP15-SP8
    SPI_2_MASTER_WRITE_READ_BYTE(page_start);     //Data, low byte,  SP7-SP0
    SPI_2_MASTER_WRITE_READ_BYTE(page_end>>8);    //Data, high byte, EP15-EP8
    SPI_2_MASTER_WRITE_READ_BYTE(page_end);       //Data, low byte,  EP7-EP0
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL(unsigned char *pixel)
{
    unsigned char red_value,green_value,blue_value;
    unsigned int current_pixel;
    unsigned long position;
    unsigned char high_byte,low_byte;

    ILI9341_PAGE_ADDRESS_SET(0,319);    //Start pixel
    ILI9341_COLUMN_ADDRESS_SET(0,239);  //Start pixel

    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x2c);  //Command
    ILI9341_D_C=1;  //Data strob

    /*
     * '70'-every BMP file has at the start 70 info (header) bytes, after this 70 bytes, the data starts
     * '153670'-number of bytes per BMP file (320*240= 76,800 *2(16 bits per one pixel)  =153,600 +70 bytes (header)
     */
    for(position=70;position<153670;)
    {
        low_byte=pixel[position];
        position++;
        high_byte=pixel[position];
        position++;

        SPI_2_MASTER_WRITE_READ_BYTE(high_byte);  //Data, high byte
        SPI_2_MASTER_WRITE_READ_BYTE(low_byte);     //Data, low byte

        /*
        current_pixel=pixel[position];      //Low byte
        position++;
        current_pixel=(pixel[position]<<8); //High byte
        position++;

        red_value   =(current_pixel & 0xf800) >> 11;
        green_value =(current_pixel & 0x07e0) >> 5;
        blue_value  =(current_pixel & 0x001f);

        current_pixel=(red_value << 11) | (green_value << 5) | blue_value;

        SPI_2_MASTER_WRITE_READ_BYTE(current_pixel>>8);  //Data, high byte
        SPI_2_MASTER_WRITE_READ_BYTE(current_pixel);     //Data, low byte
        */
    }
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_INVERT(unsigned char *pixel)
{
    unsigned char red_value,green_value,blue_value;
    unsigned int current_pixel;
    unsigned long position;
    unsigned char high_byte,low_byte;
    
    ILI9341_PAGE_ADDRESS_SET(0,319);    //Start pixel
    ILI9341_COLUMN_ADDRESS_SET(0,239);  //Start pixel

    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x2c);  //Command
    ILI9341_D_C=1;  //Data strob

    /*
     * '70'-every BMP file has at the start 70 info (header) bytes, after this 70 bytes, the data starts
     * '153670'-number of bytes per BMP file (320*240= 76,800 *2(16 bits per one pixel)  =153,600 +70 bytes (header)
     */
    for(position=70;position<153670;)
    {
        low_byte=pixel[position];
        position++;
        high_byte=pixel[position];
        position++;

        SPI_2_MASTER_WRITE_READ_BYTE(low_byte);  //Data, low byte
        SPI_2_MASTER_WRITE_READ_BYTE(high_byte);     //Data, high byte

        /*
        current_pixel=(pixel[position]<<8); //High byte
        position++;
        current_pixel=pixel[position];      //Low byte
        position++;

        red_value   =(current_pixel & 0xf800) >> 11;
        green_value =(current_pixel & 0x07e0) >> 5;
        blue_value  =(current_pixel & 0x001f);

        current_pixel=(red_value << 11) | (green_value << 5) | blue_value;

        SPI_2_MASTER_WRITE_READ_BYTE(current_pixel>>8);  //Data, high byte
        SPI_2_MASTER_WRITE_READ_BYTE(current_pixel);     //Data, low byte
        */
    }
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_MEMORY_WRITE_PICTURE_NORMAL(unsigned char *pixel,unsigned int column_s,unsigned int column_e,unsigned int page_s,unsigned int page_e)
{
    unsigned char red_value,green_value,blue_value;
    unsigned int current_pixel;
    unsigned long position;
    unsigned char high_byte,low_byte;
    unsigned int calculate_distance_page,calculate_distance_column,pixel_count;

    /*
     * '70'-every BMP file has at the start 70 info (header) bytes, after this 70 bytes, the data starts
     */
    position=70;

    calculate_distance_page=page_e-page_s;
    calculate_distance_column=column_e-column_s;
//printf("\rcalculae_distance_page=%d",calculate_distance_page);
//printf("\rcalculae_distance_column=%d",calculate_distance_column);

    /*
     * The column pointer start/end is const, the only value that change (increments), is the page pointer
     */
        ILI9341_COLUMN_ADDRESS_SET(column_s,column_e);  //Start pixel
//printf("\rcolumn_s=%d column_e=%d",column_s,column_e);

    for(calculate_distance_page;calculate_distance_page>0;calculate_distance_page--)
    {
        ILI9341_PAGE_ADDRESS_SET(page_s,page_s);    //Start pixel        
//printf("\rpage_s=%d page_e=%d",page_s);

        ILI9341_CS=0;   //Enable
        ILI9341_D_C=0;  //Command strob
        SPI_2_MASTER_WRITE_READ_BYTE(0x2c);  //Command
        ILI9341_D_C=1;  //Data strob

        for(pixel_count=0;pixel_count<calculate_distance_column;pixel_count++)  //Write the current page
        {
            low_byte=pixel[position];
            position++;
            high_byte=pixel[position];
            position++;

            SPI_2_MASTER_WRITE_READ_BYTE(high_byte);  //Data, high byte
            SPI_2_MASTER_WRITE_READ_BYTE(low_byte);     //Data, low byte
        }

        ILI9341_CS=1;   //Disable

        page_s++;
    }   
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(unsigned int color)
{
    unsigned long pixel;

    ILI9341_PAGE_ADDRESS_SET(0,319);    //Start pixel
    ILI9341_COLUMN_ADDRESS_SET(0,239);  //Start pixel
    
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x2c);  //Command (MEMORY WRITE)
    ILI9341_D_C=1;  //Data strob

    for(pixel=0;pixel<76800;pixel++)    //320*240=76,800 pixels
    {
        SPI_2_MASTER_WRITE_READ_BYTE(color>>8);  //Data, high byte
        SPI_2_MASTER_WRITE_READ_BYTE(color);     //Data, low byte
    }
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_MEMORY_WRITE_DRAW_SQUARE(unsigned int color,unsigned int page_start,unsigned int column_start)
{
    unsigned int pixel,keep_column,keep_page;

    keep_column=column_start;
    keep_page=page_start;

    printf("\rpage_start=%d",page_start);
    printf("\rcolumn_start=%d",column_start);

    ILI9341_PAGE_ADDRESS_SET(page_start,319);    //Start pixel
    ILI9341_COLUMN_ADDRESS_SET(column_start,239);  //Start pixel
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x2c);  //Command (MEMORY WRITE)
    ILI9341_D_C=1;  //Data strob
    for(pixel=0;pixel<50 && column_start<239;pixel++)
    {
        SPI_2_MASTER_WRITE_READ_BYTE(color>>8);  //Data, high byte
        SPI_2_MASTER_WRITE_READ_BYTE(color);     //Data, low byte
        column_start++;
    }
    ILI9341_CS=1;   //Disable
    ////////////////////////////////////////////////////////////////////
    page_start=keep_page+10;
    column_start=keep_column;

    printf("\rpage_start=%d",page_start);
    printf("\rcolumn_start=%d",column_start);
    
    ILI9341_PAGE_ADDRESS_SET(page_start,319);    //Start pixel
    ILI9341_COLUMN_ADDRESS_SET(column_start,239);  //Start pixel
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x2c);  //Command (MEMORY WRITE)
    ILI9341_D_C=1;  //Data strob
    for(pixel=0;pixel<50 && column_start<239;pixel++)
    {
        SPI_2_MASTER_WRITE_READ_BYTE(color>>8);  //Data, high byte
        SPI_2_MASTER_WRITE_READ_BYTE(color);     //Data, low byte
        column_start++;
    }
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VERTICAL SCROLLING MODE***  ///////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * VERTICAL SCROLLING rotate a picture on screen to up/down (like slideshowe)
 * This mode use the 'page pointer' only!
 */
void ILI9341_VERTICAL_SCROLLING_DEFINITION(unsigned int top_fixed_area,unsigned int height_area,unsigned int bottom_fixed_area)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x33);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(top_fixed_area>>8);    //Data, high byte, TFA15-TFA8
    SPI_2_MASTER_WRITE_READ_BYTE(top_fixed_area);       //Data, low byte,  TFA7-TFA0
    SPI_2_MASTER_WRITE_READ_BYTE(height_area>>8);       //Data, high byte, VSA15-VSA8
    SPI_2_MASTER_WRITE_READ_BYTE(height_area);          //Data, low byte,  VSA7-VSA0
    SPI_2_MASTER_WRITE_READ_BYTE(bottom_fixed_area>>8); //Data, high byte, BFA15-BFA8
    SPI_2_MASTER_WRITE_READ_BYTE(bottom_fixed_area);    //Data, low byte,  BFA7-BFA0
    ILI9341_CS=1;   //Disable
}
void ILI9341_VERTICAL_SCROLLING_START_ADDRESS(unsigned int page_address)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x37);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(page_address>>8);    //Data, high byte, VSP15-VSP8
    SPI_2_MASTER_WRITE_READ_BYTE(page_address);       //Data, low byte,  VSP7-VSP0
    ILI9341_CS=1;   //Disable
}
void ILI9341_PICTURE_SLIDESHOWE(unsigned char *pixel)
{
    /*
     * The direction of the rotation defined by 'memory access control' command
     */

    unsigned int page_pointer;
    
    /*
     * Set the scrolling area:
     * top_fixed_area       =0
     * height_area          =320, mean: the whole area (320 pages) use for the scrolling mode
     * bottom_fixed_area    =0
     */
    ILI9341_VERTICAL_SCROLLING_DEFINITION(0,320,0);
    
    ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL(pixel); //The picture to show (320*240 pixels)

    /*
     * Every round in the routin, the 'SCROLLING_START_ADDRESS' increament, and the picture rotate up one page
     */
    for(page_pointer=0;page_pointer<320;page_pointer++)//'320' = 320 pages, so the picture rotate for all screen
    {
        ILI9341_VERTICAL_SCROLLING_START_ADDRESS(page_pointer);
        PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_10,1);    //Delay between steps
    }
}
void ILI9341_PICTURE_SLIDESHOWE_EXIT(void)
{
    ILI9341_DISPLAY_OFF();

    ILI9341_NORMAL_DISPLAY_MODE_ON();
    
    ILI9341_DISPLAY_ON();
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_COLMOD_PIXEL_FORMAT_SET(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x3a);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x55);    //16 bits per pixel
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_MEMORY_ACCESS_CONTROL(unsigned char mode)
{
    /*
     * Use this command to make the lcd 0*, 90* 180*
     */
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x36);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(mode);    //Data, top-left is the start, BGR
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_POWER_CONTROL_A(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xcb);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x39);    //Data, always 0x39
    SPI_2_MASTER_WRITE_READ_BYTE(0x2c);    //Data, always 0x2C
    SPI_2_MASTER_WRITE_READ_BYTE(0x00);    //Data, always 0x00
    SPI_2_MASTER_WRITE_READ_BYTE(0x34);    //Data, Vcore = 1.6V
    SPI_2_MASTER_WRITE_READ_BYTE(0x02);    //Data, DDVDH = 5.6V
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_POWER_CONTROL_B(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xcf);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x00);    //Data, always 0x00
    SPI_2_MASTER_WRITE_READ_BYTE(0x81);    //Data, PCEQ off
    SPI_2_MASTER_WRITE_READ_BYTE(0x30);    //Data, ESD protection
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_DRIVER_TIMING_CONTROL_A(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xe8);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x85);    //Data, non-overlap
    SPI_2_MASTER_WRITE_READ_BYTE(0x01);    //Data, EQ timing
    SPI_2_MASTER_WRITE_READ_BYTE(0x79);    //Data, Pre-charge timing
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_DRIVER_TIMING_CONTROL_B(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xea);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x00);    //Data, Gate driver timing
    SPI_2_MASTER_WRITE_READ_BYTE(0x00);    //Data, always 0x00
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_POWER_ON_SWQUENCE_CONTROL(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xed);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x64);    //Data, soft start
    SPI_2_MASTER_WRITE_READ_BYTE(0x03);    //Data, power on sequence
    SPI_2_MASTER_WRITE_READ_BYTE(0x12);    //Data, power on sequence
    SPI_2_MASTER_WRITE_READ_BYTE(0x81);    //Data, DDVDH enhance on
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_PUMP_RATIO_CONTROL(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xf7);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x20);    //Data, DDVDH=2xVCI
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_POWER_CONTROL_1(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xc0);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x26);    //Data
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_POWER_CONTROL_2(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xc1);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x11);    //Data
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_VCOM_CONTROL_1(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xc5);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x35);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x3e);    //Data
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_VCOM_CONTROL_2(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xc7);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xbe);    //Data
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_FRAME_RATE_CONTROL_NORMAL_MODE(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xb1);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x00);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x01);    //Data
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_FRAME_RATE_CONTROL_IDLE_MODE(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xb2);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x00);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x01);    //Data
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_DISPLAY_FUNCTION_CONTROL(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xb6);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x0a);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0xa2);    //Data
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_ENABLE_3G(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xf2);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x02);    //Data, off
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_POSITIVE_GAMMA_CORRECTION(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xe0);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x1f);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x1b);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x18);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x0b);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x0f);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x09);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x46);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0xb5);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x37);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x0a);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x0c);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x07);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x07);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x05);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x00);    //Data
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD CHECK IF INSERTED***  /////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_NEGATIVE_GAMMA_CORRECTION(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xe0);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x00);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x24);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x27);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x04);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x10);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x06);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x39);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x74);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x48);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x05);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x13);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x38);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x38);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x3a);    //Data
    SPI_2_MASTER_WRITE_READ_BYTE(0x1f);    //Data
    ILI9341_CS=1;   //Disable
}




//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***DISPLAY ON/OFF***  ////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_DISPLAY_OFF(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x28);  //Command, output from Frame Memory is disabled and blank page inserted
    ILI9341_CS=1;   //Disable
}
void ILI9341_DISPLAY_ON(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x29);  //Command, output from the Frame Memory is enabled
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***SLEEP MODE***  ////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * SLEEP mode causes the LCD module to enter the minimum power consumption mode. In this mode e.g. the DC/DC converter is stopped,
 * Internal oscillator is stopped, and panel scanning is stopped.
 */
void ILI9341_SLEEP_OUT(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x11);  //Command
    ILI9341_CS=1;   //Disable

    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_10,12);
}
void ILI9341_ENTER_SLEEP_MODE(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x10);  //Command
    ILI9341_CS=1;   //Disable

    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_5,1);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***IDLE MODE***  /////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * IDLE mode reduce the number of colors, and print only:
 * black, blue, red, magenta, green, cyan, yellow, white.
 */
void ILI9341_IDLE_MODE_OFF(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x38);  //Command
    ILI9341_CS=1;   //Disable
}
void ILI9341_IDLE_MODE_ON(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x39);  //Command
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***DISPLAY INVERSION MODE***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_DISPLAY_INVERSION_CONTROL(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0xb4);  //Command
    ILI9341_D_C=1;  //Data strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x06);    //Data, inversion mode is on for normal_mode and idle_mode
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***DISPLAY INVERSION MODE***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * Every bit is inverted from the frame memory to the display.
 */
void ILI9341_DISPLAY_INVERSION_OFF(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x20);  //Command
    ILI9341_CS=1;   //Disable
}
void ILI9341_DISPLAY_INVERSION_ON(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x21);  //Command
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***DISPLAY INVERSION MODE***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char ILI9341_READ_SELF_DIAGNOSTIC_RESULT(void)
{
    unsigned char command_parameter=0;

    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x0f); //Command
    ILI9341_D_C=1;  //Data strob
    command_parameter=SPI_2_MASTER_WRITE_READ_BYTE(0xff); //Dummy byte to get the parameter
    ILI9341_CS=1;   //Disable

    return command_parameter;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***DISPLAY INVERSION MODE***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_NORMAL_DISPLAY_MODE_ON(void)
{
    ILI9341_CS=0;   //Enable
    ILI9341_D_C=0;  //Command strob
    SPI_2_MASTER_WRITE_READ_BYTE(0x13);  //Command
    ILI9341_CS=1;   //Disable
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***DISPLAY INVERSION MODE***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void microSD_FAT32_action_with_data_SHOW_ON_TFT(signed long long file_size,unsigned long cluster_to_read)
{
    unsigned char stop_flag=0;
    unsigned long sector_number;

    sign_the_bmp_header=1;

    ili9341_pixel_counter=0;//Count bytes (reset)

    switch(ili9341_picture_from_microsd_kind)
    {
        case ILI9341_PICTURE_FULL_SCREEN:
            while(stop_flag==0) //Write to TFT untill 153600 bytes                                                                                              //Read the file
            {
                microSD_temp_address_in_SECTORS=(((cluster_to_read - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)

                for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster && file_size>0;sector_number++)   //Read the cluster
                {
                    stop_flag=microSD_READ_BLOCK_AND_SEND_TO_ILI9341_FULL_SCREEN(microSD_temp_address_in_SECTORS,512);
                    microSD_temp_address_in_SECTORS++;
                    file_size=file_size-512;
                }

                cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_to_read);
            }
            break;

        case ILI9341_PICTURE_NOT_FULL_SCREEN:
            pixel_position=0;   //For place on current column (reset)

            picture_size_bytes=file_size-70;    //Decrease the BMP HEADER

            while(stop_flag==0) //Write to TFT untill the limit number                                                                                            //Read the file
            {
                microSD_temp_address_in_SECTORS=(((cluster_to_read - 2) * microSD_FAT32_Sectors_per_Cluster) + microSD_FAT32_ROOT_and_DATA_Region_start);//First cluster is '2' ('0' and '1' doesn't exist!)

                for(sector_number=0;sector_number<microSD_FAT32_Sectors_per_Cluster && file_size>0;sector_number++)   //Read the cluster
                {
                    stop_flag=microSD_READ_BLOCK_AND_SEND_TO_ILI9341_NOT_FULL_SCREEN(microSD_temp_address_in_SECTORS,512);
                    microSD_temp_address_in_SECTORS++;
                    file_size=file_size-512;
                }

                cluster_to_read=microSD_FAT32_FIND_NEXT_CLUSTER(cluster_to_read);
            }
            break;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD READ BLOCK AND SEND TO VS1003B***  ////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_READ_BLOCK_AND_SEND_TO_ILI9341_FULL_SCREEN(unsigned long address,unsigned long block_len)
{
    /*
     * Command 17 - Read a block
     */
    unsigned char low_byte,high_byte,respons_R1=0xff,stop_flag=0;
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
            if(sign_the_bmp_header==1)//For the first sector on the first cluster only (contain the BMP HEADER)
            {
                sign_the_bmp_header=0;
                
                for(data_byte_number=16;data_byte_number<86;data_byte_number++)   //The data start from place 16! and read dummy all the BMP HEADER (70 bytes)
                {
                    SPI_1_MASTER_WRITE_READ_BYTE(0xff); //Dummy
                }
            }
            else
            {
                /*
                 * If we are on the first sector on first cluster, 'data_byte_number'=86 - where the data starts
                 * If any other sector, start from the first byte:
                 */
                data_byte_number=16;
            }

            for(;data_byte_number<block_len+16;)   //The data start from place 16!
            {
                low_byte=SPI_1_MASTER_WRITE_READ_BYTE(0xff);
                data_byte_number++;
                high_byte=SPI_1_MASTER_WRITE_READ_BYTE(0xff);
                data_byte_number++;

                ili9341_pixel_counter=ili9341_pixel_counter+2;

                if(ili9341_pixel_counter<ILI9341_NUMBER_OF_PIXELS+2)
                {
                    SPI_2_MASTER_WRITE_READ_BYTE(high_byte);    //Data, high byte
                    SPI_2_MASTER_WRITE_READ_BYTE(low_byte);     //Data, low byte
                }
                else
                {
                    stop_flag=1;//To stop write to TFT (reached 153600 bytes)
                }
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

    return stop_flag;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***microSD READ BLOCK AND SEND TO VS1003B***  ////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char microSD_READ_BLOCK_AND_SEND_TO_ILI9341_NOT_FULL_SCREEN(unsigned long address,unsigned long block_len)
{
    /*
     * Command 17 - Read a block
     */
    unsigned char low_byte,high_byte,respons_R1=0xff,stop_flag=0;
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
            if(sign_the_bmp_header==1)//For the first sector on the first cluster only (contain the BMP HEADER)
            {
                sign_the_bmp_header=0;

                for(data_byte_number=16;data_byte_number<86;data_byte_number++)   //The data start from place 16! and read dummy all the BMP HEADER (70 bytes)
                {
                    SPI_1_MASTER_WRITE_READ_BYTE(0xff); //Dummy
                }
            }
            else
            {
                /*
                 * If we are on the first sector on first cluster, 'data_byte_number'=86 - where the data starts
                 * If any other sector, start from the first byte:
                 */
                data_byte_number=16;
            }

            for(;data_byte_number<block_len+16;)   //The data start from place 16!
            {
                low_byte=SPI_1_MASTER_WRITE_READ_BYTE(0xff);
                data_byte_number++;
                high_byte=SPI_1_MASTER_WRITE_READ_BYTE(0xff);
                data_byte_number++;

                ili9341_pixel_counter=ili9341_pixel_counter+2;
//printf("\rili9341_pixel_counter=%lu",ili9341_pixel_counter);
                //if(ili9341_pixel_counter<picture_size_bytes+2)
                if(ili9341_pixel_counter<402)
                {
                    SPI_2_MASTER_WRITE_READ_BYTE(high_byte);    //Data, high byte
                    SPI_2_MASTER_WRITE_READ_BYTE(low_byte);     //Data, low byte
                }
                else
                {
                    stop_flag=1;//To stop write to TFT (reached 153600 bytes)
                }
                
                //if(pixel_position<calculate_column_for_microsd)
                if(pixel_position<10)
                {
                    pixel_position++;   //Increament to the next column, on the same page
                }
                else
                {
                    ILI9341_CS=1;   //Disable

                    page_number_for_microsd++;  //Increament to the next page

                    ILI9341_PAGE_ADDRESS_SET(page_number_for_microsd,page_number_for_microsd);    //Next page

                    ILI9341_CS=0;   //Enable
                    ILI9341_D_C=0;  //Command strob
                    SPI_2_MASTER_WRITE_READ_BYTE(0x2c);  //Command ('MEMORY WRITE' COMMAND)
                    ILI9341_D_C=1;  //Data strob

                    pixel_position=0;   //Reset the counter on column
                }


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

    return stop_flag;
}