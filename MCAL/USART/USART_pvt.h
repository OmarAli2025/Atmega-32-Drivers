/*
 * USART_pvt.h
 *
 *  Created on: Nov 8, 2026
 *      Author: hp
 */

#ifndef USART_PVT_H_
#define USART_PVT_H_

#define FCPU 8000000UL

# define u8DATA5BIT 		1
# define u8DATA6BIT 		2
# define u8DATA7BIT 		3
# define u8DATA8BIT 		4
# define u8DATA9BIT 		5


#define u8DISABLE   		0
#define u8EVENPARITY 	2
#define u8ODDPARITY   	3

#define u8STOP1BIT        1
#define u8STOP2BIT		2


# define UBRR ((FCPU/(16UL*USARTBAUDRATE))-1)

# define TIMEOUT 5000UL

# define u8IDLE   0
# define u8BUSY 1

#endif /* USART_PVT_H_ */
