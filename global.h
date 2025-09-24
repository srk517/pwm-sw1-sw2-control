//----------------------------------------------------------------------------
// COMPANY      : Confederation College
// FILE         : GLOBAL.H
// FILE VERSION : 1.0
// PROGRAMMER   : Programmer Name
//----------------------------------------------------------------------------
// REVISION HISTORY
//----------------------------------------------------------------------------
//
// 1.0, YYYY-MM-DD, Programmer Name
//   - Initial release
//
//----------------------------------------------------------------------------
// INCLUSION LOCK
//----------------------------------------------------------------------------

#ifndef GLOBAL_H_
#define GLOBAL_H_

//----------------------------------------------------------------------------
// INCLUDE FILES
//----------------------------------------------------------------------------

#include <stdint.h>
#include <stdbool.h>

//----------------------------------------------------------------------------
// FUNCTION PROTOTYPES
//----------------------------------------------------------------------------

void GLOBAL_InitSysFlags( void );
void GLOBAL_SetSysFlag( uint32_t uiSysFlag );
void GLOBAL_ClearSysFlag( uint32_t uiSysFlag );
bool GLOBAL_CheckSysFlag( uint32_t uiSysFlag );

//----------------------------------------------------------------------------
// MACROS
//----------------------------------------------------------------------------

// Hardware Register Access Macro
#define HWREG( x )  (*( ( volatile uint32_t* )( x ) ) )

// Bit-Band Alias Macro
// a = address in the bit-band region:
//     0x20000000-0x200FFFFF
//     0x40000000-0x400FFFFF
// b = bit number:
//     0-31
#define BBA( a, b ) ( *( ( volatile uint32_t* )                       \
                      ( ( ( uint32_t )( a ) & 0x60000000 )            \
                      | 0x02000000                                    \
                      | ( ( ( ( uint32_t )( a ) & 0x000FFFFF ) << 5 ) \
                      + ( ( ( uint8_t )( b ) & 0x1F ) << 2 ) ) ) ) )

//----------------------------------------------------------------------------
// CONSTANTS
//----------------------------------------------------------------------------

#define SYSCTL_RIS              0x400FE050  // Raw Interrupt Status
#define SYSCTL_RCC              0x400FE060  // Run-Mode Clock Configuration
#define SYSCTL_RCC2             0x400FE070  // Run-Mode Clock Configuration 2
#define SYSCTL_MOSCCTL          0x400FE07C  // Main Oscillator Control
#define SYSCTL_PLLSTAT          0x400FE168  // PLL Status

#define SYSCTL_RCGCGPIO         0x400FE608  // General-Purpose Input/Output Run
                                            // Mode Clock Gating Control
#define SYSCTL_RCGCPWM          0x400FE640  // Pulse Width Modulator Run Mode
                                            // Mode Clock Gating Control

#define GPIO_PORTA_BASE         0x40004000  // GPIO Port A
#define GPIO_PORTB_BASE         0x40005000  // GPIO Port B
#define GPIO_PORTC_BASE         0x40006000  // GPIO Port C
#define GPIO_PORTD_BASE         0x40007000  // GPIO Port D
#define GPIO_PORTE_BASE         0x40024000  // GPIO Port E
#define GPIO_PORTF_BASE         0x40025000  // GPIO Port F
#define GPIO_O_LOCK             0x00000520 // GPIO LOCK
#define GPIO_O_CR               0x00000524


#define GPIO_O_DATA             0x00000000  // GPIO Data
#define GPIO_O_DIR              0x00000400  // GPIO Direction
#define GPIO_O_AFSEL            0x00000420  // GPIO Alternate Function Select
#define GPIO_O_PUR              0x00000510  // GPIO Pull-Up Select
#define GPIO_O_DEN              0x0000051C  // GPIO Digital Enable
#define GPIO_O_PCTL             0x0000052C  // GPIO Port Control
#define GPIO_O_PUR              0x00000510  // GPIO Pull Up Resistor

#define PWM0_BASE               0x40028000  // Pulse Width Modulator (PWM)

#define PWM_O_0_CTL             0x00000040  // PWM0 Control
#define PWM_O_0_LOAD            0x00000050  // PWM0 Load
#define PWM_O_0_COUNT           0x00000054  // PWM0 Counter
#define PWM_O_0_CMPA            0x00000058  // PWM0 Compare A
#define PWM_O_0_CMPB            0x0000005C  // PWM0 Compare B
#define PWM_O_0_GENA            0x00000060  // PWM0 Generator A Control
#define PWM_O_0_GENB            0x00000064  // PWM0 Generator B Control
#define PWM_O_ENABLE            0x00000008  // PWM Output Enable

#define NVIC_ST_CTRL            0xE000E010  // SysTick Control and Status
#define NVIC_ST_RELOAD          0xE000E014  // SysTick Reload Value Register
#define NVIC_ST_CURRENT         0xE000E018  // SysTick Current Value Register

// System flags (bit positions)
#define SYSFLAGS_SYS_TICK       0

#endif // GLOBAL_H_

//----------------------------------------------------------------------------
// END GLOBAL.H
//----------------------------------------------------------------------------
