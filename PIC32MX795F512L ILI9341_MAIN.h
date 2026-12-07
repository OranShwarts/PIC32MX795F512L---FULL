//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                      ILI9341 DRIVER - MAIN                                               //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define ILI9341_CS      SPI_CS_2    //RB9 pin
#define ILI9341_RESET   P_RE5
#define ILI9341_D_C     P_RE6       //'0' - command, '1' - data
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------***USFULL LIBRARIES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "PIC32MX795F512L ILI9341_VARIABLE.h"
#include "PIC32MX795F512L ILI9341_COMMANDS.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_INITIAL(void); //Initial for use only (as HOST)
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ILI9341_INITIAL(void)
{
    unsigned char command_parameter;
    unsigned int i;
    unsigned int c,p;
    
    INTDisableInterrupts(); //Disables system wide interrupts

    ILI9341_SET_BACKLIGHT_BY_PWM(ILI9341_BACKLIGHT_OFF);

    ILI9341_CS=1;   //Disable
    ILI9341_RESET=1;
    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_1,1);
    ILI9341_RESET=0;
    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_10,1);
    ILI9341_RESET=1;
    PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_10,12);

    ILI9341_DISPLAY_OFF();

    ILI9341_SLEEP_OUT();

    ILI9341_POWER_CONTROL_A();
    ILI9341_POWER_CONTROL_B();
    ILI9341_DRIVER_TIMING_CONTROL_A();
    ILI9341_DRIVER_TIMING_CONTROL_B();
    ILI9341_POWER_ON_SWQUENCE_CONTROL();
    ILI9341_PUMP_RATIO_CONTROL();
    ILI9341_POWER_CONTROL_1();
    ILI9341_POWER_CONTROL_2();
    ILI9341_VCOM_CONTROL_1();
    ILI9341_VCOM_CONTROL_2();
    ILI9341_MEMORY_ACCESS_CONTROL(ILI9341_BL_0_MADCTL_0);
    ILI9341_FRAME_RATE_CONTROL_NORMAL_MODE();
    ILI9341_FRAME_RATE_CONTROL_IDLE_MODE();
    ILI9341_DISPLAY_FUNCTION_CONTROL();
    ILI9341_COLMOD_PIXEL_FORMAT_SET();
    ILI9341_ENABLE_3G();
    ILI9341_GAMMA_SET();
    ILI9341_POSITIVE_GAMMA_CORRECTION();
    ILI9341_NEGATIVE_GAMMA_CORRECTION();
    
    ILI9341_NORMAL_DISPLAY_MODE_ON();

    command_parameter=ILI9341_READ_SELF_DIAGNOSTIC_RESULT();

    if(command_parameter==0xc0)
    {
        ILI9341_DISPLAY_ON();

        ILI9341_IDLE_MODE_OFF();

        ILI9341_DISPLAY_INVERSION_CONTROL();

        ILI9341_SET_BACKLIGHT_BY_PWM(ILI9341_BACKLIGHT_100);

        SPI_2_SPEED=SPI_SPEED_20MhzMAX;
        PIC32MX795F512L_SPI_2_INITIAL();
                    
        printf("\rILI9341 TFT INITIAL COMPLETE");
    }
    else
    {
        printf("\rINITIAL ILI9341 TFT: ERROR");
            //Error!
            CPU_standby_LED=0;
            CPU_operation_LED=0;
            CPU_error_LED=1;
    }
                   
    INTEnableSystemMultiVectoredInt();  //ENABLE multy_vector mode
    ///////////////////////////////////////////////////////////////////////////////////////////

    ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL(pic_test);
    ILI9341_NOTE_PAD(ILI9341_BLACK);

    /*R
    ILI9341_COLUMN_ADDRESS_SET(0,9);
    for(c=0;c<13;c++)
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
    */


    
    /*
    microSD_CHECK_IF_INSERTED();
    
    ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL_FROM_microSD(6);    PIC32MX795F512L_TIMER_1_SECONDS(2);
    ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL_FROM_microSD(7);    PIC32MX795F512L_TIMER_1_SECONDS(2);
    ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL_FROM_microSD(8);    PIC32MX795F512L_TIMER_1_SECONDS(2);
    ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL_FROM_microSD(9);    PIC32MX795F512L_TIMER_1_SECONDS(2);
    ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL_FROM_microSD(10);   PIC32MX795F512L_TIMER_1_SECONDS(2);
    ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL_FROM_microSD(11);   PIC32MX795F512L_TIMER_1_SECONDS(2);
    ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL_FROM_microSD(12);   PIC32MX795F512L_TIMER_1_SECONDS(2);
    ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL_FROM_microSD(13);   PIC32MX795F512L_TIMER_1_SECONDS(2);
    ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL_FROM_microSD(14);   PIC32MX795F512L_TIMER_1_SECONDS(2);


    //NOTPAD with microSD
    ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL_FROM_microSD(15);
    for(i=0;i<280;)
    {
    //printf("\ri=%d",i);

    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,20,30,i);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,30,40,i);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,40,50,i);

    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,50,60,i);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,60,70,i);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,70,80,i);

    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,80,90,i);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,90,100,i);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,100,110,i);

    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,110,120,i);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,120,130,i);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,130,140,i);

    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,140,150,i);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,150,160,i);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,160,170,i);

    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,170,180,i);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,180,190,i);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,190,200,i);

    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,200,210,i);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL_FROM_microSD(16,210,220,i);

    i=i+20;
    }
    */






    

    /*NOTPAD
    ILI9341_MEMORY_WRITE_PICTURE_FULL_SCREEN_NORMAL(pic_test);
    for(i=0;i<280;)
    {
    printf("\ri=%d",i);
    
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,20,30,i,i+20);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,30,40,i,i+20);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,40,50,i,i+20);

    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,50,60,i,i+20);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,60,70,i,i+20);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,70,80,i,i+20);

    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,80,90,i,i+20);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,90,100,i,i+20);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,100,110,i,i+20);

    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,110,120,i,i+20);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,120,130,i,i+20);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,130,140,i,i+20);

    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,140,150,i,i+20);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,150,160,i,i+20);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,160,170,i,i+20);

    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,170,180,i,i+20);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,180,190,i,i+20);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,190,200,i,i+20);

    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,200,210,i,i+20);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(ili9341_arr_number_0,210,220,i,i+20);

    i=i+20;
    }*/
    ////////////////////////////////////////////////////////////////////////////
    
    /*
    for(i=100;i>0;i)
    {
        ILI9341_SET_BACKLIGHT_BY_PWM(i);
        PIC32MX795F512L_TIMER_1_SECONDS(2);
        i=i-10;
    }


    ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_YELLOW);
    ILI9341_NOTE_PAD();
    ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_PINK);
    

    ILI9341_MEMORY_ACCESS_CONTROL(ILI9341_BL_0_MADCTL_0);
    ILI9341_PICTURE_SLIDESHOWE(pic_test);
    ILI9341_PICTURE_SLIDESHOWE_EXIT();
    ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_PINK);
    PIC32MX795F512L_TIMER_1_SECONDS(2);
    ILI9341_MEMORY_ACCESS_CONTROL(ILI9341_BL_1_MADCTL_0);
    ILI9341_PICTURE_SLIDESHOWE(pic_test);
    ILI9341_PICTURE_SLIDESHOWE_EXIT();
    

    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,0,100,20,70);    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,140,240,20,70);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,0,100,100,150);    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,140,240,100,150);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,0,100,180,230);    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,140,240,180,230);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,0,100,260,310);    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,140,240,260,310);
    

    ILI9341_MEMORY_ACCESS_CONTROL(ILI9341_MADCTL_0);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,20,40,20,40);ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,200,220,20,40);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,20,40,70,90);ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,200,220,70,90);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,20,40,120,140);ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,200,220,120,140);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,20,40,170,190);ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test,200,220,170,190);
    */
    /*
ILI9341_BACKLIGHT_CONTROL_2(0);//lowest brightness
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test);
    PIC32MX795F512L_TIMER_1_SECONDS(2);
ILI9341_BACKLIGHT_CONTROL_2(30);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test);
    PIC32MX795F512L_TIMER_1_SECONDS(2);
ILI9341_BACKLIGHT_CONTROL_2(60);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test);
    PIC32MX795F512L_TIMER_1_SECONDS(2);
ILI9341_BACKLIGHT_CONTROL_2(90);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test);
    PIC32MX795F512L_TIMER_1_SECONDS(2);
ILI9341_BACKLIGHT_CONTROL_2(120);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test);
    PIC32MX795F512L_TIMER_1_SECONDS(2);
ILI9341_BACKLIGHT_CONTROL_2(150);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test);
    PIC32MX795F512L_TIMER_1_SECONDS(2);
ILI9341_BACKLIGHT_CONTROL_2(180);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test);
    PIC32MX795F512L_TIMER_1_SECONDS(2);
ILI9341_BACKLIGHT_CONTROL_2(210);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test);
    PIC32MX795F512L_TIMER_1_SECONDS(2);
ILI9341_BACKLIGHT_CONTROL_2(240);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test);
    PIC32MX795F512L_TIMER_1_SECONDS(2);
ILI9341_BACKLIGHT_CONTROL_2(255);//highest brightness
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test);
    PIC32MX795F512L_TIMER_1_SECONDS(2);
*/
    /*
    ILI9341_GAMMA_SET(ILI9341_GAMMA_CURVE_1);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test);
    PIC32MX795F512L_TIMER_1_SECONDS(2);
    ILI9341_GAMMA_SET(ILI9341_GAMMA_CURVE_2);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test);
    PIC32MX795F512L_TIMER_1_SECONDS(2);
    ILI9341_GAMMA_SET(ILI9341_GAMMA_CURVE_3);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test);
    PIC32MX795F512L_TIMER_1_SECONDS(2);
    ILI9341_GAMMA_SET(ILI9341_GAMMA_CURVE_4);
    ILI9341_MEMORY_WRITE_PICTURE_NORMAL(pic_test);
    PIC32MX795F512L_TIMER_1_SECONDS(2);
    */
    //ILI9341_MEMORY_WRITE_PICTURE_INVERT(pic_test);


    //ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(0xe4e8);

