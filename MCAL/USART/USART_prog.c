/*
 * USART_prog.c
 *
 *  Created on: Nov 8, 2026
 *      Author: hp
 */

#include "StdLib.h"
#include "ErrorStates.h"

#include  "USART_interface.h"
#include "USART_pvt.h"
#include "USART_cfg.h"
#include "USART_reg.h"

volatile static uint8t global_currentNode;
volatile static uint8t global_u8ReentrantFlag=u8IDLE;
volatile static uint8t global_u8ReentrantFlag2=u8IDLE;
volatile static uint8t  global_u8SizeBuffer;
static uint8t* volatile global_u8Buffer=NULL;
static void(*global_pvNotification)(void)=NULL;

void USART_voidInit(void)
{
	uint8t local_u8UCSRC=(1<<UCSRC_URSEL);      /* URSEL=1, UMSEL=0 (async) */

#if USART_DATASIZE==u8DATA5BIT
	UCSRB &=~(1<<UCSRB_UCSZ2);

#elif USART_DATASIZE==u8DATA6BIT
	local_u8UCSRC|=(0b01<<UCSRC_UCSZ0);
	UCSRB &=~(1<<UCSRB_UCSZ2);

#elif USART_DATASIZE==u8DATA7BIT
	local_u8UCSRC|=(0b10<<UCSRC_UCSZ0);
	UCSRB &=~(1<<UCSRB_UCSZ2);

#elif USART_DATASIZE==u8DATA8BIT
	local_u8UCSRC|=(0b11<<UCSRC_UCSZ0);
	UCSRB &=~(1<<UCSRB_UCSZ2);

#elif USART_DATASIZE==u8DATA9BIT
	local_u8UCSRC|=(0b11<<UCSRC_UCSZ0);
	UCSRB |=(1<<UCSRB_UCSZ2);

#else
#error Wrong Config
#endif

	local_u8UCSRC|=(USART_PARITY<<UCSRC_UPM0);

#if USART_STOPBIT==u8STOP2BIT
	local_u8UCSRC|=(1<<UCSRC_USBS);
#endif

	UCSRC=local_u8UCSRC;
	UCSRA &=~(1<<UCSRA_U2X);
	UBRRH=(uint8t)(UBRR>>8);
	UBRRL=(uint8t)(UBRR);

	UCSRB |=(1<<UCSRB_TXEN)|(1<<UCSRB_RXEN);
}
uint8t USART_u8SendSyncData(uint16t copy_u16Data)
{
	/*Wait Buffer To be Empty*/

	uint8t local_u8ErrorState=OK;

	uint32t local_u32Timeout=TIMEOUT;
	while((((UCSRA>>UCSRA_UDRE)&1)==0) &&local_u32Timeout>0 )
	{
		local_u32Timeout--;
	}

	if(local_u32Timeout==0)
	{
		local_u8ErrorState=BUSYFUNC_ERR;
	}
	else
	{
#if USART_DATASIZE==u8DATA9BIT
		UCSRB&=~(1<<UCSRB_TXB8);
		UCSRB|=(((copy_u16Data>>8)&1)<<UCSRB_TXB8);

#endif
		UDR=(uint8t)copy_u16Data;
	}

	return local_u8ErrorState;

}

uint8t USART_u8ReceiveSyncData(uint16t *copy_pu16Data)
{
	uint8t local_u8ErrorState=OK;
	uint32t local_u32Timeout=TIMEOUT;


	if(copy_pu16Data!=NULL)
	{
		while((((UCSRA>>UCSRA_RXC)&1)==0) &&local_u32Timeout>0 )
		{
			local_u32Timeout--;
		}
		if(local_u32Timeout==0)
		{
			local_u8ErrorState=BUSYFUNC_ERR;
		}
		else
		{



#if USART_DATASIZE==u8DATA9BIT
			*copy_pu16Data=(((UCSRB>>UCSRB_RXB8)&1)<<8)|UDR;
#else
			*copy_pu16Data=UDR;

#endif

		}
	}

	else
	{
		local_u8ErrorState=NULLPTR;
	}
	return local_u8ErrorState;

}

uint8t USART_u8SendSyncByte(uint8t copy_u8Data)
{
	/*Wait Buffer To be Empty*/
	uint8t local_u8ErrorState=OK;

	uint32t local_u32Timeout=TIMEOUT;
	while((((UCSRA>>UCSRA_UDRE)&1)==0) &&local_u32Timeout>0 )
	{
		local_u32Timeout--;
	}

	if(local_u32Timeout==0)
	{
		local_u8ErrorState=BUSYFUNC_ERR;
	}
	else
	{
		UDR=(uint8t)copy_u8Data;

	}
	return  local_u8ErrorState;



}
uint8t USART_u8ReceiveSyncByte(uint8t *copy_pu8Data)
{
	uint8t local_u8ErrorState=OK;
	uint32t local_u32Timeout=TIMEOUT;

	if(copy_pu8Data!=NULL)
	{

		/*Wait for Receiving Data*/

		while(((UCSRA >>UCSRA_RXC )&1)==0 && local_u32Timeout>0 )
		{
			local_u32Timeout--;
		}

		if(local_u32Timeout==0)
		{
			local_u8ErrorState=BUSYFUNC_ERR;
		}
		else
		{
			*copy_pu8Data=UDR;

		}



	}

	else
	{
		local_u8ErrorState=NULLPTR;
	}
	return local_u8ErrorState;

}
uint8t USART_u8SendStringBuffer(const char *copy_charString)
{
	uint8t local_u8ErrorState=OK;
	uint16t local_u16Counter=0;
		if(copy_charString==NULL)
		{
			local_u8ErrorState=NULLPTR;

		}

		else
		{
			while(copy_charString[local_u16Counter] !='\0')
			{
				local_u8ErrorState=USART_u8SendSyncByte(copy_charString[local_u16Counter]);
				if(local_u8ErrorState!=OK)
				{
					break;
				}
				local_u16Counter++;
			}

		}

		return local_u8ErrorState;
}


