/*
 * Timer_prog.c
 *
 *  Created on: Nov 2, 2026
 *      Author: hp
 */

#include "StdLib.h"
#include  "ErrorStates.h"
#include "BIT_MATH.h"


#include "Timer_interface.h"
#include "Timer_cfg.h"
#include "Timer_pvt.h"
#include "Timer_reg.h"



static void(*TIMER_apfglobalCallBacks[8])(void)={NULL};

void TIMER0_voidInit(void)
{
#if TIMER0_u8MODE ==u8NORMAL_MODE

	/*Set Normal Mode */
	TCCR0&=~(1<<TCCR0_WGM00);
	TCCR0&=~(1<<TCCR0_WGM01);

	TCNT0=TIMER0_u8PRELOADVAL;

	/*Enable OVF Interrupt*/
	TIMSK&=~(1<<TIMSK_OCIE0);
	TIMSK|=(1<<TIMSK_TOIE0);


#elif TIMER0_u8MODE==u8CTC_MODE

	/*Set CTC Mode */
	TCCR0|=(1<<TCCR0_WGM01);
	TCCR0&=~(1<<TCCR0_WGM00);

	/*Configure CTC output Mode */

	TCCR0 &=~(TIMER0_CTCOUTPUTMASK<<TCCR0_COM00);
	TCCR0 |=(TIMER0_u8CTCOUTMODE<<TCCR0_COM00);

	/*SET OCR0 VAl*/
	OCR0=TIMER0_CTCVAL;

	/*Enable CTC Interrupt*/
	TIMSK&=~(1<<TIMSK_TOIE0);
	TIMSK|=(1<<TIMSK_OCIE0);


#elif TIMER0_u8MODE==u8PHASECORRECT_MODE

	/*Set Phase  Correct mode*/
	TCCR0 |=(1<<TCCR0_WGM00);
	TCCR0 &=~(1<<TCCR0_WGM01);

	/*Configure Fast PWM output Mode */

	TCCR0 &=~(TIMER0_CTCOUTPUTMASK<<TCCR0_COM00);
	TCCR0 |=(TIMER0_u8PHASECORRECTOUTMODE<<TCCR0_COM00);

	/*SET OCR0 VAL*/
	OCR0=TIMER0_u8PHASECORRECTCOMPVAL;

	/*Disable CTC Interrupt & OVF Interrupt*/
	TIMSK &= ~(1<<TIMSK_TOIE0);
	TIMSK &= ~(1<<TIMSK_OCIE0);

#elif TIMER0_u8MODE==u8FASTPWM_MODE

	/*Set Fast PWM mode*/
	TCCR0 |=(1<<TCCR0_WGM00);
	TCCR0 |=(1<<TCCR0_WGM01);

	/*Configure Fast PWM output Mode */

	TCCR0 &=~(TIMER0_CTCOUTPUTMASK<<TCCR0_COM00);
	TCCR0 |=(TIMER0_u8FPWMOUTMODE<<TCCR0_COM00);

	/*SET OCR0 VAL*/
	OCR0=TIMER0_u8FPWMCOMPVAL;

	/*Disable CTC Interrupt & OVF Interrupt*/
	TIMSK &= ~(1<<TIMSK_TOIE0);
	TIMSK &= ~(1<<TIMSK_OCIE0);


#endif

	/*Set Prescalar & Start Timer */
	TCCR0 &=~(TIMER0_PRESCALARMASK<<TCCR0_CS00);
	TCCR0|=(TIMER0_u8PRESCALAR<<TCCR0_CS00);


}

void TIMER0_voidSetOCRVal(uint8t copy_u8OCRVal)
{
	OCR0=copy_u8OCRVal;

}

void TIMER0_voidStopTimer(void)
{
	/*Stop Timer Disable  Prescalar*/
	TCCR0 &=~(TIMER0_PRESCALARMASK<<TCCR0_CS00);

}

void TIMER0_voidStartTimer(void)
{
	TCCR0 &=~(TIMER0_PRESCALARMASK<<TCCR0_CS00);
	TCCR0|=(TIMER0_u8PRESCALAR<<TCCR0_CS00);

}


void TIMER0_voidSetPreloadval(uint8t copy_u8PreloadVal)
{
	TCNT0=copy_u8PreloadVal;

}



