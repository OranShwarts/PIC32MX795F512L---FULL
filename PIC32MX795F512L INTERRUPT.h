//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                              PIC32MX795F512L   -   INTERRUPT                                             //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------------***EXPLANATION***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
FEATURES:
* Up to 96 interrupt sources
* Up to 64 interrupt vectors
* Single and multi-vector mode operations
* 5 external interrupts with edge polarity control
* Interrupt proximity timer
* 7 user-selectable priority levels for each vector
* 4 user-selectable subpriority levels within each priority
* Dedicated shadow set for user-selectable priority level

REGISTERS:
* INTCON: Interrupt Control Register
* INTSTAT: Interrupt Status Register
* TPTMR: Temporal Proximity Timer Register
* IFSx: Interrupt Flag Status Registers (IFC0,IFC1,IFC2)
* IECx: Interrupt Enable Control Registers (IEC0,IEC1,IEC2)
* IPCx: Interrupt Priority Control Registers (IPC0,IPC1,IPC2,IPC3,IPC4,IPC5,IPC6,IPC7,IPC8,IPC9,IPC10,IPC11,IPC12)

MODES:
* Single Vector mode:
  all interrupt requests will be serviced at one vector address (one ISR routin).
* Multi-Vector mode:
  every interrupt have a vector address (every kind of interrupt from the list on 'PIC32MX795F512L_INTERRUPT.h' has a ISR routin) => we use this mode!

FUNCTIONS TO USE:
* PIC32MX795F512L_INTERRUPT_INITIAL
* PIC32MX795F512L_INTERRUPT_ENABLE_DISABLE
* PIC32MX795F512L_INTERRUPT_PRIORITY
* ISR FUNCTIONS
*/

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------***CONSTANTS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define INTERRUPT_ENABLE                1
#define INTERRUPT_DISABLE               0
/////////////////////////////////////////
#define INTERRUPT_PRIORITY_LEVEL_1      1
#define INTERRUPT_PRIORITY_LEVEL_2      2
#define INTERRUPT_PRIORITY_LEVEL_3      3
#define INTERRUPT_PRIORITY_LEVEL_4      4
#define INTERRUPT_PRIORITY_LEVEL_5      5
#define INTERRUPT_PRIORITY_LEVEL_6      6
#define INTERRUPT_PRIORITY_LEVEL_7      7
/////////////////////////////////////////
#define INTERRUPT_SUB_PRIORITY_LEVEL_0  0
#define INTERRUPT_SUB_PRIORITY_LEVEL_1  1
#define INTERRUPT_SUB_PRIORITY_LEVEL_2  2
#define INTERRUPT_SUB_PRIORITY_LEVEL_3  3
/////////////////////////////////////////
//EXTERNAL INTERRUPTS
#define INT_EXTERNAL_0                  1
#define INT_EXTERNAL_1                  2
#define INT_EXTERNAL_2                  3
#define INT_EXTERNAL_3                  4
#define INT_EXTERNAL_4                  5

//TIMERS INTERRUPTS
#define INT_TIMER_1                     6
#define INT_TIMER_2                     7
#define INT_TIMER_3                     8
#define INT_TIMER_4                     9
#define INT_TIMER_5                     10

//INPUT CAPTURE
#define INT_INPUT_CAPTURE_1             11
#define INT_INPUT_CAPTURE_ERROR_1       12
#define INT_INPUT_CAPTURE_2             13
#define INT_INPUT_CAPTURE_ERROR_2       14
#define INT_INPUT_CAPTURE_3             15
#define INT_INPUT_CAPTURE_ERROR_3       16
#define INT_INPUT_CAPTURE_4             17
#define INT_INPUT_CAPTURE_ERROR_4       18
#define INT_INPUT_CAPTURE_5             19
#define INT_INPUT_CAPTURE_ERROR_5       20

//OUTPUT CAMPARE
#define INT_OUTPUT_COMPARE_1            21
#define INT_OUTPUT_COMPARE_2            22
#define INT_OUTPUT_COMPARE_3            23
#define INT_OUTPUT_COMPARE_4            24
#define INT_OUTPUT_COMPARE_5            25

//COMPARATORS
#define INT_COMPARATOR_1                26
#define INT_COMPARATOR_2                27

//SPI
#define INT_SPI_FAULT_1                 28
#define INT_SPI_RX_1                    29
#define INT_SPI_TX_1                    30
#define INT_SPI_FAULT_2                 31
#define INT_SPI_RX_2                    32
#define INT_SPI_TX_2                    33
#define INT_SPI_FAULT_3                 34
#define INT_SPI_RX_3                    35
#define INT_SPI_TX_3                    36
#define INT_SPI_FAULT_4                 37
#define INT_SPI_RX_4                    38
#define INT_SPI_TX_4                    39

//I2C
#define INT_I2C_BUS_COLLISION_EVANT_1   40
#define INT_I2C_SLAVE_1                 41
#define INT_I2C_MASTER_1                42
#define INT_I2C_BUS_COLLISION_EVANT_2   43
#define INT_I2C_SLAVE_2                 44
#define INT_I2C_MASTER_2                45
#define INT_I2C_BUS_COLLISION_EVANT_3   46
#define INT_I2C_SLAVE_3                 47
#define INT_I2C_MASTER_3                48
#define INT_I2C_BUS_COLLISION_EVANT_4   49
#define INT_I2C_SLAVE_4                 50
#define INT_I2C_MASTER_4                51
#define INT_I2C_BUS_COLLISION_EVANT_5   52
#define INT_I2C_SLAVE_5                 53
#define INT_I2C_MASTER_5                54

//UART
#define INT_UART_ERROR_1                55
#define INT_UART_RX_1                   56
#define INT_UART_TX_1                   57
#define INT_UART_ERROR_2                58
#define INT_UART_RX_2                   59
#define INT_UART_TX_2                   60
#define INT_UART_ERROR_3                61
#define INT_UART_RX_3                   62
#define INT_UART_TX_3                   63
#define INT_UART_ERROR_4                64
#define INT_UART_RX_4                   65
#define INT_UART_TX_4                   66
#define INT_UART_ERROR_5                67
#define INT_UART_RX_5                   68
#define INT_UART_TX_5                   69
#define INT_UART_ERROR_6                70
#define INT_UART_RX_6                   71
#define INT_UART_TX_6                   72

//ADC
#define INT_ADC                         73

//RTCC
#define INT_RTCC                        74

//USB
#define INT_USB                         75

//DMA
#define INT_DMA_CHANNEL_0               76
#define INT_DMA_CHANNEL_1               77
#define INT_DMA_CHANNEL_2               78
#define INT_DMA_CHANNEL_3               79
#define INT_DMA_CHANNEL_4               80
#define INT_DMA_CHANNEL_5               81
#define INT_DMA_CHANNEL_6               82
#define INT_DMA_CHANNEL_7               83

//PMP
#define INT_PMP                         84
#define INT_PMP_ERROR                   85

//CAN
#define INT_CAN_1                       86
#define INT_CAN_2                       87

//ETHERNET
#define INT_ETHERNET                    88

//OTHERS
#define INT_CORE_TIMER                  89
#define INT_CORE_SOFTWARE_0             90
#define INT_CORE_SOFTWARE_1             91
#define INT_INPUT_CHANGE                92
#define INT_FSCM                        93
#define INT_FLASH                       94
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------***USFULL LIBRARIES***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include "PIC32MX795F512L INTERRUPT_INITIAL.h"
#include "PIC32MX795F512L INTERRUPT_ENABLE_DISABLE.h"
//#include "PIC32MX795F512L INTERRUPT_ISR.h"