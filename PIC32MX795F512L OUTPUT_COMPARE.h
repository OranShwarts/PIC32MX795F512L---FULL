//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                              PIC32MX795F512L   -   OUTPUT COMPARE                                        //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
The OUTPUT COMPARE module is used to generate a single pulse or a series of pulses in response to selected time base events.

!!! PWM CAN BE USED AS DAC !!!

PWM:
---- 
 * PR3      - Set the period (one cycle)
 * OC2R     - Initial duty cycle for first period (during run - READ ONLY!)
 * OC2RS    - Duty cycle (during run)

PWM EXPLAIN:
                                    <-                period              ->
                                    <-    duty cycle     ->
                                    ______________________                   __________
                                   |                      |                 |                      
                            _______|                      |_________________|
                                   0

VOLTAGE WE WISH FOR = vdd / duty cycle = 3.3v / 2   (duty cycle 50%) = 1.65v
VOLTAGE WE WISH FOR = vdd / duty cycle = 3.3v / 10  (duty cycle 10%) = 0.33v

POWER MODES:
-----------
SLEEP MODE - halt-pause.
IDLE MODE  - If SIDL=0 - Continue to operate in Idle mode - OUTPUT COMPARE acts as normal.
	     If SIDL=1 - Halt in Idle mode - OUTPUT COMPARE acts as in SLEEP mode.