uint8t  TIMER0_u8Init(const TIMER0_Config_t * copy_pTImer0Config)
{
	uint8t local_u8ErrorState=OK;

	if(copy_pTImer0Config==NULL)
	{
		local_u8ErrorState=NULLPTR;
	}
	else if((copy_pTImer0Config->WFGmode >u8PHCORRECT)  ||(copy_pTImer0Config->PrescalarVal>u8_EXTSRCRISING))

	{
		local_u8ErrorState=NOK;
	}
	else
	{
		if(copy_pTImer0Config->WFGmode ==u8NORMAL)
		{
			/*Set Normal Mode */
			TCCR0&=~(1<<TCCR0_WGM00);
			TCCR0&=~(1<<TCCR0_WGM01);

			/*Enable OVF Interrupt*/
			TIMSK&=~(1<<TIMSK_OCIE0);
			TIMSK|=(1<<TIMSK_TOIE0);

		}

		else if(copy_pTImer0Config->WFGmode==u8CTC)
		{
			if( (copy_pTImer0Config->CTCOutMode>u8_CTCSET0CR0))
			{
				local_u8ErrorState=NOK;

			}
			else
			{
				/*Set CTC Mode */
				TCCR0|=(1<<TCCR0_WGM01);
				TCCR0&=~(1<<TCCR0_WGM00);

				/*Configure CTC output Mode */

				TCCR0 &=~(TIMER0_CTCOUTPUTMASK<<TCCR0_COM00);
				TCCR0 |=(copy_pTImer0Config->CTCOutMode<<TCCR0_COM00);

				/*Enable CTC Interrupt*/
				TIMSK&=~(1<<TIMSK_TOIE0);
				TIMSK|=(1<<TIMSK_OCIE0);
			}
		}

		else if(copy_pTImer0Config->WFGmode ==u8FASTPWM)
		{

			if( (copy_pTImer0Config->FPWMOutMode>u8_FPWMINVERTING))
			{
				local_u8ErrorState=NOK;

			}
			else
			{
				/*Set Fast PWM mode*/
				TCCR0 |=(1<<TCCR0_WGM00);
				TCCR0 |=(1<<TCCR0_WGM01);

				/*Configure Fast PWM output Mode */

				TCCR0 &=~(TIMER0_CTCOUTPUTMASK<<TCCR0_COM00);
				TCCR0 |=(copy_pTImer0Config->FPWMOutMode<<TCCR0_COM00);

				/*Disable CTC Interrupt & OVF Interrupt*/
				TIMSK &= ~(1<<TIMSK_TOIE0);
				TIMSK &= ~(1<<TIMSK_OCIE0);
			}

		}

		else if(copy_pTImer0Config->WFGmode ==u8PHCORRECT)
		{


			if( (copy_pTImer0Config->PHCOROutMode>u8_PHMINVERTING))
			{
				local_u8ErrorState=NOK;

			}
			else
			{
				/*Set Phase  Correct mode*/
				TCCR0 |=(1<<TCCR0_WGM00);
				TCCR0 &=~(1<<TCCR0_WGM01);

				/*Configure Fast PWM output Mode */

				TCCR0 &=~(TIMER0_CTCOUTPUTMASK<<TCCR0_COM00);
				TCCR0 |=(copy_pTImer0Config->PHCOROutMode<<TCCR0_COM00);

				/*Disable CTC Interrupt & OVF Interrupt*/
				TIMSK &= ~(1<<TIMSK_TOIE0);
				TIMSK &= ~(1<<TIMSK_OCIE0);
			}

		}

		/*Set Prescalar & Start Timer */
		if(local_u8ErrorState==OK)
		{
			TCCR0 &=~(TIMER0_PRESCALARMASK<<TCCR0_CS00);
			TCCR0|=(copy_pTImer0Config->PrescalarVal<<TCCR0_CS00);
		}


	}

	return  local_u8ErrorState;

}


#if (TIMER0_u8MODE == u8FASTPWM_MODE) || (TIMER0_u8MODE == u8PHASECORRECT_MODE)

void TIMER0_voidSetDutyCycle(uint8t copy_u8DutyCycle)
{
	if(copy_u8DutyCycle<=100)
	{
		uint8t local_u8CompVal=(uint8t)(((uint16t)copy_u8DutyCycle*255)/100);

# if TIMER0_u8MODE ==u8FASTPWM_MODE

#if TIMER0_u8FPWMOUTMODE==u8NONINVERTING
		OCR0=local_u8CompVal;

#elif   TIMER0_u8FPWMOUTMODE==u8INVERTING
		OCR0=255-local_u8CompVal;
#endif

#elif  TIMER0_u8MODE ==u8PHASECORRECT_MODE
#if TIMER0_u8PHASECORRECTOUTMODE==u8NONINVERTING
		OCR0=local_u8CompVal;

#elif   TIMER0_u8PHASECORRECTOUTMODE==u8INVERTING
		OCR0=255-local_u8CompVal;
#endif
#endif

	}

}
#endif

