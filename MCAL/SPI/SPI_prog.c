/*
 * SPI_prog.c
 *
 *  Created on: Nov 12, 2026
 *      Author: hp
 */

#include "StdLib.h"
#include "ErrorStates.h"

#include "SPI_interface.h"
#include "SPI_cfg.h"
#include "SPI_pvt.h"
#include "SPI_reg.h"

void SPI_voidInit(void)
{
#if SPI_u8Mode ==u8MASTER

	/*Set Master*/
	SPCR=(1<<SPCR_MSTR);

	/*Set SPI SPeed*/
	SPSR&=~(1<<SPSR_SPI2X);
	SPCR&=~(0b11<<SPCR_SPR0);
	SPCR|=(SPI_u8SPEED<<SPCR_SPR0);


#elif SPI_u8Mode==u8SLAVE

	/*Set Slave*/

	SPCR&=~(1<<SPCR_MSTR);


#else
#error Wrong Config

#endif
/*Set clock polarity*/
#if SPI_CPOLCONFIG ==u8RAISGFALLG

	SPCR &=~(1<<SPCR_CPOL);

#elif SPI_CPOLCONFIG ==u8FALLGRAISG

	SPCR |=(1<<SPCR_CPOL);

#else
#error Wrong Config


#endif

	/*Set clock phase*/

#if SPI_CPHACONFIG ==u8SAMPSETUP

	SPCR &=~(1<<SPCR_CPHA);

#elif SPI_CPHACONFIG ==u8SETUPSAMP

	SPCR |=(1<<SPCR_CPHA);

#else
#error Wrong Config


#endif

	/*Enable SPI*/
	SPCR |=(1<<SPCR_SPE);


}



uint8t SPI_u8SyncTranscerive(uint8t copy_u8Data)
{
	uint8t local_u8Data;

	SPDR=copy_u8Data;

#if SPI_u8Mode==u8MASTER

	uint32t local_u32Counter=TIMEOUT;

	while(((SPSR>>SPSR_SPIF)&1)==0 && local_u32Counter>0)
	{
		local_u32Counter--;
	}

	if(((SPSR>>SPSR_SPIF)&1)==0)
	{
		local_u8Data=0xFF;   /* timeout */
	}
	else
	{
		local_u8Data=SPDR;
	}

#else

	/* Slave: wait until the master clocks the byte */
	while(((SPSR>>SPSR_SPIF)&1)==0);
	local_u8Data=SPDR;

#endif

	return local_u8Data;
}
