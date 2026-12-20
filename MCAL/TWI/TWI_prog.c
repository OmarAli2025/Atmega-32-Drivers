/*
 * TWI_prog.c
 *
 *  Created on: Nov 15, 2026
 *      Author: hp
 */

#include "StdLib.h"
#include "ErrorStates.h"
#include "BIT_MATH.h"

#include "TWI_Interface.h"
#include "TWI_cfg.h"
#include "TWI_pvt.h"
#include "TWI_reg.h"


uint8t TWI_u8MasterInit(uint8t copy_u8Address)
{
	uint8t local_u8ErrorState=OK;
	if(copy_u8Address>=u8RESERVEDADDRESS1)
	{
		local_u8ErrorState=NOK;
	}
	else
	{
		if(copy_u8Address!=0)
		{
			/*Set Address*/
			TWAR=copy_u8Address<<1;
		}
		else
		{
			/*Do no nothing*/
		}
		/*Set Master Clock*/
		TWSR&=~(0b11<<TWSR_TWPS0);
		TWSR|=(TWPSPRESCALAR<<TWSR_TWPS0);
		TWBR=TWBRPRESCALAR;

		/*Enable ACK*/
		TWCR|=(1<<TWCR_TWEA);

		/*Enable TWI*/
		TWCR|=(1<<TWCR_TWEN);

	}

	return local_u8ErrorState;

}

uint8t TWI_u8SlaveInit(uint8t copy_u8Address)
{
	uint8t local_u8ErrorState=OK;
	if(copy_u8Address>=u8RESERVEDADDRESS1 ||copy_u8Address==u8RESERVEDADDRESS2 )
	{
		local_u8ErrorState=NOK;
	}
	else
	{

		/*Set Address*/
		TWAR=copy_u8Address<<1;

		/*Enable ACK*/
		TWCR|=(1<<TWCR_TWEA);

		/*Enable TWI*/
		TWCR|=(1<<TWCR_TWEN);

	}

	return local_u8ErrorState;
}

uint8t TWI_u8StartCondSync(void)
{
	uint32t local_u32Timeout=TIMEOUT;
	uint8t local_u8ErrorState=OK;

	/*Send Start Condition*/
	TWCR|=(1<<TWCR_TWSTA);
	/*Clear Flag*/
	TWCR|=(1<<TWCR_TWINT);

	while(((TWCR >>TWCR_TWINT) &1)==0 &&local_u32Timeout!=0 )
	{

		local_u32Timeout--;
	}

	if(local_u32Timeout==0)
	{
		local_u8ErrorState=BUSYFUNC_ERR;
	}


	else if((TWSR &u8STATUSMUSK)==u8STARTCOND)
	{
		/*Start bit is Cleared At Next stage*/

	}
	else
	{
		local_u8ErrorState=NOK;
	}


	return local_u8ErrorState;

}

uint8t TWI_u8RepStartCondSync(void)
{
	uint32t local_u32Timeout=TIMEOUT;
	uint8t local_u8ErrorState=OK;

	/*Send Start Condition*/
	TWCR|=(1<<TWCR_TWSTA);
	/*Clear Flag*/
	TWCR|=(1<<TWCR_TWINT);

	while(((TWCR >>TWCR_TWINT) &1)==0 &&local_u32Timeout!=0 )
	{

		local_u32Timeout--;
	}

	if(local_u32Timeout==0)
	{
		local_u8ErrorState=BUSYFUNC_ERR;
	}


	else if((TWSR &u8STATUSMUSK)==u8REPSTARTCOND)
	{
		/*Start bit is Cleared At Next stage*/

	}
	else
	{
		local_u8ErrorState=NOK;
	}


	return local_u8ErrorState;

}

uint8t TWI_u8StopCondSync(void)
{
	uint32t local_u32Timeout=TIMEOUT;
	uint8t local_u8ErrorState=OK;

	/*Send Stop Condition*/
	TWCR|=(1<<TWCR_TWSTO);
	/*Clear Flag*/
	TWCR|=(1<<TWCR_TWINT);

	while(((TWCR >>TWCR_TWSTO) &1)==1 &&local_u32Timeout!=0 )
	{

		local_u32Timeout--;
	}

	if(local_u32Timeout==0)
	{
		local_u8ErrorState=BUSYFUNC_ERR;
	}

	else
	{
		/*No thing*/
	}


	return local_u8ErrorState;

}