uint8t TIMER0_u8ReadTimer(uint8t * copy_pu8Result)
{
	uint8t local_u8ErrorState=OK;

	if(copy_pu8Result==NULL)
	{
		local_u8ErrorState=NULLPTR;
	}

	else
	{
		*copy_pu8Result=TCNT0;
	}

	return  local_u8ErrorState;

}


/*--------------------------------------------TIMER 1------------------------------------------------------------------------------------------------*/

uint8t  TIMER1_u8Init(const TIMER1_Config_t * copy_pTImer1Config)
{
	uint8t local_u8ErrorState=OK;

	if(copy_pTImer1Config==NULL)
	{
		local_u8ErrorState=NULLPTR;
	}
	else if(copy_pTImer1Config->WFGmode>TIMER1_u8WGM_FASTPWM_OCR1A ||
			copy_pTImer1Config->WFGmode==RESERVEBIT ||copy_pTImer1Config->PrescalarVal>u8_EXTSRCRISING )
	{
		local_u8ErrorState=NOK;

	}
	else
	{
		if(copy_pTImer1Config->WFGmode==TIMER1_u8WGM_NORMAL)
		{
			/*Set Normal Mode*/
			TCCR1A&=~(0b11<<TCCR1A_WGM10);
			TCCR1B&=~(0b11<<TCCR1B_WGM12);

			/*Enable OVF Interrupt*/
			TIMSK|=(1<<TIMSK_TOIE1);
			TIMSK&=~(1<<TIMSK_OCIE1A);
			TIMSK&=~(1<<TIMSK_OCIE1B);
			TIMSK &= ~(1<<TIMSK_TICIE1);


		}

		else if(copy_pTImer1Config->WFGmode==TIMER1_u8WGM_PWM_PHASE_10BIT)
		{
			if( (copy_pTImer1Config->PHCOROutMode>u8_PHMINVERTING))
			{
				local_u8ErrorState=NOK;

			}
			else
			{


				TCCR1A&=~(0b11<<TCCR1A_WGM10);
				TCCR1B&=~(0b11<<TCCR1B_WGM12);
				TCCR1A|=(0b11<<TCCR1A_WGM10);

				TIMSK &= ~(1<<TIMSK_TOIE1);
				TIMSK &= ~(1<<TIMSK_OCIE1A);
				TIMSK &= ~(1<<TIMSK_OCIE1B);
				TIMSK &= ~(1<<TIMSK_TICIE1);

				TCCR1A &= ~(0b11 << TCCR1A_COM1A0);
				TCCR1A |= (copy_pTImer1Config->PHCOROutMode << TCCR1A_COM1A0);
				TCCR1A &= ~(0b11 << TCCR1A_COM1B0);
				TCCR1A |= (copy_pTImer1Config->PHCOROutMode << TCCR1A_COM1B0);

			}


		}
		else if(copy_pTImer1Config->WFGmode==TIMER1_u8WGM_FASTPWM_ICR1)
		{
			if( (copy_pTImer1Config->FPWMOutMode>u8_FPWMINVERTING))
			{
				local_u8ErrorState=NOK;

			}
			else
			{
				TCCR1A&=~(0b11<<TCCR1A_WGM10);
				TCCR1B&=~(0b11<<TCCR1B_WGM12);

				TCCR1A|=(0b10<<TCCR1A_WGM10);
				TCCR1B|=(0b11<<TCCR1B_WGM12);


				TIMSK &= ~(1<<TIMSK_TOIE1);
				TIMSK &= ~(1<<TIMSK_OCIE1A);
				TIMSK &= ~(1<<TIMSK_OCIE1B);
				TIMSK &= ~(1<<TIMSK_TICIE1);

				TCCR1A &= ~(0b11 << TCCR1A_COM1A0);
				TCCR1A |= (copy_pTImer1Config->FPWMOutMode << TCCR1A_COM1A0);
				TCCR1A &= ~(0b11 << TCCR1A_COM1B0);
				TCCR1A |= (copy_pTImer1Config->FPWMOutMode << TCCR1A_COM1B0);

			}


		}
		else if(copy_pTImer1Config->WFGmode==TIMER1_u8WGM_FASTPWM_10BIT)
		{

			if( (copy_pTImer1Config->FPWMOutMode>u8_FPWMINVERTING))
			{
				local_u8ErrorState=NOK;

			}
			else
			{
				TCCR1A&=~(0b11<<TCCR1A_WGM10);
				TCCR1B&=~(0b11<<TCCR1B_WGM12);
				TCCR1A|=(0b11<<TCCR1A_WGM10);
				TCCR1B|=(0b01<<TCCR1B_WGM12);

				TIMSK &= ~(1<<TIMSK_TOIE1);
				TIMSK &= ~(1<<TIMSK_OCIE1A);
				TIMSK &= ~(1<<TIMSK_OCIE1B);
				TIMSK &= ~(1<<TIMSK_TICIE1);

				TCCR1A &= ~(0b11 << TCCR1A_COM1B0);
				TCCR1A |= (copy_pTImer1Config->FPWMOutMode << TCCR1A_COM1B0);

				TCCR1A &= ~(0b11 << TCCR1A_COM1A0);
				TCCR1A |= (copy_pTImer1Config->FPWMOutMode << TCCR1A_COM1A0);
			}

		}

		if(local_u8ErrorState==OK)
		{
			/*Set Prescalar & Start Timer */
			TCCR1B &=~(TIMER1_PRESCALARMASK<<TCCR1B_CS10);
			TCCR1B|=(copy_pTImer1Config->PrescalarVal<<TCCR1B_CS10);
		}
		else
		{

		}


	}

	return  local_u8ErrorState;

}


