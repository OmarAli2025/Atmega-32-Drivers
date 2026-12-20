/*
 * USART_cfg.h
 *
 *  Created on: Nov 8, 2026
 *      Author: hp
 */

#ifndef USART_CFG_H_
#define USART_CFG_H_


/*Configue DATASiZE:
												 	 	 	 	 	 	 	 	 	 u8DATA5BIT
																					 u8DATA6BIT
																					 u8DATA7BIT
																					 u8DATA8BIT
																					 u8DATA9BIT */


#define  USART_DATASIZE 										u8DATA8BIT


/*Configue PARITY:
												 	 	 	 	 	 	 	 	 	 u8DISABLE
																					 u8EVENPARITY
																					 u8ODDPARITY*/

#define	USART_PARITY											u8DISABLE

/*Configure STOP BIT:
 												 	 	 	 	 	 	 	 	 	 u8STOP1BIT
																					 u8STOP2BIT*/

#define USART_STOPBIT											u8STOP1BIT

#define USARTBAUDRATE										9600UL



#endif /* USART_CFG_H_ */
