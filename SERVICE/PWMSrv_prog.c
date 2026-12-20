/*
 * PWMSrv_prog.c
 *
 *  Created on: Nov 5, 2026
 *      Author: hp
 */
#include "StdLib.h"
#include "ErrorStates.h"
# include "Timer_interface.h"
#include "PWMSrv_Interface.h"
#include "PWMSrv_pvt.h"

#define FCPU 8000UL
# define PRESCALAR 8UL
# define TIMER1_OVFVAL 65536UL
# define CTCVAL					250UL
volatile static uint16t *global_pu16PeriodTime;
volatile static uint16t *global_pu16OnTime;
volatile static uint8t global_u8Counter;

static uint16t global_u16OVFnums;
static void(*global_Pfschdular)(void)=NULL;
static Periodicity_t global_Periodicity;

static void OVFUNC(void)
{
	global_u8Counter++;
}

static void ICUFUNC(void)
{
	volatile static uint8t  local_u8Counter=0;
	volatile static uint32t local_u32Read1=0,local_u32Read2=0,local_u32Read3=0;
	uint16t  local_u16Temp=0;

	local_u8Counter++;

	if(local_u8Counter==1)
	{
		TIMER1_u8ReadICR1(&local_u16Temp);
		local_u32Read1 =(uint32t)(local_u16Temp+((uint32t)global_u8Counter*TIMER1_OVFVAL));
		global_u8Counter=0;

	}
	else if(local_u8Counter==2)
	{
		TIMER1_u8ReadICR1(&local_u16Temp);
		local_u32Read2 =(uint32t)(local_u16Temp+((uint32t)global_u8Counter*TIMER1_OVFVAL));
		TIMER1_u8ChangeICUSesnseCntrl(u8TIM1FALLINGEDGE);

	}
	else
	{
		TIMER1_u8ReadICR1(&local_u16Temp);
		local_u32Read3=(uint32t)(local_u16Temp+((uint32t)global_u8Counter*TIMER1_OVFVAL));

		TIMER_voidDisableINTSrc(TIMER1_ICU);
		TIMER_voidDisableINTSrc(TIMER1_OVF);

		*global_pu16PeriodTime=(uint16t)(((uint32t)(local_u32Read2-local_u32Read1) * PRESCALAR*1000UL)/FCPU);
		*global_pu16OnTime=(uint16t)(((uint32t)(local_u32Read3-local_u32Read2) * PRESCALAR*1000UL)/FCPU);

		local_u8Counter = 0;

	}

}


static void SChedularFunc(void)
{
	static uint16t local_u16Counter=0;
	local_u16Counter++;
	if(local_u16Counter==global_u16OVFnums)
	{
		local_u16Counter=0;

		if(global_Pfschdular!=NULL)
		{

			global_Pfschdular();
		}

		if(global_Periodicity==u8APERIODIC)
		{
			TIMER_voidDisableINTSrc(TIMER0_CTC);
		}

		else
		{

		}

	}


}

uint8t PWMSrv_u8SetPWM(uint16t copy_u16PeriodTIme,uint16t copy_u16OnTIme)
{
	uint8t local_u8ErrorState=OK;

	if((copy_u16PeriodTIme > 0) && 	(copy_u16OnTIme > 0) &&(copy_u16OnTIme < copy_u16PeriodTIme))
	{
		uint16t local_PeriodTick=(uint16t)(((uint32t)copy_u16PeriodTIme*FCPU)/PRESCALAR);
		uint16t local_OnTick=(uint16t)(((uint32t)copy_u16OnTIme*FCPU)/PRESCALAR);

		TIMER1_Config_t local_TImer1Config={.WFGmode=TIMER1_u8WGM_FASTPWM_ICR1,.PrescalarVal
				=u8_SYSTDIV8,.CTCOutMode=u8_CTCNOACTON, .FPWMOutMode=u8_FPWMNONINVERTING , .PHCOROutMode=u8_PHNOACTON };

		TIMER1_voidSetTop(local_PeriodTick-1);
		TIMER1_voidSetOCR1A(local_OnTick-1);
		local_u8ErrorState=TIMER1_u8Init(&local_TImer1Config);
	}

	else
	{
		local_u8ErrorState=NOK;

	}

	return local_u8ErrorState;


}

uint8t PWMSrv_u8GetPWM( uint16t* copy_pu16PeriodTIme,  uint16t* copy_pu16OnTIme)
{
	uint8t local_u8ErrorState=OK;
	global_u8Counter=0;
	if(copy_pu16PeriodTIme==NULL||copy_pu16OnTIme==NULL)
	{
		local_u8ErrorState=NULLPTR;
	}

	else
	{
		global_pu16PeriodTime=copy_pu16PeriodTIme;
		global_pu16OnTime=copy_pu16OnTIme;
		local_u8ErrorState=TIMER_voidSetCallBack(TIMER1_OVF,OVFUNC);
		if(local_u8ErrorState==OK)
		{
			local_u8ErrorState=TIMER_voidSetCallBack(TIMER1_ICU,ICUFUNC);

		}
		if(local_u8ErrorState==OK)
		{
			TIMER1_voidICUHWInit(u8_SYSTDIV8);

		}
		else
		{

		}

	}
	return local_u8ErrorState;

}

uint8t PWMSrv_u8msSchedular(void (*copy_PFunc)(void),uint16t copy_u16MsTime,Periodicity_t copy_periodicity)
{
	uint8t local_u8ErrorState=OK;

	if(copy_PFunc==NULL)
	{
		local_u8ErrorState=NULLPTR;
	}
	else if(copy_periodicity>u8APERIODIC)
	{
		local_u8ErrorState=NOK;

	}
	else
	{
		global_Pfschdular=copy_PFunc;
		global_Periodicity=copy_periodicity;
		global_u16OVFnums=(uint16t)(((uint32t)copy_u16MsTime*FCPU)/(uint32t)(CTCVAL*PRESCALAR));
		local_u8ErrorState=TIMER_voidSetCallBack(TIMER0_CTC,SChedularFunc);

		if(local_u8ErrorState==OK)
		{
			TIMER0_Config_t local_TImer0Config={.WFGmode=u8CTC,  .CTCOutMode=u8_CTCNOACTON, .FPWMOutMode=
					u8_FPWMNOACTON , .PHCOROutMode=u8_PHNOACTON , .PrescalarVal=u8_SYSTDIV8};

			TIMER0_voidSetOCRVal(CTCVAL);
			local_u8ErrorState=TIMER0_u8Init(&local_TImer0Config);
		}

	}


	return local_u8ErrorState;

}
