//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                      USB DRIVER - COMMANDS                                               //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void USB_COMMAND_GET_DEVICE_DESCRIPTOR(void); 
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void USB_COMMAND_GET_DEVICE_DESCRIPTOR(void)
{
    /*
     * GET DEVICE DESCRIPTOR:
     * 1) SETUP stage:
     *    A) TOKEN packet    : PID(SETUP)+address('0')+endpont('0')
     *    B) DATA packet     : PID(DATA0)+data(8 command bytes)
     *    C) HANDSHAKE packet: PID(??? - from device)
     * 2) DATA stage:
     *    A) TOKEN packet    : PID(IN)+address('0')+endpont('0')
     *    B) DATA packet     : PID(DATA1)+data(the command data from device, bytes: 0-7)
     *    C) HANDSHAKE packet: made by HARDWARE
     *    A) TOKEN packet    : PID(IN)+address('0')+endpont('0')
     *    B) DATA packet     : PID(DATA0)+data(the command data from device, bytes: 8-15)
     *    C) HANDSHAKE packet: made by HARDWARE
     *    A) TOKEN packet    : PID(IN)+address('0')+endpont('0')
     *    B) DATA packet     : PID(DATA1)+data(the command data from device, bytes: 16-17)
     *    C) HANDSHAKE packet: made by HARDWARE
     * 3) STATUS stage:
     *    A) TOKEN packet    : PID(OUT)+address('0')+endpont('0')
     *    B) DATA packet     : PID(DATA0)+data('0')
     *    C) HANDSHAKE packet: PID(??? - from device)
     */

    unsigned char times_to_retry_transaction=3,status_PID,status_DATA_0_1,status_UOWN;
    unsigned int status_BYTE_COUNT;
    unsigned long keep_BD;

    /*SETUP stage*/
    printf("\rUSB COMMAND: GET DEVICE DESCRIPTOR");
    printf("\rsetup stage");
    
    U1SOF=USB_PACKET_SIZE_64_BYTES;      //Init the packet size on each frame

    /*Reset the BD's control of endpoint_0*/
    BD_address_pointer=BD_RX_DATA0_CONTROL;
    *BD_address_pointer=0x00000000;
    BD_address_pointer=BD_RX_DATA1_CONTROL;
    *BD_address_pointer=0x00000000;
    BD_address_pointer=BD_TX_DATA0_CONTROL;
    *BD_address_pointer=0x00000000;
    BD_address_pointer=BD_TX_DATA1_CONTROL;
    *BD_address_pointer=0x00000000;

    do
    {
        /*Set the apropirate BD - CONTROL*/
        BD_address_pointer=BD_TX_DATA0_CONTROL;
        *BD_address_pointer=0x00080080; //UOWN='1' - hardware own the BD, BYTE_COUNT=8

        /*Set the apropirate BD - POINTER*/
        BD_address_pointer=BD_TX_DATA0_POINTER;
        *BD_address_pointer=((DWORD)KVA_TO_PA(&TX_DATA0)); //'(DWORD)KVA_TO_PA' meant: convert virtual address to physical address

        /*Set the data buffer with 8 bytes command*/
        TX_DATA0[0]=0x80;   //bmRequestType - host to device
        TX_DATA0[1]=0x06;   //bRequest - get device descriptor
        TX_DATA0[2]=0x00;   //wValue (low) - descriptor index
        TX_DATA0[3]=0x01;   //wValue (high) - descriptor type: device
        TX_DATA0[4]=0x00;   //wIndex (low)
        TX_DATA0[5]=0x00;   //wIndex (high)
        TX_DATA0[6]=0x12;   //wLength (low) - 18 bytes to return in DATA stage (12h)
        TX_DATA0[7]=0x00;   //wLength (high)
            
        while(U1CONbits.TOKBUSY==1);    //Wait for Token being executed to finish

        U1ADDRbits.DEVADDR=0;   //Device address before enumeration is '0'
    
        U1TOKbits.EP=0; //Endpoint_0

        U1TOKbits.PID=PID_SETUP;    //transaction atart!

        while(U1IRbits.TRNIF==0);   //Wait to transaction complete

        /*After transaction completed, check the U1STAT*/
        if(U1STATbits.ENDPT==0 && U1STATbits.DIR==1 && U1STATbits.PPBI==0)  //If endpoint_0, TX and DATA0
        {
            /*Check the BD CONTROL - status*/
            BD_address_pointer=BD_TX_DATA0_CONTROL;
            printf("\rBD CONTROL (status) = %x",*BD_address_pointer);
            keep_BD=*BD_address_pointer;    //Keep the BD status
            keep_BD=(keep_BD & 0x0000003c)>>2;   //Delete all except PID, than move to bit0
            status_PID=keep_BD;
            keep_BD=*BD_address_pointer;    //Keep the BD status
            keep_BD=(keep_BD & 0x00000040)>>6;   //Delete all except DATA0/1, than move to bit0
            status_DATA_0_1=keep_BD;
            keep_BD=*BD_address_pointer;    //Keep the BD status
            keep_BD=(keep_BD & 0x00000080)>>7;   //Delete all except UOWN, than move to bit0
            status_UOWN=keep_BD;
            keep_BD=*BD_address_pointer;    //Keep the BD status
            keep_BD=(keep_BD & 0x03ff0000)>>16;   //Delete all except BYTE COUNT, than move to bit0
            status_BYTE_COUNT=keep_BD;

            printf("\rPID        = %x",status_PID);
            printf("\rDATA0/1    = %d",status_DATA_0_1);
            printf("\rUOWN       = %d",status_UOWN);
            printf("\rBYTE COUNT = %d",status_BYTE_COUNT);

            if(status_BYTE_COUNT==8 && status_UOWN==0 && status_DATA_0_1==0)
            {
                switch(status_PID)
                {
                    case PID_ACK:           times_to_retry_transaction=0;   USB_DEVICE_flag=USB_DEVICE_READY;   break;
                    case PID_NACK:          times_to_retry_transaction--;                                       break;
                    case PID_STALL:         PIC32MX795F512L_TIMER_1_SECONDS(1); times_to_retry_transaction--;   break;
                    case PID_BUS_TIME_OUT:  times_to_retry_transaction--;                                       break;
                    case PID_DATA_ERROR:    times_to_retry_transaction--;                                       break;
                }
            }
        }
    }
    while(times_to_retry_transaction>0);

    /*DATA stage*/
    if(USB_DEVICE_flag=USB_DEVICE_READY)
    {
        U1IRbits.TRNIF=1;    //Clear interrupt
        printf("\rdata stage");

        times_to_retry_transaction=3;

        U1SOF=USB_PACKET_SIZE_64_BYTES;      //Init the packet size on each frame

        /*Reset the BD's control of endpoint_0*/
        BD_address_pointer=BD_RX_DATA0_CONTROL;
        *BD_address_pointer=0x00000000;
        BD_address_pointer=BD_RX_DATA1_CONTROL;
        *BD_address_pointer=0x00000000;
        BD_address_pointer=BD_TX_DATA0_CONTROL;
        *BD_address_pointer=0x00000000;
        BD_address_pointer=BD_TX_DATA1_CONTROL;
        *BD_address_pointer=0x00000000;

        do
        {
            /*Set the apropirate BD - CONTROL*/
            BD_address_pointer=BD_RX_DATA1_CONTROL;
            *BD_address_pointer=0x001200c8; //UOWN='1' - hardware own the BD, BYTE_COUNT=8 (LOW SPEED)

            /*Set the apropirate BD - POINTER*/
            BD_address_pointer=BD_RX_DATA1_POINTER;
            *BD_address_pointer=((DWORD)KVA_TO_PA(&RX_DATA1)); //'(DWORD)KVA_TO_PA' meant: convert virtual address to physical address

            while(U1CONbits.TOKBUSY==1);    //Wait for Token being executed to finish

            U1ADDRbits.DEVADDR=0;   //Device address before enumeration is '0'

            U1TOKbits.EP=0; //Endpoint_0

            U1TOKbits.PID=PID_IN;    //transaction atart!
printf("\rGOOD");
            while(U1IRbits.TRNIF==0)
            {
                //printf("\rU1PWRC=%x",U1PWRC);   PIC32MX795F512L_TIMER_1_SECONDS(1);
                //printf("\rU1IR=%x",U1IR);       PIC32MX795F512L_TIMER_1_SECONDS(1);
                //printf("\rU1EIR=%x",U1EIR);     PIC32MX795F512L_TIMER_1_SECONDS(1);
                //printf("\rU1CON=%x",U1CON);     PIC32MX795F512L_TIMER_1_SECONDS(1);
            }
               //Wait to transaction complete

            /*After transaction completed, check the U1STAT*/
            if(U1STATbits.ENDPT==0 && U1STATbits.DIR==0 && U1STATbits.PPBI==1)  //If endpoint_0, RX and DATA1
            {
                /*Check the BD CONTROL - status*/
                BD_address_pointer=BD_RX_DATA1_CONTROL;
                printf("\rBD CONTROL (status) = %x",*BD_address_pointer);
                keep_BD=*BD_address_pointer;    //Keep the BD status
                keep_BD=(keep_BD & 0x0000003c)>>2;   //Delete all except PID, than move to bit0
                status_PID=keep_BD;
                keep_BD=*BD_address_pointer;    //Keep the BD status
                keep_BD=(keep_BD & 0x00000040)>>6;   //Delete all except DATA0/1, than move to bit0
                status_DATA_0_1=keep_BD;
                keep_BD=*BD_address_pointer;    //Keep the BD status
                keep_BD=(keep_BD & 0x00000080)>>7;   //Delete all except UOWN, than move to bit0
                status_UOWN=keep_BD;
                keep_BD=*BD_address_pointer;    //Keep the BD status
                keep_BD=(keep_BD & 0x03ff0000)>>16;   //Delete all except BYTE COUNT, than move to bit0
                status_BYTE_COUNT=keep_BD;

                printf("\rPID        = %x",status_PID);
                printf("\rDATA0/1    = %d",status_DATA_0_1);
                printf("\rUOWN       = %d",status_UOWN);
                printf("\rBYTE COUNT = %d",status_BYTE_COUNT);

                if(status_BYTE_COUNT==8 && status_UOWN==0 && status_DATA_0_1==1)
                {
                    switch(status_PID)
                    {
                        case PID_ACK:           times_to_retry_transaction=0;   USB_DEVICE_flag=USB_DEVICE_READY;   break;
                        case PID_NACK:          times_to_retry_transaction--;                                       break;
                        case PID_STALL:         PIC32MX795F512L_TIMER_1_SECONDS(1); times_to_retry_transaction--;   break;
                        case PID_BUS_TIME_OUT:  times_to_retry_transaction--;                                       break;
                        case PID_DATA_ERROR:    times_to_retry_transaction--;                                       break;
                    }
                }
            }
        }
        while(times_to_retry_transaction>0);

        printf("\rGOOD");
    }
}