void TIMER1_voidInit(void)
{
#if TIMER1_u8MODE==u8NORMAL_MOD

	/*Set Normal Mode*/
	TCCR1A&=~(0b11<<TCCR1A_WGM10);
	TCCR1B&=~(0b11<<TCCR1B_WGM12);

	/*Enable OVF Interrupt*/
	TIMSK&=~(1<<TIMSK_OCIE1A);
	TIMSK&=~(1<<TIMSK_OCIE1B);
	TIMSK|=(1<<TIMSK_TOIE1);
	TIMSK &= ~(1<<TIMSK_TICIE1);

	TCNT1=TIMER1_u8PRELOADVAL;

#endif

	/*Set Prescalar & Start Timer */
	TCCR1B &=~(TIMER1_PRESCALARMASK<<TCCR1B_CS10);
	TCCR1B|=(TIMER1_u8PRESCALAR<<TCCR1B_CS10);

}


void TIMER1_voidSetOCR1A(uint16t copy_u16OCR1A)
{
	OCR1A=copy_u16OCR1A;

}

void TIMER1_voidDisableICUINT(void)
{
	/*Disbale ICU INT*/
	TIMSK&=~(1<<TIMSK_TICIE1);

}
uint8t TIMER1_u8ReadTimer(uint16t * copy_pu16Result)
{
	uint8t local_u8ErrorState=OK;

	if(copy_pu16Result==NULL)
	{
		local_u8ErrorState=NULLPTR;
	}

	else
	{
		*copy_pu16Result=TCNT1;
	}

	return  local_u8ErrorState;

}

void TIMER1_voidSetTop(uint16t  copy_u16TopVal)
{
	ICR1=copy_u16TopVal;
}

void TIMER1_voidStartTimer(void)
{
	/*Set Prescalar & Start Timer */
	TCCR1B &=~(TIMER1_PRESCALARMASK<<TCCR1B_CS10);
	TCCR1B|=(TIMER1_u8PRESCALAR<<TCCR1B_CS10);

}

uint8t TIMER1_u8ChangeICUSesnseCntrl(TIMER1_ICUSENSECNTRL_t copy_ICUSenseCntrl)
{
	uint8t local_u8ErrorState=OK;
	if(copy_ICUSenseCntrl>u8TIM1RISINGEDGE)
	{
		local_u8ErrorState=NOK;
	}
	else
	{
		switch(copy_ICUSenseCntrl)
		{
		case u8TIM1FALLINGEDGE:TCCR1B &=~(1<<TCCR1B_ICES1); break;
		case u8TIM1RISINGEDGE:	TCCR1B |=(1<<TCCR1B_ICES1); break;
		default:local_u8ErrorState=NOK;break;

		}
	}
	return  local_u8ErrorState;

}

