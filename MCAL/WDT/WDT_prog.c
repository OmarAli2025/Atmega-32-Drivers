/*
 * WDT_prog.c
 *
 *  Created on: Nov 6, 2026
 *      Author: hp
 */

#include "StdLib.h"
#include "ErrorStates.h"
#include "WDT_interface.h"
#include "WDT_reg.h"
#include  "WDT_cfg.h"
#include "WDT_pvt.h"

/**
 *@breif these
 *@prgma
 *@return
 */
void WDT_voidEnable(void)
{

	WDTCR|=(1<<WDTCR_WDE);
}

void WDT_voidDisable(void)
{
	WDTCR |= (1 << WDTCR_WDTOE) | (1 << WDTCR_WDE);
	WDTCR=0; /*Disable WDT*/

}


uint8t WDT_u8SetTime(WDTCfgTime_t copy_cfgTime)
{
	uint8t local_u8ErrorState=OK;

	if(copy_cfgTime>WDT_2_1s)
	{
		local_u8ErrorState=NOK;
	}

	else
	{

		uint8t local_u8Temp = (1 << WDTCR_WDE) |(copy_cfgTime << WDTCR_WDP0);

		WDTCR = (1 << WDTCR_WDTOE) | (1 << WDTCR_WDE);

		WDTCR = local_u8Temp;
	}
	return local_u8ErrorState;
}

void WDT_voidRefresh(void)
{
	__asm volatile("wdr");
}
