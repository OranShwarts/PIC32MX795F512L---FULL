//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                              PIC32MX795F512L   -   TIMER_1                                               //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define DELAY_MICROSECONDS_1    1
#define DELAY_MICROSECONDS_5    2
#define DELAY_MICROSECONDS_10   3
#define DELAY_MICROSECONDS_50   4
#define DELAY_MICROSECONDS_100  5
#define DELAY_MICROSECONDS_200  6
#define DELAY_MICROSECONDS_300  7
#define DELAY_MICROSECONDS_500  8
/////////////////////////////////
#define DELAY_MILISECONDS_1     1
#define DELAY_MILISECONDS_3     2
#define DELAY_MILISECONDS_5     3
#define DELAY_MILISECONDS_10    4
#define DELAY_MILISECONDS_30    5
#define DELAY_MILISECONDS_50    6
#define DELAY_MILISECONDS_100   7
#define DELAY_MILISECONDS_200   8
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_TIMER_1_MICROSECONDS(unsigned char delay_const,unsigned long delay_rounds);
void PIC32MX795F512L_TIMER_1_MILISECONDS(unsigned char delay_const,unsigned long delay_rounds);
void PIC32MX795F512L_TIMER_1_SECONDS(unsigned long delay_rounds);       
void PIC32MX795F512L_TIMER_1_MINUTES(unsigned long delay_rounds);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MICROSECONDS***  /////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_TIMER_1_MICROSECONDS(unsigned char delay_const,unsigned long delay_rounds)
{
    /*
     * Using PBCLK only!!!
     */

    //if(PIC32MX795F512L_TIMERno1==ENABLE_MODULE)
    //{
    //    INTDisableInterrupts(); //Disables system wide interrupts
        
        T1CONbits.ON=0; //Disable TIMER_1

        //T1CONbits.SIDL=IDLE_TIMER_1;    //CPU Idle does not affect CN operation

        T1CONbits.TGATE=0;  //Not using

        //CLOCK:
        T1CONbits.TCS=0;    //Enable internal clock source - PBCLK
        T1CONbits.TSYNC=0;  //Ignor!
        T1CONbits.TWDIS=0;  //Ignor!

        TMR1=0; //Reset

        switch(delay_const)
        {
            //DELAY_MICROSECONDS_1
            case 1: T1CONbits.TCKPS=0x00;   //1:1 prescale value
                    PR1=80;                 //Value to load to TIMER_1
                    break;
            //DELAY_MICROSECONDS_5
            case 2: T1CONbits.TCKPS=0x00;   //1:1 prescale value
                    PR1=400;                //Value to load to TIMER_1
                    break;
            //DELAY_MICROSECONDS_10
            case 3: T1CONbits.TCKPS=0x00;   //1:1 prescale value
                    PR1=800;                //Value to load to TIMER_1
                    break;
            //DELAY_MICROSECONDS_50
            case 4: T1CONbits.TCKPS=0x00;   //1:1 prescale value
                    PR1=4000;              //Value to load to TIMER_1
                    break;
             //DELAY_MICROSECONDS_100
            case 5: T1CONbits.TCKPS=0x00;   //1:1 prescale value
                    PR1=8000;              //Value to load to TIMER_1
                    break;
            //DELAY_MICROSECONDS_200
            case 6: T1CONbits.TCKPS=0x00;   //1:1 prescale value
                    PR1=16000;              //Value to load to TIMER_1
                    break;
            //DELAY_MICROSECONDS_300
            case 7: T1CONbits.TCKPS=0x00;   //1:1 prescale value
                    PR1=24000;              //Value to load to TIMER_1
                    break;
            //DELAY_MICROSECONDS_500
            case 8: T1CONbits.TCKPS=0x00;   //1:1 prescale value
                    PR1=40000;              //Value to load to TIMER_1
                    break;
        }

     //   PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_TIMER_1,INTERRUPT_ENABLE);

        T1CONbits.ON=1; //Enable TIMER_1

        for(;delay_rounds>0;delay_rounds--)
        {
            while(IFS0bits.T1IF==0);
            IFS0bits.T1IF=0;
        }

    //    PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_TIMER_1,INTERRUPT_DISABLE);

        T1CONbits.ON=0; //Disable TIMER_1

     //   INTEnableSystemMultiVectoredInt();  //ENABLE multy_vector mode
    }
