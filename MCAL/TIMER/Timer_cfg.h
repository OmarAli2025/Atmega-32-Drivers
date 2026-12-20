/*
 * Timer_cfg.h
 *
 *  Created on: Nov 2, 2026
 *      Author: hp
 */

#ifndef TIMER_CFG_H_
#define TIMER_CFG_H_


														/*Configure TIMER 0 MODE : 						u8NORMAL_MODE
														 																		u8PHASECORRECT_MODE
														 												 	 	 	 	 	 	 u8CTC_MODE
														 												 	 	 	 	 	 	 u8FASTPWM_MODE */

# define TIMER0_u8MODE 															 							 u8FASTPWM_MODE


														/*Configure TIMER 0 CTC OUTPUT  MODE :   u8NOACTION
														  	  	  	  	  	  	  	  	  	  	  	  	  	  	  	  	  	  	  u8TOGGLE0CR0
														 																		  u8CLEAR0CR0
														 												 	 	 	 	 	 	  u8SET0CR0 */

# define TIMER0_u8CTCOUTMODE 																	 u8NOACTION

														/*Configure TIMER 0 PRESCALAR : 				u8STOPTIMER
														 															 	 	 	 u8SYSTCLOCK
														 												 	 	 	 	 	 	 u8SYSTDIV8
														 												 	 	 	 	 	 	 u8SYSTDIV64
														 												 	 	 	 	 	 	 u8SYSTDIV256
														 												 	 	 	 	 	 	 u8SYSTDIV1024
														 												 	 	 	 	 	 	 u8EXTSRCEFALLING
														 												 	 	 	 	 	 	 u8EXTSRCRISING
														 												 	 	 	 	 	 	 */
#  define TIMER0_u8PRESCALAR  																		u8SYSTDIV8

# define TIMER0_u8PRELOADVAL																		192

# define TIMER0_CTCVAL																					249

														/*Configure TIMER 0 FAST PWM  OUTPUT  MODE :   u8NOACTION
														 																		  u8NONINVERTING
														 												 	 	 	 	 	 	  u8INVERTING */
# define TIMER0_u8FPWMOUTMODE 																	u8NONINVERTING



											/*Configure TIMER 0 FAST PWM  OUTPUT  MODE :   u8NOACTION
														 																		  u8NONINVERTING
														 												 	 	 	 	 	 	  u8INVERTING */

# define TIMER0_u8PHASECORRECTOUTMODE 													u8NONINVERTING


# define TIMER0_u8FPWMCOMPVAL 																		192


# define TIMER0_u8PHASECORRECTCOMPVAL 														64

		/*Configure TIMER 0 MODE : 																		u8NORMAL_MOD
														 																		u8FASTPWMICR1
														 												 	 	 	 	 	 	  */


# define TIMER1_u8MODE 															 						u8NORMAL_MOD

# define TIMER1_u8PRELOADVAL																		0


														/*Configure TIMER 1 PRESCALAR : 				u8STOPTIMER
														 															 	 	 	 u8SYSTCLOCK
														 												 	 	 	 	 	 	 u8SYSTDIV8
														 												 	 	 	 	 	 	 u8SYSTDIV64
														 												 	 	 	 	 	 	 u8SYSTDIV256
														 												 	 	 	 	 	 	 u8SYSTDIV1024
														 												 	 	 	 	 	 	 u8EXTSRCEFALLING
														 												 	 	 	 	 	 	 u8EXTSRCRISING
														 												 	 	 	 	 	 	 */
#  define TIMER1_u8PRESCALAR  																		u8SYSTDIV8

		/*Configure TIMER 1 ICU Sense Control : 														u8RISINGEDGE
														 																		u8FALLINGEDGE
														 												 	 	 	 	 	 	  */


# define TIMER1_u8ICUSENSECNTRL																u8RISINGEDGE




#endif /* TIMER_CFG_H_ */
