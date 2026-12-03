#ifndef APPLICATION_DPLL_U2X_EP_H_
#define APPLICATION_DPLL_U2X_EP_H_

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "hal_data.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define PROFILE_TOTAL_TEETH    117u
#define PROFILE_HALF_SCALE     0x10000u /* Regular tooth          */
#define PROFILE_SPECIAL        0x30000u /* Missing/sync tooth     */
#define PROFILE_FULL_IRQ       0x12000u /* Full scale + TINT0 IRQ */

#define TIM0_CH0_CTRL          (*((volatile uint32_t *) 0xff600824UL))
#define TIM0_CH0_IRQ_EN        (*((volatile uint32_t *) 0xff600830UL))
#define TIM0_CH0_IRQ_NOTIFY    (*((volatile uint32_t *) 0xff60082CUL))
#define TIM0_CH0_GPR0          (*((volatile uint32_t *) 0xff600800UL))
#define TIM0_IN_SRC            (*((volatile uint32_t *) 0xff600C04UL))
#define DPLL_APT_2C            (*((volatile uint32_t *) 0xff60802CUL))
#define DPLL_APS_1C3           (*((volatile uint32_t *) 0xff608030UL))
#define DPLL_CTRL0             (*((volatile uint32_t *) 0xff608000UL))
#define DPLL_SW_TRIG           (*((volatile uint32_t *) 0xff608F7CUL))
#define DPLL_RR2               (*((volatile uint32_t *) 0xff60C000UL))
#define GTM_REV                (*((volatile uint32_t *) 0xff600000UL))
#define GTM_ICM_IRQG_1         (*((volatile uint32_t *) 0xff600404UL))
#define DPLL_CTRL_1            (*((volatile uint32_t *) 0xff608004UL))
#define DPLL_INC_CNT1          (*((volatile uint32_t *) 0xff6080B0UL))
#define DPLL_STATUS            (*((volatile uint32_t *) 0xff6080FCUL))
#define DPLL_RAM_INI           (*((volatile uint32_t *) 0xff6081FCUL))

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/**********************************************************************************************************************
 * External variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Public function prototypes
 **********************************************************************************************************************/
void dpll_example_app(void);
void gtm_dpll_smc0_normal_example(void);

#endif                                 /* APPLICATION_DPLL_U2X_EP_H_ */