*/
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//For one pulse:
#define OUTPUT_COMPARE_MODE_OUTPUT_DRIVEN_HIGH          1   //Whem TMRx=OC2R => LOW to HIGH, one only (half pulse)
#define OUTPUT_COMPARE_MODE_OUTPUT_DRIVEN_LOW           2   //Whem TMRx=OC2R => HIGH to LOW, one only (half pulse)
#define OUTPUT_COMPARE_MODE_SINGLE_OUTPUT_PULSE         4   //Whem TMRx=OC2R => LOW to HIGH + and when TMRx=OC2RS => HIGH to LOW, one only (full pulse)
//For multiply pulses:
#define OUTPUT_COMPARE_MODE_TOGGLE_OUTPUT               3   //Whem TMRx=OC2R =>  once LOW to HIGH and once HIGH to LOW (half pulse)
#define OUTPUT_COMPARE_MODE_CONTINOUS_OUTPUT_PULSES     5   //Whem TMRx=OC2R => LOW to HIGH + and when TMRx=OC2RS => HIGH to LOW (full pulse)
//PWM:
#define OUTPUT_COMPARE_MODE_PWM                         6
#define PWM_FREQENCY            16000                   //hz
#define PWM_DUTY_CYCLE          50                      //%     For initial, the duty cycle can be update with 'PIC32MX795F512L_OUTPUT_COMPARE_2_PWM_SET(...)' function!
/////////////////////////////////////////////////////
//Choose here the mode:
unsigned char output_compare_2_mode=OUTPUT_COMPARE_MODE_PWM;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_OUTPUT_COMPARE_2_INITIAL(void);    //ILI9341 - use output compare 5 +timer 3
void PIC32MX795F512L_OUTPUT_COMPARE_2_PWM_SET(unsigned char duty_cycle);
///////////////
void PIC32MX795F512L_OUTPUT_COMPARE_1_INITIAL(void);    
void PIC32MX795F512L_OUTPUT_COMPARE_1_PWM_SET(unsigned char duty_cycle);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***OUTPUT COMPARE 2 INITIAL***  //////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_OUTPUT_COMPARE_2_INITIAL(void)
{
    if(PIC32MX795F512L_OUTPUTcompareNO2==ENABLE_MODULE)
    {
        unsigned char TIMER3_Prescale_Value=1;  //1:1
        unsigned long PBCLK_SPEED=40000000;
        
        INTDisableInterrupts(); //Disables system wide interrupts

        PIC32MX795F512L_TIMER_3(TIMER_TURN_OFF);
        OC5CONbits.ON=0;    //Disable OUTPUT_COMPARE_2
        //OC2CONbits.SIDL=IDLE_OC_2;    //CPU Idle does not affect OUTPUT_COMPARE_2 operation
        OC5CONbits.OC32=0;  //16-bit timer source
        OC5CONbits.OCTSEL=1;    //Timer3 is the clock source

        if(output_compare_2_mode==OUTPUT_COMPARE_MODE_TOGGLE_OUTPUT)
        {
            OC5CONbits.OCM=OUTPUT_COMPARE_MODE_OUTPUT_DRIVEN_HIGH;//To initial OCx pin to low first
        }

        ////////////////////////////////////////////////////////////////////////////////////////////////
        if(output_compare_2_mode==OUTPUT_COMPARE_MODE_PWM)  //FOR PWM ONLY! output compare 5!!!!
        {            
            //A write to PRy configures the PWM frequency
            PR3 = ( PBCLK_SPEED / (PWM_FREQENCY * TIMER3_Prescale_Value) ) - 1;

            PIC32MX795F512L_OUTPUT_COMPARE_2_PWM_SET(PWM_DUTY_CYCLE);
        }
        ////////////////////////////////////////////////////////////////////////////////////////////////
        
        OC5CONbits.OCM=output_compare_2_mode;

        
        if(output_compare_2_mode!=OUTPUT_COMPARE_MODE_PWM)  //NOT FOR PWM!
        {
            /*CHAGE HERE THE VALUES TO CHANGE THE PULSE:*/      
            OC5R=100;  //This is the value campare to TMR3 - when equal => pulse is made + interrupt! (HIGH)
            OC5RS=60000;  //This is the value campare to TMR3 - when equal => pulse is made + interrupt! - for modes 4 and 5! (LOW)
            PR3=65350; //We want TIMER_3 to increment from 0 to this value over and over, without interrupt!   
        }
        ////////////////////////////////////////////////////////////////////////////////////////////////

        OC5CONbits.ON=1;    //Enable OUTPUT_COMPARE_2
        PIC32MX795F512L_TIMER_3(TIMER_TURN_ON);
   
        /*INTERRUPT ISN'T MUST HERE*/
        //PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_OUTPUT_COMPARE_2,INTERRUPT_ENABLE);

        INTEnableSystemMultiVectoredInt();  //ENABLE multy_vector mode
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***PWM SETTING DURING RUN***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_OUTPUT_COMPARE_2_PWM_SET(unsigned char duty_cycle)
{
    if(PIC32MX795F512L_OUTPUTcompareNO2==ENABLE_MODULE)
    {
        //A write to OCxRS configures the duty cycle
        OC5RS = (PR3 + 1) * ((float)duty_cycle / 100);
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***OUTPUT COMPARE 2 INITIAL***  //////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_OUTPUT_COMPARE_1_INITIAL(void)
{
    if(PIC32MX795F512L_OUTPUTcompareNO2==ENABLE_MODULE)
    {
        unsigned char TIMER2_Prescale_Value=1;  //1:1
        unsigned long PBCLK_SPEED=40000000;

        INTDisableInterrupts(); //Disables system wide interrupts

        PIC32MX795F512L_TIMER_2(TIMER_TURN_OFF);
        OC2CONbits.ON=0;    //Disable OUTPUT_COMPARE_2
        //OC2CONbits.SIDL=IDLE_OC_2;    //CPU Idle does not affect OUTPUT_COMPARE_2 operation
        OC2CONbits.OC32=0;  //16-bit timer source
        OC2CONbits.OCTSEL=1;    //Timer2 is the clock source

        if(output_compare_2_mode==OUTPUT_COMPARE_MODE_TOGGLE_OUTPUT)
        {
            OC2CONbits.OCM=OUTPUT_COMPARE_MODE_OUTPUT_DRIVEN_HIGH;//To initial OCx pin to low first
        }

        ////////////////////////////////////////////////////////////////////////////////////////////////
        if(output_compare_2_mode==OUTPUT_COMPARE_MODE_PWM)  //FOR PWM ONLY! output compare 5!!!!
        {
            //A write to PRy configures the PWM frequency
            PR2 = ( PBCLK_SPEED / (PWM_FREQENCY * TIMER2_Prescale_Value) ) - 1;

            PIC32MX795F512L_OUTPUT_COMPARE_1_PWM_SET(0);    //BUZZER is off
        }
        ////////////////////////////////////////////////////////////////////////////////////////////////

        OC2CONbits.OCM=output_compare_2_mode;


        if(output_compare_2_mode!=OUTPUT_COMPARE_MODE_PWM)  //NOT FOR PWM!
        {
            /*CHAGE HERE THE VALUES TO CHANGE THE PULSE:*/
            OC2R=100;  //This is the value campare to TMR2 - when equal => pulse is made + interrupt! (HIGH)
            OC2RS=60000;  //This is the value campare to TMR2 - when equal => pulse is made + interrupt! - for modes 4 and 5! (LOW)
            PR2=65350; //We want TIMER_2 to increment from 0 to this value over and over, without interrupt!
        }
        ////////////////////////////////////////////////////////////////////////////////////////////////

        OC2CONbits.ON=1;    //Enable OUTPUT_COMPARE_2
        PIC32MX795F512L_TIMER_2(TIMER_TURN_ON);

        /*INTERRUPT ISN'T MUST HERE*/
        //PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_OUTPUT_COMPARE_2,INTERRUPT_ENABLE);

        INTEnableSystemMultiVectoredInt();  //ENABLE multy_vector mode
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***PWM SETTING DURING RUN***  ////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_OUTPUT_COMPARE_1_PWM_SET(unsigned char duty_cycle)
{
    if(PIC32MX795F512L_OUTPUTcompareNO2==ENABLE_MODULE)
    {
        //A write to OCxRS configures the duty cycle
        OC2RS = (PR2 + 1) * ((float)duty_cycle / 100);
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***ISR FUNCTION***  //////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void __ISR(_OUTPUT_COMPARE_2_VECTOR, ipl1)      FOR_OC2(void)               //Output Compare 2
{
    /**********************************************************************************************************/
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PIC32MX795F512L INTERRUPT_INITIAL()' !!!*/
    /**********************************************************************************************************/

    IFS0bits.OC2IF=0;  //reset the flag for this interrupt
}

