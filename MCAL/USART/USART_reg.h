/*
 * USART_reg.h
 *
 *  Created on: Nov 8, 2026
 *      Author: hp
 */

#ifndef USART_REG_H_
#define USART_REG_H_

# define UDR 			 	(*(volatile uint8t *) 0x2C)
# define UCSRA			 	(*(volatile uint8t *) 0x2B)

# define UCSRA_UDRE			 5
# define UCSRA_RXC	 		7
#define UCSRA_U2X 			1
# define UCSRA_TXC 			6

# define UCSRB				 (*(volatile uint8t *) 0x2A)

#define UCSRB_TXB8 			0
#define UCSRB_RXB8 			1
# define UCSRB_UCSZ2		2
# define UCSRB_TXEN			3
# define UCSRB_RXEN			4
# define UCSRB_UDRIE		5
# define UCSRB_TXCIE			6
# define UCSRB_RXCIE			7

# define UBRRL 			(*(volatile uint8t *) 0x29)

/*Both UCSRC and UBRRH share same memory location*/
# define UCSRC 			(*(volatile uint8t *) 0x40)

# define UCSRC_UCPOL		0
# define UCSRC_UCSZ0		1
# define UCSRC_UCSZ1		2
# define UCSRC_USBS			3
# define UCSRC_UPM0			4
# define UCSRC_UPM1			5
# define UCSRC_UMSEL		6
# define UCSRC_URSEL			7


# define UBRRH 			(*(volatile uint8t *) 0x40)


#endif /* USART_REG_H_ */
