//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                                     USB DRIVER - VARIABLES                                               //
//                                                      (FOR PIC32MX795F512L)                                               //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*PACKET SIZE (bytes):
 * full speed = 8-64 bytes
 * low speed  = 8 bytes
 */
#define USB_PACKET_SIZE_8_BYTES     0b00010010
#define USB_PACKET_SIZE_16_BYTES    0b00011010
#define USB_PACKET_SIZE_32_BYTES    0b00101010
#define USB_PACKET_SIZE_64_BYTES    0b01001010

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~MAIN FLAG:
#define USB_DEVICE_NOT_PLUGGED               0                                              //Not plugged
#define USB_DEVICE_READY                     1                                              //After enumaration complete
#define USB_DEVICE_ERROR                     2                                              //Error
unsigned char USB_DEVICE_flag               =USB_DEVICE_NOT_PLUGGED;                        //The defualt

#define DEVICE_LOW_SPEED     1
#define DEVICE_FULL_SPEED    2
unsigned char USB_DEVICE_speed;

/*
 * BUFFER DESCRIPTOR TABLE (BDT):
 * 1) Set the arr for 512 bytes aligned (like unsigned char).
 * 2) Set the 3 register 'U1BDTP1-U1BDTP3' with the PHYSICAL ADDRESS of 'BUFFER_DESCRIPTOR_TABLE' (change virtual address to physical address).
 * 3) Endpoint_0 is the only endpoint use when PIC32 act as USB HOST, so, set the 4 buffer descriptors (BD) for endpoint_0:
 *    A) Every BD consist of 'control' (4 bytes) and address pointer to the data buffer (4 bytes) = 8 bytes per BD.
 *    B) Endpoint_0 all BDs = 32 bytes.
 *    C) Set the 4 data buffer (each 65 bytes), 64 bytes+1.
 *    D) Insert the address of each data buffers to the address pointer in each BD (not: watch for virtual and physical addresses).
 */
unsigned int BUFFER_DESCRIPTOR_TABLE __attribute__ ((aligned(512)));   //Define 512 bytes for BDT, at start address that the compiler decides (VIRTUAL ADDRESS)

/*Endpoint_0 BD - RX DATA0 */
#define BD_RX_DATA0_CONTROL &BUFFER_DESCRIPTOR_TABLE        //Start of the BDT              = 0-3
#define BD_RX_DATA0_POINTER (&BUFFER_DESCRIPTOR_TABLE)+1    //Start of the BDT + 4 bytes    = 4-7
/*Endpoint_0 BD - RX DATA1 */
#define BD_RX_DATA1_CONTROL (&BUFFER_DESCRIPTOR_TABLE)+2    //Start of the BDT + 8 bytes    = 8-11
#define BD_RX_DATA1_POINTER (&BUFFER_DESCRIPTOR_TABLE)+3    //Start of the BDT + 12 bytes   = 12-15
/*Endpoint_0 BD - TX DATA0 */
#define BD_TX_DATA0_CONTROL (&BUFFER_DESCRIPTOR_TABLE)+4    //Start of the BDT + 16 bytes   = 16-19
#define BD_TX_DATA0_POINTER (&BUFFER_DESCRIPTOR_TABLE)+5    //Start of the BDT + 20 bytes   = 20-23
/*Endpoint_0 BD - TX DATA1 */
#define BD_TX_DATA1_CONTROL (&BUFFER_DESCRIPTOR_TABLE)+6    //Start of the BDT + 24 bytes   = 24-27
#define BD_TX_DATA1_POINTER (&BUFFER_DESCRIPTOR_TABLE)+7    //Start of the BDT + 28 bytes   = 28-31

/*Data buffers*/
unsigned char RX_DATA0[65]; //Low speed=8 bytes, full speed=64 bytes max
unsigned char RX_DATA1[65]; //Low speed=8 bytes, full speed=64 bytes max
unsigned char TX_DATA0[65]; //Low speed=8 bytes, full speed=64 bytes max
unsigned char TX_DATA1[65]; //Low speed=8 bytes, full speed=64 bytes max

unsigned long *BD_address_pointer;

/*PID TABLE*/
//CONTROL:
#define PID_SETUP           0b00001101  //1101
#define PID_OUT             0b00000001  //0001
#define PID_IN              0b00001001  //1001
//STATUS:
#define PID_ACK             0b00000010  //0010
#define PID_NACK            0b00001010  //1010
#define PID_STALL           0b00001110  //1110
#define PID_BUS_TIME_OUT    0b00000000  //0000
#define PID_DATA_ERROR      0b00001111  //1111
