//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                   USB DRIVER - INTERRUPTS ISR                                            //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***ISR FUNCTIONS - USB***  ///////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void __ISR(_USB_1_VECTOR, ipl1)                 FOR_USB(void)               //USB Interrupt
{
    /**********************************************************************************************************/
    /*DON'T FORGET TO CHANGE THE 'ipl_' AS THE PRIORITY LEVEL IN THE 'PIC32MX795F512L INTERRUPT_INITIAL()' !!!*/
    /**********************************************************************************************************/    
    IFS1bits.USBIF=0;  //reset the flag for this interrupt

    /////////////////////////
    //  ATTACH USB DEVICE  //
    /////////////////////////
    if(USB_DEVICE_flag==USB_DEVICE_NOT_PLUGGED && U1IRbits.ATTACHIF==1)    //Peripheral attachment was detected by the USB OTG module
    {
        U1IRbits.ATTACHIF=1;    //Clear interrupt
        U1IEbits.ATTACHIE=0;    //ATTACH interrupt disable

        printf("\rDEVICE HAS ATTACH");

        PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_100,1);   //Wait for the device power to stabilize

        /*Check the USB DEVICE speed*/
        if(U1CONbits.SE0==0)    //If no single Ended Zero detected on the USB (there is active on the bus)
        {
            if(U1CONbits.JSTATE==0) //LOW SPEED
            {
                printf("\rDEVICE IS LOW SPEED");
                USB_DEVICE_speed=DEVICE_LOW_SPEED;
                U1ADDRbits.LSPDEN=1;    //Next token command to be executed at low-speed
                U1EP0bits.LSPD=1;       //Direct connection to a low-speed device enabled
            }

            if(U1CONbits.JSTATE==1) //FULL SPEED
            {
                printf("\rDEVICE IS FULL SPEED");
                USB_DEVICE_speed=DEVICE_FULL_SPEED;
                U1ADDRbits.LSPDEN=0;    //Next token command to be executed at full-speed
                U1EP0bits.LSPD=0;       //Direct connection to a low-speed device disabled
            }

            /*Reset the USB DEVICE*/
            U1CONbits.USBRST=1; //USB reset generated
            PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_100,1);
            U1CONbits.USBRST=0; //USB reset terminated

            /*Enable SOF packet generation to keep the connected device from going into Suspend*/
            U1CONbits.SOFEN=1;      //SOF token sent every 1 ms

            PIC32MX795F512L_TIMER_1_MILISECONDS(DELAY_MILISECONDS_10,1);    //Delay for the device to recover from Reset

            /*make here enumaration!!!!*/
            USB_COMMAND_GET_DEVICE_DESCRIPTOR();

            USB_DEVICE_flag=USB_DEVICE_READY;

            U1IRbits.DETACHIF=1;    //Clear interrupt
            U1IEbits.DETACHIE=1;    //DETACH interrupt enabled
        }
    }

    /////////////////////////
    //  DETACH USB DEVICE  //
    /////////////////////////
    if(USB_DEVICE_flag==USB_DEVICE_READY && U1IRbits.DETACHIF==1)    //Peripheral dettachment was detected by the USB OTG module
    {
        U1IRbits.DETACHIF=1;    //Clear interrupt
        U1IEbits.DETACHIE=0;    //DETACH interrupt disable

        printf("\rDEVICE HAS DETACH");

        /*Check the USB bus*/
        if(U1CONbits.SE0==1)    //If single Ended Zero detected on the USB (when both lines are being pulled low - no active on the bus)
        {
            U1CONbits.SOFEN=0;      //SOF token disabled to reduce noise on the bus
            
            USB_DEVICE_flag=USB_DEVICE_NOT_PLUGGED;

            U1IRbits.ATTACHIF=1;    //Clear interrupt
            U1IEbits.ATTACHIE=1;    //ATTACH interrupt enabled
        }
    }

    IFS1bits.USBIF=0;  //reset the flag for this interrupt
}