uint8t TIMER1_voidICUHWInit(TIMER_Prescalar_t copy_Prescalar)
{
	uint8t local_u8ErrorState=OK;

	if(copy_Prescalar>u8_EXTSRCRISING)
	{
		local_u8ErrorState=NOK;
	}
	else
	{
		/*Set Normal Mode (Any Mode Except ICR1 is Not Top)*/
		TCCR1A&=~(0b11<<TCCR1A_WGM10);
		TCCR1B&=~(0b11<<TCCR1B_WGM12);

		/*Enable ICU Noise Detector*/
		TCCR1B |=(1<<TCCR1B_ICNC1);

		/*Configure ICU Sense Control*/

#if (TIMER1_u8ICUSENSECNTRL==u8RISINGEDGE)

		TCCR1B |=(1<<TCCR1B_ICES1);

#elif (TIMER1_u8ICUSENSECNTRL==u8FALLINGEDGE)

		TCCR1B &=~(1<<TCCR1B_ICES1);

#else
#error Wrong Config

#endif

		/*Enable ICU INT*/
		TIMSK|=(1<<TIMSK_TICIE1);

		/*Enable OVF INT */
		TIMSK|=(1<<TIMSK_TOIE1);

		TIMSK &= ~(1<<TIMSK_OCIE1A);
		TIMSK &= ~(1<<TIMSK_OCIE1B);

		/*Set Prescalar & Start Timer */
		TCCR1B &=~(TIMER1_PRESCALARMASK<<TCCR1B_CS10);
		TCCR1B|=(copy_Prescalar<<TCCR1B_CS10);
	}

	return  local_u8ErrorState;

}

uint8t TIMER1_u8ReadICR1(uint16t * copy_pu16Result)
{
	uint8t local_u8ErrorState=OK;

	if(copy_pu16Result==NULL)
	{
		local_u8ErrorState=NULLPTR;
	}

	else
	{
		*copy_pu16Result=ICR1;
	}

	return  local_u8ErrorState;

}

/*-------------------------------------------------- All TImer Func-----------------------------------*/

uint8t TIMER_voidEnableINTSrc(INTSRc_t copy_INTsrc)
{
	uint8t local_u8ErrorState=OK;

	if(copy_INTsrc>TIMER2_CTC)
	{
		local_u8ErrorState=NOK;
	}

	else
	{
		TIMSK|=(1<<copy_INTsrc);

	}


	return  local_u8ErrorState;

}

uint8t TIMER_voidDisableINTSrc(INTSRc_t copy_INTsrc)
{
	uint8t local_u8ErrorState=OK;


	if(copy_INTsrc>TIMER2_CTC)
	{
		local_u8ErrorState=NOK;
	}

	else
	{
		TIMSK&=~(1<<copy_INTsrc);

	}


	return  local_u8ErrorState;

}


uint8t TIMER_voidSetCallBack(INTSRc_t copy_IntSource,void(*copy_pfCallback)(void))
{
	uint8t local_u8ErrorState=OK;
	if(copy_pfCallback==NULL)
	{
		local_u8ErrorState=NULLPTR;
	}

	else if( copy_IntSource>TIMER2_CTC )
	{
		local_u8ErrorState=NOK;
	}
	else
	{
		TIMER_apfglobalCallBacks[copy_IntSource]=copy_pfCallback;
	}

	return  local_u8ErrorState;
}



/*-------------------------------------------------- ISRs----------------------------------*/


/*Timer 1 ICU ISR */
void __vector_6(void)__attribute__((signal));
void __vector_6(void)
{
	if(TIMER_apfglobalCallBacks[TIMER1_ICU]!=NULL)
	{
		TIMER_apfglobalCallBacks[TIMER1_ICU]();
	}
}

/*Timer 1 OVF ISR */
void __vector_9(void)__attribute__((signal));
void __vector_9(void)
{
	if(TIMER_apfglobalCallBacks[TIMER1_OVF]!=NULL)
	{
		TIMER_apfglobalCallBacks[TIMER1_OVF]();
	}
}


/*TImer 0 CTC ISR*/
void __vector_10(void)__attribute__((signal));
void __vector_10(void)
{
	if(TIMER_apfglobalCallBacks[TIMER0_CTC]!=NULL)
	{
		TIMER_apfglobalCallBacks[TIMER0_CTC]()	;
	}

}

/*TImer 0 OVF ISR*/
void __vector_11(void)__attribute__((signal));
void __vector_11(void)
{
	if(TIMER_apfglobalCallBacks[TIMER0_OVF]!=NULL)
	{
		TIMER_apfglobalCallBacks[TIMER0_OVF]()	;
	}
}
