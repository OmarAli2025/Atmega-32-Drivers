/*
 * USART_interface.h
 *
 *  Created on: Nov 8, 2026
 *      Author: hp
 */

#ifndef USART_INTERFACE_H_
#define USART_INTERFACE_H_

typedef enum
{
	TX,
	RX,
	UDRE

}USART_IntSrc;


void USART_voidInit(void);
uint8t USART_u8SendSyncData(uint16t copy_u16Data);
uint8t USART_u8ReceiveSyncData(uint16t *copy_pu16Data);
uint8t USART_u8SendSyncByte(uint8t copy_u8Data);
uint8t USART_u8ReceiveSyncByte(uint8t *copy_pu8Data);
uint8t USART_u8SendBufferSync(const uint8t * copy_pu8DataBuffer,uint8t copy_u8Size);
uint8t USART_u8ReceiveBufferSync( uint8t * copy_pu8DataBuffer,uint8t copy_u8Size);
uint8t USART_u8SendBufferAsync( uint8t * copy_pu8DataBuffer,uint8t copy_u8Size,void(*copy_pvNotification)(void));
uint8t USART_u8ReceiveBuffeAsync( uint8t * copy_pu8DataBuffer,uint8t copy_u8Size,void(*copy_pvNotification)(void));
uint8t USART_u8EnableINT(USART_IntSrc IntSrc);
uint8t USART_u8DisableINT(USART_IntSrc IntSrc);
uint8t USART_u8SendStringBuffer(const char *copy_charString);

#endif /* USART_INTERFACE_H_ */