uint8t  TWI_u8SendSlaveAddressWrite(uint8t copy_u8SLA)
{
	uint32t local_u32Timeout=TIMEOUT;
	uint8t local_u8ErrorState=OK;

	if(copy_u8SLA>=u8RESERVEDADDRESS1 ||copy_u8SLA==u8RESERVEDADDRESS2 )
	{
		local_u8ErrorState=NOK;
	}
	else
	{



		/*Set Slave Address with write*/
		TWDR=(copy_u8SLA<<1);
		/*Clear Flag*/
		TWCR=(1<<TWCR_TWINT)|(1<<TWCR_TWEN);

		while(((TWCR >>TWCR_TWINT) &1)==0 &&local_u32Timeout!=0 )
		{

			local_u32Timeout--;
		}

		if(local_u32Timeout==0)
		{
			local_u8ErrorState=BUSYFUNC_ERR;
		}


		else if((TWSR &u8STATUSMUSK)==u8SLAWACK)
		{
			/*Flag bit is Cleared At Next stage*/

		}
		else
		{
			local_u8ErrorState=NOK;
		}
	}


	return local_u8ErrorState;
}

uint8t  TWI_u8SendSlaveAddressRead(uint8t  copy_u8SLA)
{
	uint32t local_u32Timeout=TIMEOUT;
	uint8t local_u8ErrorState=OK;
	if(copy_u8SLA>=u8RESERVEDADDRESS1 ||copy_u8SLA==u8RESERVEDADDRESS2 )
	{
		local_u8ErrorState=NOK;
	}
	else
	{

		/*Set Slave Address with Read*/
		TWDR=(copy_u8SLA<<1)| (1<<0);
		/*Clear Flag*/
		TWCR=(1<<TWCR_TWINT)|(1<<TWCR_TWEN);

		while(((TWCR >>TWCR_TWINT) &1)==0 &&local_u32Timeout!=0 )
		{

			local_u32Timeout--;
		}

		if(local_u32Timeout==0)
		{
			local_u8ErrorState=BUSYFUNC_ERR;
		}


		else if((TWSR &u8STATUSMUSK)==u8SLARACK)
		{
			/*Flag bit is Cleared At Next stage*/

		}
		else
		{
			local_u8ErrorState=NOK;
		}
	}

	return local_u8ErrorState;
}

uint8t TWI_u8MasterWriteDataByte(uint8t copy_u8Data)
{
	uint8t local_u8ErrorState=OK;
	uint32t local_u32Timeout=TIMEOUT;

	TWDR=copy_u8Data;
	TWCR=(1<<TWCR_TWINT)|(1<<TWCR_TWEN);
	while(((TWCR >>TWCR_TWINT) &1)==0 &&local_u32Timeout!=0 )
	{

		local_u32Timeout--;
	}

	if(local_u32Timeout==0)
	{
		local_u8ErrorState=BUSYFUNC_ERR;
	}


	else if((TWSR &u8STATUSMUSK)==u8DATABYTESENDACK)
	{
		/*Flag bit is Cleared At Next stage*/

	}
	else
	{
		local_u8ErrorState=NOK;
	}


	return local_u8ErrorState;


}
uint8t TWI_u8MasterReadDataByte(uint8t * copy_u8Data)
{
	uint8t local_u8ErrorState=OK;
	uint32t local_u32Timeout=TIMEOUT;
	if(copy_u8Data==NULL)
	{
		local_u8ErrorState=NULLPTR;
	}
	else
	{



		TWCR=(1<<TWCR_TWINT)|(1<<TWCR_TWEA)|(1<<TWCR_TWEN);

		while(((TWCR >>TWCR_TWINT) &1)==0 &&local_u32Timeout!=0 )
		{

			local_u32Timeout--;
		}

		if(local_u32Timeout==0)
		{
			local_u8ErrorState=BUSYFUNC_ERR;
		}


		else if((TWSR &u8STATUSMUSK)==u8DATABYTERECIEVEDACK)
		{
			/*Read Bus*/
			*copy_u8Data=TWDR;

		}
		else
		{
			local_u8ErrorState=NOK;
		}
	}


	return local_u8ErrorState;

}