uint8t USART_u8SendBufferSync(const uint8t * copy_pu8DataBuffer,uint8t copy_u8Size)
{
	uint8t local_u8ErrorState=OK;
	uint8t local_u8Counter;
	if(copy_pu8DataBuffer==NULL)
	{
		local_u8ErrorState=NULLPTR;

	}
	else if(copy_u8Size==0)
	{
		local_u8ErrorState=NOK;
	}
	else
	{
		for(local_u8Counter=0;local_u8Counter<copy_u8Size;local_u8Counter++)
		{
			local_u8ErrorState=USART_u8SendSyncByte(copy_pu8DataBuffer[local_u8Counter]);
			if(local_u8ErrorState!=OK)
			{
				break;
			}
		}
	}

	return local_u8ErrorState;
}
uint8t USART_u8ReceiveBufferSync( uint8t * copy_pu8DataBuffer,uint8t copy_u8Size)
{
	uint8t local_u8ErrorState=OK;
	uint8t local_u8Counter;
	if(copy_pu8DataBuffer==NULL)
	{
		local_u8ErrorState=NULLPTR;

	}
	else if(copy_u8Size==0)
	{
		local_u8ErrorState=NOK;
	}
	else
	{
		for(local_u8Counter=0;local_u8Counter<copy_u8Size;local_u8Counter++)
		{
			local_u8ErrorState=USART_u8ReceiveSyncByte(&copy_pu8DataBuffer[local_u8Counter]);
			if(local_u8ErrorState!=OK)
			{
				break;
			}
		}
	}

	return local_u8ErrorState;
}

uint8t USART_u8SendBufferAsync( uint8t * copy_pu8DataBuffer,uint8t copy_u8Size,void(*copy_pvNotification)(void))
{
	uint8t local_u8ErrorState=OK;

	if((copy_pu8DataBuffer==NULL)|| (copy_pvNotification==NULL))
	{
		local_u8ErrorState=NULLPTR;
	}
	else if(copy_u8Size==0)
	{
		local_u8ErrorState=NOK;
	}
	else if(global_u8ReentrantFlag==u8BUSY)
	{
		local_u8ErrorState=BUSYFUNC_ERR;
	}
	else
	{
		UCSRA|=(1<<UCSRA_TXC);     /* clear Tx flag */
		global_currentNode=0;
		global_u8ReentrantFlag=u8BUSY;
		global_u8Buffer=copy_pu8DataBuffer;
		global_u8SizeBuffer=copy_u8Size;
		global_pvNotification=copy_pvNotification;
		UDR=copy_pu8DataBuffer[0];

	}

	return local_u8ErrorState;

}

uint8t USART_u8ReceiveBuffeAsync( uint8t * copy_pu8DataBuffer,uint8t copy_u8Size,void(*copy_pvNotification)(void))
{
	uint8t local_u8ErrorState=OK;

		if((copy_pu8DataBuffer==NULL)|| (copy_pvNotification==NULL))
		{
			local_u8ErrorState=NULLPTR;
		}
		else if(copy_u8Size==0)
		{
			local_u8ErrorState=NOK;
		}
		else if(global_u8ReentrantFlag==u8BUSY)
		{
			local_u8ErrorState=BUSYFUNC_ERR;
		}
		else
		{
			UCSRA|=(1<<UCSRA_TXC);     /* clear Tx flag */
			global_currentNode=0;
			global_u8ReentrantFlag2=u8BUSY;
			global_u8Buffer=copy_pu8DataBuffer;
			global_u8SizeBuffer=copy_u8Size;
			global_pvNotification=copy_pvNotification;
			UDR=copy_pu8DataBuffer[0];

		}

		return local_u8ErrorState;
}

uint8t USART_u8EnableINT(USART_IntSrc IntSrc)
{
	uint8t local_u8ErrorState=OK;

	if(IntSrc>UDRE)
	{
		local_u8ErrorState=NOK;
	}
	else
	{
		switch(IntSrc)
		{
			case TX :		UCSRB |=(1<<UCSRB_TXCIE); break;
			case RX:		UCSRB|=(1<<UCSRB_RXCIE);break;
			case UDRE:  UCSRB|=(1<<UCSRB_UDRIE);break;
			default: break;
		}
	}

	return local_u8ErrorState;

}
uint8t USART_u8DisableINT(USART_IntSrc IntSrc)
{
	uint8t local_u8ErrorState=OK;

	if(IntSrc>UDRE)
	{
		local_u8ErrorState=NOK;
	}
	else
	{
		switch(IntSrc)
		{
			case TX :		UCSRB &=~(1<<UCSRB_TXCIE); break;
			case RX:		UCSRB&=~(1<<UCSRB_RXCIE);break;
			case UDRE:  UCSRB&=~(1<<UCSRB_UDRIE);break;
			default: break;
		}
	}

	return local_u8ErrorState;

}

void __vector_15(void)__attribute__((signal));
void __vector_15(void)
{
	global_currentNode++;
	if(global_currentNode<global_u8SizeBuffer)
	{
		UDR=global_u8Buffer[global_currentNode];

	}
	else
	{
		global_u8ReentrantFlag=u8IDLE;
		/**Disbale Interrupt**/
		UCSRB &=~(1<<UCSRB_TXCIE);

		if(global_pvNotification!=NULL)
		{

			global_pvNotification();
		}
	}
}
