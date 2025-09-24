//----------------------------------------------------------------------------
// COMPANY      : Confederation College
// FILE         : PROBE.C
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
// MODULE DESCRIPTION
//----------------------------------------------------------------------------
//
// This module configures a probe signal that is derived from the system
// clock divided by 1000 and output at PB7.
//
//----------------------------------------------------------------------------
// INCLUDE FILES
//----------------------------------------------------------------------------

#include "probe.h"

//----------------------------------------------------------------------------
// EXTERNAL REFERENCES
//----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// FUNCTION : PROBE_Init( void )
// PURPOSE  : Initializes the probe signal
//----------------------------------------------------------------------------

void PROBE_Init(void)
{
    // Configure the ( System Clock / 1000 ) signal on PB7
    HWREG( SYSCTL_RCGCPWM )  |= 0x01; // Enable the PWM 0 module
    HWREG( SYSCTL_RCGCGPIO ) |= 0x02; // Enable GPIO Port B

    // Configure PB7 as M0PWM1
    HWREG( GPIO_PORTB_BASE + GPIO_O_DEN   ) |= 0x80;
    HWREG( GPIO_PORTB_BASE + GPIO_O_DIR   ) &= ~0x80;
    HWREG( GPIO_PORTB_BASE + GPIO_O_AFSEL ) |= 0x80;
    HWREG( GPIO_PORTB_BASE + GPIO_O_PCTL  ) &= 0x0FFFFFFF;
    HWREG( GPIO_PORTB_BASE + GPIO_O_PCTL  ) |= 0x40000000;

    // Configure PWM0 to produce a 50% duty cycle signal at System Clock/1000
    HWREG( PWM0_BASE + PWM_O_0_CTL  ) = 0;

    // Generator A not used
    HWREG( PWM0_BASE + PWM_O_0_GENA ) = 0x00000000;

    // Drive probe signal (M0PWM1) high on LOAD, low on crossing CMPA down
    HWREG( PWM0_BASE + PWM_O_0_GENB ) = 0x0000008C;

    // Probe signal is System Clock / 1000
    HWREG( PWM0_BASE + PWM_O_0_LOAD ) = 1000-1;

    // Configure a 50% duty cycle
    HWREG( PWM0_BASE + PWM_O_0_CMPA ) = 900-1;

    // Comparator B is not used
    HWREG( PWM0_BASE + PWM_O_0_CMPB ) = 0;

    // Enable probe signal
    HWREG( PWM0_BASE + PWM_O_0_CTL  ) = 0x00000001;
    HWREG( PWM0_BASE + PWM_O_ENABLE ) = 0x00000003;

    return;
}

//----------------------------------------------------------------------------
// END PROBE.C
//----------------------------------------------------------------------------