/*
    ILI9341_command_READ_DISPLAY_ID_INFO;
    printf("\r%x",command_parameter);
    ILI9341_command_READ_DISPLAY_POWER_MODE;
    printf("\r%x",command_parameter);   //0x9c (Display is On, Display Normal Mode On, Sleep Out Mode, Booster On and working OK)
    ILI9341_command_READ_DISPLAY_STATUS;
    printf("\r%x",command_parameter);
    ILI9341_command_READ_DISPLAY_MADCTL;
    printf("\r%x",command_parameter);
    ILI9341_command_READ_DISPLAY_PIXEL_FORMAT;
    printf("\r%x",command_parameter);
    ILI9341_command_READ_DISPLAY_SELF_DIAGNOSTIC_RESULT;
    printf("\r%x",command_parameter);   //0xc0 is good

    ILI9341_WRITE_DISPLAY_BRIGHTNESS(0x30);
    ILI9341_command_READ_DISPLAY_BRIGHTNESS;
    printf("\r%x",command_parameter);


    //for(i=0;i<99;i++)
    //{
    //    lcd[i]=ILI9341_WHITE;
    //}

    //ILI9341_MEMORY_WRITE_PICTURE(lcd);


    /////////////////////////////////////////////

ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_PINK);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_GREENYELLOW);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_ORANGE);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_WHITE);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_YELLOW);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_MAGENTA);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_RED);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_CYAN);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_GREEN);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_BLUE);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_DARKGREY );
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_LIGHTGREY );
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_OLIVE);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_PURPLE);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_MAROON);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_DARKCYAN);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_DARKGREEN);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_NAVY);
ILI9341_MEMORY_WRITE_FILL_ONE_COLOR(ILI9341_BLACK);

ILI9341_MEMORY_WRITE_DRAW_SQUARE(ILI9341_YELLOW,20,20);
*/



    /*
#define ILI9341_command_READ_DISPLAY_ID_INFO                {ILI9341_READ_COMMAND(0x04,ILI9341_READ_3_PARAMETERS);}
#define ILI9341_command_READ_DISPLAY_STATUS                 {ILI9341_READ_COMMAND(0x09,ILI9341_READ_4_PARAMETERS);}
#define ILI9341_command_READ_DISPLAY_POWER_MODE             {ILI9341_READ_COMMAND(0x0a,ILI9341_READ_1_PARAMETERS);}
#define ILI9341_command_READ_DISPLAY_MADCTL                 [ILI9341_READ_COMMAND(0x0b,ILI9341_READ_1_PARAMETERS);}
#define ILI9341_command_READ_DISPLAY_PIXEL_FORMAT           {ILI9341_READ_COMMAND(0x0c,ILI9341_READ_1_PARAMETERS);}
#define ILI9341_command_READ_DISPLAY_IMAGE_FORMAT           {ILI9341_READ_COMMAND(0x0d,ILI9341_READ_1_PARAMETERS);}
#define ILI9341_command_READ_DISPLAY_SIGNAL_MODE            {ILI9341_READ_COMMAND(0x0e,ILI9341_READ_1_PARAMETERS);}
#define ILI9341_command_READ_DISPLAY_SELF_DIAGNOSTIC_RESULT {ILI9341_READ_COMMAND(0x0f,ILI9341_READ_1_PARAMETERS);}
#define ILI9341_command_READ_DISPLAY_BRIGHTNESS             {ILI9341_READ_COMMAND(0x52,ILI9341_READ_1_PARAMETERS);}
#define ILI9341_command_READ_CTRL_DISPLAY                   {ILI9341_READ_COMMAND(0x54,ILI9341_READ_1_PARAMETERS);}
    */
}