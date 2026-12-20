/*
 * WDT_reg.h
 *
 *  Created on: Nov 6, 2026
 *      Author: hp
 */

#ifndef WDT_REG_H_
#define WDT_REG_H_

# define MCUCSR	(*(volatile uint8t *)0x54)
# define WDTCR 	(*(volatile uint8t *)0x41)

/*WDTCR Bits Defination*/

# define WDTCR_WDP0 		0
# define WDTCR_WDP1 		1
# define WDTCR_WDP2 		2
# define WDTCR_WDE		 	3
# define WDTCR_WDTOE 		4


#endif /* WDT_REG_H_ */