//}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MILISECONDS***  //////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_TIMER_1_MILISECONDS(unsigned char delay_const,unsigned long delay_rounds)
{
    /*
     * Using PBCLK only!!!
     */

   // if(PIC32MX795F512L_TIMERno1==ENABLE_MODULE)
   // {
   //     INTDisableInterrupts(); //Disables system wide interrupts

        T1CONbits.ON=0; //Disable TIMER_1

        //T1CONbits.SIDL=IDLE_TIMER_1;    //CPU Idle does not affect CN operation

        T1CONbits.TGATE=0;  //Not using

        //CLOCK:
        T1CONbits.TCS=0;    //Enable internal clock source - PBCLK
        T1CONbits.TSYNC=0;  //Ignor!
        T1CONbits.TWDIS=0;  //Ignor!

        TMR1=0; //Reset

        switch(delay_const)
        {
            //DELAY_MILISECONDS_1
            case 1: T1CONbits.TCKPS=0x01;   //1:8 prescale value
                    PR1=10000;              //Value to load to TIMER_1
                    break;
            //DELAY_MILISECONDS_3
            case 2: T1CONbits.TCKPS=0x01;   //1:8 prescale value
                    PR1=30000;              //Value to load to TIMER_1
                    break;
            //DELAY_MILISECONDS_5
            case 3: T1CONbits.TCKPS=0x01;   //1:8 prescale value
                    PR1=50000;              //Value to load to TIMER_1
                    break;
            //DELAY_MILISECONDS_10
            case 4: T1CONbits.TCKPS=0x02;   //1:64 prescale value
                    PR1=12500;              //Value to load to TIMER_1
                    break;
             //DELAY_MILISECONDS_30
            case 5: T1CONbits.TCKPS=0x02;   //1:64 prescale value
                    PR1=37500;              //Value to load to TIMER_1
                    break;
            //DELAY_MILISECONDS_50
            case 6: T1CONbits.TCKPS=0x02;   //1:64 prescale value
                    PR1=62500;              //Value to load to TIMER_1
                    break;
            //DELAY_MILISECONDS_100
            case 7: T1CONbits.TCKPS=0x03;   //1:256 prescale value
                    PR1=31250;              //Value to load to TIMER_1
                    break;
            //DELAY_MILISECONDS_200
            case 8: T1CONbits.TCKPS=0x03;   //1:256 prescale value
                    PR1=62500;              //Value to load to TIMER_1
                    break; 
        }
        
     //   PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_TIMER_1,INTERRUPT_ENABLE);

        T1CONbits.ON=1; //Enable TIMER_1

        for(;delay_rounds>0;delay_rounds--)
        {
            while(IFS0bits.T1IF==0);
            IFS0bits.T1IF=0;
        }

     //   PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_TIMER_1,INTERRUPT_DISABLE);

        T1CONbits.ON=0; //Disable TIMER_1

      //  INTEnableSystemMultiVectoredInt();  //ENABLE multy_vector mode
    }
//}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY SECONDS***  //////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_TIMER_1_SECONDS(unsigned long delay_rounds)
{
    /*
     * Sosc MUST ENABLE!!!
     */

  //  if(PIC32MX795F512L_TIMERno1==ENABLE_MODULE)
  //  {
  //     INTDisableInterrupts(); //Disables system wide interrupts

        T1CONbits.ON=0; //Disable TIMER_1

        //T1CONbits.SIDL=IDLE_TIMER_1;    //CPU Idle does not affect CN operation

        T1CONbits.TGATE=0;  //Not using

        //CLOCK:
        T1CONbits.TCS=1;    //Enable external clock source
        T1CONbits.TSYNC=0;  //Disable clock synchronization
        T1CONbits.TWDIS=0;  //Legacy Asynchronous Timer functionality - write to TIMER_1 when it's safe - not in progress

        T1CONbits.TCKPS=0x00;       //1:1 prescale value ONLY!
        while(T1CONbits.TWIP==1);   //Not Safe - operations should wait    - TIMER_1 in progress
        TMR1=0; //Reset
        PR1=32768;//Value to load to TIMER_1
                
    //    PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_TIMER_1,INTERRUPT_ENABLE);

        T1CONbits.ON=1; //Enable TIMER_1

        for(;delay_rounds>0;delay_rounds--)
        {
            while(IFS0bits.T1IF==0);
            IFS0bits.T1IF=0;
        }
        
   //     PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_TIMER_1,INTERRUPT_DISABLE);

        T1CONbits.ON=0; //Disable TIMER_1

   //     INTEnableSystemMultiVectoredInt();  //ENABLE multy_vector mode
    }
//}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE HOW MANY MINUTES***  //////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_TIMER_1_MINUTES(unsigned long delay_rounds)
{
    /*
     * Sosc MUST ENABLE!!!
     */

    unsigned char one_minute;

 //   if(PIC32MX795F512L_TIMERno1==ENABLE_MODULE)
 //   {
 //       INTDisableInterrupts(); //Disables system wide interrupts

        T1CONbits.ON=0; //Disable TIMER_1

        //T1CONbits.SIDL=IDLE_TIMER_1;    //CPU Idle does not affect CN operation

        T1CONbits.TGATE=0;  //Not using

        //CLOCK:
        T1CONbits.TCS=1;    //Enable external clock source
        T1CONbits.TSYNC=0;  //Disable clock synchronization
        T1CONbits.TWDIS=0;  //Legacy Asynchronous Timer functionality - write to TIMER_1 when it's safe - not in progress

        T1CONbits.TCKPS=0x00;       //1:1 prescale value ONLY!
        while(T1CONbits.TWIP==1);   //Not Safe - operations should wait    - TIMER_1 in progress
        TMR1=0; //Reset
        PR1=32768;//Value to load to TIMER_1

 //       PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_TIMER_1,INTERRUPT_ENABLE);

        T1CONbits.ON=1; //Enable TIMER_1

        for(;delay_rounds>0;delay_rounds--)
        {
            for(one_minute=60;one_minute>0;one_minute--)
            {
                while(IFS0bits.T1IF==0);
                IFS0bits.T1IF=0;
            }
        }

  //      PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_TIMER_1,INTERRUPT_DISABLE);

        T1CONbits.ON=0; //Disable TIMER_1

 //       INTEnableSystemMultiVectoredInt();  //ENABLE multy_vector mode
    }
//}