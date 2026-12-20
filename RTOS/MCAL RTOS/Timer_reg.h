/*
 * Timer_reg.h
 *
 *  Created on: Nov 2, 2026
 *      Author: hp
 */

#ifndef TIMER_REG_H_
#define TIMER_REG_H_

/*Timer 0 Reg Definetions*/

# define OCR0 						(*(volatile uint8t *)0x5C)
# define TCNT0     			 	(*(volatile uint8t* )0x52)
# define TIFR							(*(volatile uint8t *)0x58)


# define TIMSK 						(*(volatile uint8t *)0x59)

/*TIMSK Bit Defination*/
# define TIMSK_TOIE0 			0
# define TIMSK_OCIE0 			1
# define TIMSK_TOIE1 			2
# define TIMSK_OCIE1B 		3
# define TIMSK_OCIE1A 		4
# define TIMSK_TICIE1			5



# define TCCR0     					 (*(volatile uint8t* )0x53)

/*TCCR0 Bit Defination*/
# define TCCR0_WGM00 		6
# define TCCR0_WGM01 		3
# define TCCR0_COM00  		4
# define TCCR0_COM01  		5
# define TCCR0_CS00  	   		0

/*Timer 1 Reg Definetions*/

# define TCCR1A 			(*(volatile  uint8t *) 0x4F)
/*TCCR1A Bit Defination*/
#define TCCR1A_WGM10  0
#define TCCR1A_WGM11  1
#define TCCR1A_COM1B0 4
#define TCCR1A_COM1B1 5
#define TCCR1A_COM1A0 6
#define TCCR1A_COM1A1 7

# define TCCR1B 			(*(volatile  uint8t *) 0x4E)
/*TCCR1A Bit Defination*/
#define TCCR1B_CS10  0
#define TCCR1B_WGM12  3
#define TCCR1B_WGM13  4
#define TCCR1B_ICES1  6
#define TCCR1B_ICNC1 7

# define TCNT1H			(*(volatile  uint8t *) 0x4D)
# define TCNT1L			(*(volatile  uint8t *) 0x4C)
# define TCNT1				(*(volatile  uint16t *) 0x4C)
 # define OCR1AH			(*(volatile  uint8t *) 0x4B)
 # define OCR1AL			(*(volatile  uint8t *) 0x4A)
# define OCR1A				(*(volatile  uint16t *) 0x4A)
 # define OCR1BH			(*(volatile  uint8t *) 0x49)
 # define OCR1BL			(*(volatile  uint8t *) 0x48)
# define OCR1B				(*(volatile  uint16t *) 0x48)
 # define ICR1H				(*(volatile  uint8t *) 0x47)
 # define ICR1L				(*(volatile  uint8t *) 0x46)
# define ICR1					(*(volatile  uint16t *) 0x46)






#endif /* TIMER_REG_H_ */
