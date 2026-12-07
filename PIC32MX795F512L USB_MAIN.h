//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                        USB DRIVER - MAIN                                                 //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------***USFULL LIBRARIES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "PIC32MX795F512L USB_VARIABLE.h"
#include "PIC32MX795F512L USB_INTERRUPTS_ISR.h"
#include "PIC32MX795F512L USB_COMMANDS.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void USB_INITIAL(void); //Initial for use only (as HOST)
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//  ***VS1003B INITIAL***  ///////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void USB_INITIAL(void)
{
    INTDisableInterrupts(); //Disables system wide interrupts

    U1PWRCbits.USBPWR=0;    //USB OTG module is disabled
    U1CNFG1bits.USBSIDL=0;  //CPU Idle does not affect USB operation

    //OTG registers - not in use
    U1OTGIR=0x000f;         //Clear all
    U1OTGIE=0x0000;         //Clear all
    U1OTGCON=0x0000;        //Clear all

    U1PWRCbits.USLPGRD=0;   //USB OTG module does not block Sleep entry
    U1PWRCbits.USUSPEND=0;  //USB OTG module operates normally

    //USB interrupts
    U1IR=0x000f;            //Clear all
    U1IE=0x0000;            //Clear all
    U1EIR=0x000f;           //Clear all
    U1EIE=0x0000;           //Clear all

    U1CONbits.TOKBUSY=0;    //No token being executed
    U1CONbits.USBRST=0;     //USB reset terminated
    U1CONbits.SOFEN=0;      //SOF token disabled to reduce noise on the bus

    U1CNFG1bits.UTEYE=0;    //Eye-Pattern Test disabled
    U1CNFG1bits.UOEMON=0;   //OE signal inactive
    U1CNFG1bits.UASUSPND=0; //USB OTG module does not automatically suspend upon entry to Sleep mode

    U1SOF=USB_PACKET_SIZE_8_BYTES;      //Init the packet size on each frame

    /*Endpoint_0 config*/
    U1EP0bits.RETRYDIS=0;   //Retry NAK transactions enabled; retry done in hardware
    U1EP0bits.EPCONDIS=0;   //Enable Endpoint 0 for Control (SETUP) transfers; TX and RX transfers also allowed
    U1EP0bits.EPRXEN=1;     //Endpoint 0 receive enabled
    U1EP0bits.EPTXEN=1;     //Endpoint 0 transmit enabled
    U1EP0bits.EPSTALL=0;    //Endpoint 0 was not stalled
    U1EP0bits.EPHSHK=1;     //Endpoint Handshake enabled

    /*Set the BDT start address*/
    U1BDTP1 = ((DWORD)KVA_TO_PA(&BUFFER_DESCRIPTOR_TABLE) & 0x0000FF00) >> 8;	//'(DWORD)KVA_TO_PA' meant: convert virtual address to physical address
    U1BDTP2 = ((DWORD)KVA_TO_PA(&BUFFER_DESCRIPTOR_TABLE) & 0x00FF0000) >> 16;	//'(DWORD)KVA_TO_PA' meant: convert virtual address to physical address
    U1BDTP3 = ((DWORD)KVA_TO_PA(&BUFFER_DESCRIPTOR_TABLE) & 0xFF000000) >> 24;	//'(DWORD)KVA_TO_PA' meant: convert virtual address to physical address

    /*Insert the adresses of the data buffers of endpoint_0 in the BDT, in each BD, address pointer*/
    BD_address_pointer=BD_RX_DATA0_POINTER;
    *BD_address_pointer=&RX_DATA0;                     //virtual address
    BD_address_pointer=BD_RX_DATA1_POINTER;
    *BD_address_pointer=&RX_DATA1;                     //virtual address
    BD_address_pointer=BD_TX_DATA0_POINTER;
    *BD_address_pointer=&TX_DATA0;                     //virtual address
    BD_address_pointer=BD_TX_DATA1_POINTER;
    *BD_address_pointer=&TX_DATA1;                     //virtual address

    /*Reset the BD's control of endpoint_0*/
    BD_address_pointer=BD_RX_DATA0_CONTROL;
    *BD_address_pointer=0x00000000;
    BD_address_pointer=BD_RX_DATA1_CONTROL;
    *BD_address_pointer=0x00000000;
    BD_address_pointer=BD_TX_DATA0_CONTROL;
    *BD_address_pointer=0x00000000;
    BD_address_pointer=BD_TX_DATA1_CONTROL;
    *BD_address_pointer=0x00000000;

    while(U1PWRCbits.USBBUSY==1);   //Wait to the USB OTG module to ready to be enabled
    U1PWRCbits.USBPWR=1;    //USB OTG module is turned on
    U1CONbits.HOSTEN=1;     //USB host capability enabled
    U1IEbits.ATTACHIE=1;    //ATTACH interrupt enabled

    printf("\rUSB OTG MODULE INITIAL COMPLETE!");

    PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE(INT_USB,INTERRUPT_ENABLE);

    INTEnableSystemMultiVectoredInt();  //ENABLE multy_vector mode
}