/*
 * Ultrasonic_prog.c
 *
 *  Created on: Nov 7, 2026
 *      Author: hp
 */

# include "StdLib.h"
#include "ErrorStates.h"
#include "DIO_interface.h"
#include "Timer_interface.h"

#include "Ultrasonic_interface.h"
#include "Ultrasonic_pvt.h"
#include "Ultrasonic_cfg.h"

#include <util/delay.h>


#define FCPU 8000UL
# define PRESCALAR 8UL
# define SOUNDSPEEDDIV2 17UL
static volatile uint16t * global_pu16Distance=NULL;
static volatile uint8t 		global_u8OVFnums;


static  void ICUFUNC(void)
{
	static volatile  uint8t local_u8counter=0;
	static volatile  uint16t local_u16Read1=0;
	static volatile  uint16t local_u16Read2=0;

	local_u8counter++;
	if(local_u8counter==1)
	{
		TIMER1_u8ReadICR1(&local_u16Read1);
		TIMER1_u8ChangeICUSesnseCntrl(u8TIM1FALLINGEDGE);
	}

	else if(local_u8counter==2)
	{
		TIMER_voidDisableINTSrc(TIMER1_ICU);
		local_u8counter=0;
		TIMER1_u8ReadICR1(&local_u16Read2);

		*global_pu16Distance=((uint32t)(local_u16Read2-local_u16Read1)*PRESCALAR*SOUNDSPEEDDIV2)/(FCPU);

	}
	else
	{
		local_u8counter=0;
	}

}

static void OVFFUNC(void)
{
	global_u8OVFnums++;
}


uint8t ULTRASONIC_u8GetDistance(uint16t * copy_pu16Distance,uint8t copy_u8TrigPin,uint8t Copy_u8TrigPort)
{
	uint8t local_u8ErrorState=OK;

	if(copy_pu16Distance==NULL)
	{
		local_u8ErrorState=NULLPTR;
	}
	else
	{
		global_pu16Distance=copy_pu16Distance;

		local_u8ErrorState=TIMER_voidSetCallBack(TIMER1_OVF,OVFFUNC);
		if(local_u8ErrorState==OK)
		{
			TIMER_voidSetCallBack(TIMER1_ICU,ICUFUNC);
			local_u8ErrorState=TIMER_voidSetCallBack(TIMER1_OVF,OVFFUNC);

			TIMER1_voidICUHWInit(u8_SYSTDIV8);

			DIO_u8SetPinValue(Copy_u8TrigPort,copy_u8TrigPin,DIO_u8LOW);
			DIO_u8SetPinValue(Copy_u8TrigPort,copy_u8TrigPin,DIO_u8HIGH);
			_delay_us(10);
			DIO_u8SetPinValue(Copy_u8TrigPort,copy_u8TrigPin,DIO_u8LOW);

		}

	}

	return local_u8ErrorState;
}
