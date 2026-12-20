/*
 * Timer_pvt.h
 *
 *  Created on: Nov 2, 2026
 *      Author: hp
 */

#ifndef TIMER_PVT_H_
#define TIMER_PVT_H_

/* Timer 0 Modes*/
# define u8NORMAL_MODE 					1
# define u8PHASECORRECT_MODE		2
# define u8CTC_MODE								3
# define u8FASTPWM_MODE					4

/*CTC output Modes*/
# define u8NOACTION 							0
# define u8TOGGLE0CR0 						1
# define u8CLEAR0CR0 							2
# define u8SET0CR0 								3

/*FAST PWM  output Modes*/
# define u8NONINVERTING 					2
# define u8INVERTING 							3


/*Timer Prescalar Mode*/

# define  u8STOPTIMER 							0
# define  u8SYSTCLOCK 							1
# define  u8SYSTDIV8 								2
# define  u8SYSTDIV64 							3
# define  u8SYSTDIV256 							4
# define  u8SYSTDIV1024 						5
# define  u8EXTSRCEFALLING 				6
# define  u8EXTSRCRISING 					7


/*TIMER 1 Modes*/

# define u8NORMAL_MOD						1
#define u8FASTPWMICR1 						2

#define u8RISINGEDGE 							1
#define u8FALLINGEDGE							2

# define TIMER0_PRESCALARMASK 0b111
# define TIMER0_CTCOUTPUTMASK 0b11
# define TIMER1_PRESCALARMASK 0b111

# define RESERVEBIT 13

#endif /* TIMER_PVT_H_ */
