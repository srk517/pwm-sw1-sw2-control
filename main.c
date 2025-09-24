//----------------------------------------------------------------------------
// COMPANY      : Confederation College
// FILE         : MAIN.C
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
// Main program entry.
//
//----------------------------------------------------------------------------
// INCLUDE FILES
//----------------------------------------------------------------------------

#include "global.h"

#include "probe.h"

//----------------------------------------------------------------------------
// EXTERNAL REFERENCES
//----------------------------------------------------------------------------


void sw1_init(void){

    HWREG( SYSCTL_RCGCGPIO ) |= 0x20; //enable clock gating for port F
    HWREG ( GPIO_PORTF_BASE + GPIO_O_DIR) |= 0x00; //sw1 input
    HWREG (GPIO_PORTF_BASE + GPIO_O_DEN ) |= 0x10; //sw1 enable pf4
    HWREG(GPIO_PORTF_BASE + GPIO_O_DATA + (0x10 << 2 )) = 0x00; //initialize
    HWREG (GPIO_PORTF_BASE + GPIO_O_PUR ) = 0x10;

}

void sw2_init(void){

    HWREG (GPIO_PORTF_BASE + GPIO_O_LOCK) = 0x4C4F434B;
    HWREG (GPIO_PORTF_BASE + GPIO_O_CR)   = 0x01;
    HWREG (GPIO_PORTF_BASE + GPIO_O_DEN ) |= 0x01;
    HWREG(GPIO_PORTF_BASE + GPIO_O_DATA + (0x01 << 2 )) = 0x00;
    HWREG (GPIO_PORTF_BASE + GPIO_O_PUR) |= 0x01;


}

//----------------------------------------------------------------------------
// FUNCTION : Initialize( void )
// PURPOSE  : Initializes the embedded system
//----------------------------------------------------------------------------

void Initialize( void )
{
    PROBE_Init();
    sw1_init();
    sw2_init();

    //sw1 init

    return;
}


//----------------------------------------------------------------------------
// FUNCTION : main( void )
// PURPOSE  : Program entry
//----------------------------------------------------------------------------

void main( void )
{

    uint8_t SW1_pushed,SW2_pushed;
    bool flag,flag2;

    int count = 9; //998 to 1
    // Initialize the system
    Initialize();

    // Loop forever
    while(1)
    {
        SW1_pushed = HWREG(GPIO_PORTF_BASE + GPIO_O_DATA + (0x10 << 2 ));
        SW2_pushed = HWREG(GPIO_PORTF_BASE + GPIO_O_DATA + (0x01 << 2 ));

        if(SW1_pushed && SW2_pushed){ //always 1
            if(flag){
            if((count >= 1) && (count <= 9)){
                HWREG( PWM0_BASE + PWM_O_0_CMPA ) = (count*100)-1;
                count--;
                flag = 0;
                }
            else {
                count = 9;
            }
            }

            if(flag2){
                          if((count >= 1) && (count <= 9)){
                                HWREG( PWM0_BASE + PWM_O_0_CMPA ) = (count*100)-1;
                                  count++;
                                  flag2 = 0;
                                   }
                          else {
                                          count = 1;
                                      }
                               }


        }


        /*if(SW2_pushed){ //1
                    if(flag2){
                    if((count >= 1) && (count <= 9)){
                        HWREG( PWM0_BASE + PWM_O_0_CMPA ) = (count*100)-1;
                        count++;
                        flag2 = 0;
                        }
                    }
                }*/
                else if ((SW2_pushed) && !(SW1_pushed)){
                   // HWREG( PWM0_BASE + PWM_O_0_CMPA ) = 100;
                    flag = 1;
                    //flag2 = 1;
                }
                else if (!(SW2_pushed) && (SW1_pushed)){
                                  // HWREG( PWM0_BASE + PWM_O_0_CMPA ) = 100;
                                   //flag = 1;
                                   flag2 = 1;
                               }

    }
}

//----------------------------------------------------------------------------
// END MAIN.C
//----------------------------------------------------------------------------
