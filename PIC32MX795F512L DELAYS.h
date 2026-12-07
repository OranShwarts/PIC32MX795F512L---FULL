//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                              PIC32MX795F512L   -   DELAYS                                                //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
 * We are NOT using any TIMER for this delays!
 *
 * For 80Mhz ONLY!!!
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned long delay_count;

//MICROSECONDS
#define DELAY_1usec     for(delay_count=0;  delay_count<2;          delay_count++){}
#define DELAY_3usec     for(delay_count=0;  delay_count<6;          delay_count++){}
#define DELAY_5usec     for(delay_count=0;  delay_count<10;         delay_count++){}
#define DELAY_10usec    for(delay_count=0;  delay_count<20;         delay_count++){}
#define DELAY_30usec    for(delay_count=0;  delay_count<60;         delay_count++){}
#define DELAY_50usec    for(delay_count=0;  delay_count<100;        delay_count++){}
#define DELAY_100usec   for(delay_count=0;  delay_count<200;        delay_count++){}
#define DELAY_200usec   for(delay_count=0;  delay_count<400;        delay_count++){}
#define DELAY_300usec   for(delay_count=0;  delay_count<600;        delay_count++){}
#define DELAY_500usec   for(delay_count=0;  delay_count<1000;       delay_count++){}
//MILISECONDS
#define DELAY_1msec     for(delay_count=0;  delay_count<4000;       delay_count++){}
#define DELAY_3msec     for(delay_count=0;  delay_count<12000;      delay_count++){}
#define DELAY_5msec     for(delay_count=0;  delay_count<20000;      delay_count++){}
#define DELAY_10msec    for(delay_count=0;  delay_count<40000;      delay_count++){}
#define DELAY_30msec    for(delay_count=0;  delay_count<120000;     delay_count++){}
#define DELAY_50msec    for(delay_count=0;  delay_count<200000;     delay_count++){}
#define DELAY_100msec   for(delay_count=0;  delay_count<400000;     delay_count++){}
#define DELAY_200msec   for(delay_count=0;  delay_count<800000;     delay_count++){}
#define DELAY_300msec   for(delay_count=0;  delay_count<1200000;    delay_count++){}
#define DELAY_500msec   for(delay_count=0;  delay_count<2000000;    delay_count++){}
//SECONDS
#define DELAY_1sec      for(delay_count=0;  delay_count<3000000;    delay_count++){}
#define DELAY_2sec      for(delay_count=0;  delay_count<6000000;    delay_count++){}
#define DELAY_3sec      for(delay_count=0;  delay_count<9000000;    delay_count++){}
#define DELAY_5sec      for(delay_count=0;  delay_count<15000000;   delay_count++){}
#define DELAY_10sec     for(delay_count=0;  delay_count<30000000;   delay_count++){}
//MINUTES
#define DELAY_1min      for(delay_count=0;  delay_count<180000000;  delay_count++){}
#define DELAY_2min      for(delay_count=0;  delay_count<360000000;  delay_count++){}
#define DELAY_3min      for(delay_count=0;  delay_count<540000000;  delay_count++){}
#define DELAY_5min      for(delay_count=0;  delay_count<900000000;  delay_count++){}
#define DELAY_10min     for(delay_count=0;  delay_count<1800000000; delay_count++){}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_DELAY_MICROSECONDS(unsigned long delay_rounds);
void PIC32MX795F512L_DELAY_MILISECONDS(unsigned long delay_rounds);
void PIC32MX795F512L_DELAY_SECONDS(unsigned long delay_rounds);
void PIC32MX795F512L_DELAY_MINUTES(unsigned long delay_rounds);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***USER DEFINE THE DELAY'S TIME***  //////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC32MX795F512L_DELAY_MICROSECONDS(unsigned long delay_rounds)
{
    for(;delay_rounds>0;delay_rounds--)
    {
        DELAY_1usec;
    }
}
//////////////////////////////////////////////////////////////
void PIC32MX795F512L_DELAY_MILISECONDS(unsigned long delay_rounds)
{
    for(;delay_rounds>0;delay_rounds--)
    {
        DELAY_1msec;
    }
}
//////////////////////////////////////////////////////////////
void PIC32MX795F512L_DELAY_SECONDS(unsigned long delay_rounds)
{
    for(;delay_rounds>0;delay_rounds--)
    {
        DELAY_1sec;
    }
}
//////////////////////////////////////////////////////////////
void PIC32MX795F512L_DELAY_MINUTES(unsigned long delay_rounds)
{
    for(;delay_rounds>0;delay_rounds--)
    {
        DELAY_1min;
    }
}