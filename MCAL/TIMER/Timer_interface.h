/*
 * Timer_interface.h
 *
 *  Created on: Nov 2, 2026
 *      Author: hp
 */

#ifndef TIMER_INTERFACE_H_
#define TIMER_INTERFACE_H_

typedef enum
{
	u8TIM1FALLINGEDGE,
	u8TIM1RISINGEDGE

}TIMER1_ICUSENSECNTRL_t;

typedef enum
{
	TIMER0_OVF=0,
	TIMER0_CTC=1,
	TIMER1_OVF=2,
	TIMER1_CTCB=3,
	TIMER1_CTCA=4,
	TIMER1_ICU=5,
	TIMER2_OVF=6,
	TIMER2_CTC=7

}INTSRc_t;

typedef enum
{
	u8NORMAL,
	u8CTC,
	u8FASTPWM,
	u8PHCORRECT

}TIMER0_WFGMode_t;


typedef enum
{
	u8_STOPTIMER,
	u8_SYSTCLOCK,
	u8_SYSTDIV8,
	u8_SYSTDIV64,
	u8_SYSTDIV256,
	u8_SYSTDIV1024,
	u8_EXTSRCEFALLING,
	u8_EXTSRCRISING

}TIMER_Prescalar_t;

typedef enum
{
	u8_CTCNOACTON,
	u8_CTCTOGGLE0CR0,
	u8_CTCLEAR0CR0,
	u8_CTCSET0CR0

}TIMER_CTCOutMode_t;

typedef enum
{
	u8_FPWMNOACTON,
	u8_FPWMNONINVERTING=2,
	u8_FPWMINVERTING

}TIMER_FPWMOutMode_t;

typedef enum
{
	u8_PHNOACTON,
	u8_PHMNONINVERTING=2,
	u8_PHMINVERTING

}TIMER_PHCOROutMode_t;


typedef struct
{
	TIMER0_WFGMode_t WFGmode;
	TIMER_CTCOutMode_t CTCOutMode;
	TIMER_Prescalar_t  PrescalarVal;
	TIMER_FPWMOutMode_t  FPWMOutMode ;
	TIMER_PHCOROutMode_t PHCOROutMode;

}TIMER0_Config_t;



typedef enum
{
	TIMER1_u8WGM_NORMAL,
	TIMER1_u8WGM_PWM_PHASE_8BIT,
	TIMER1_u8WGM_PWM_PHASE_9BIT,
	TIMER1_u8WGM_PWM_PHASE_10BIT,
	TIMER1_u8WGM_CTC_OCR1A,
	TIMER1_u8WGM_FASTPWM_8BIT,
	TIMER1_u8WGM_FASTPWM_9BIT,
	TIMER1_u8WGM_FASTPWM_10BIT,
	TIMER1_u8WGM_PWM_PHFREQ_ICR1,
	TIMER1_u8WGM_PWM_PHFREQ_OCR1A,
	TIMER1_u8WGM_PWM_PHASE_ICR1,
	TIMER1_u8WGM_PWM_PHASE_OCR1A,
	TIMER1_u8WGM_CTC_ICR1,
	TIMER1_u8WGM_FASTPWM_ICR1 = 14,
	TIMER1_u8WGM_FASTPWM_OCR1A
}TIMER1_WFGMode_t;

typedef struct
{
	TIMER1_WFGMode_t 			WFGmode;
	TIMER_CTCOutMode_t			 CTCOutMode;
	TIMER_Prescalar_t  				PrescalarVal;
	TIMER_FPWMOutMode_t 	 FPWMOutMode ;
	TIMER_PHCOROutMode_t	 PHCOROutMode;

}TIMER1_Config_t;



void TIMER0_voidInit(void);
void TIMER0_voidSetPreloadval(uint8t copy_u8PreloadVal);
void TIMER0_voidStopTimer(void);
void TIMER0_voidStartTimer(void);
void TIMER0_voidSetOCRVal(uint8t copy_u8OCRVal);
void TIMER1_voidInit(void);
void TIMER1_voidStartTimer(void);
void TIMER1_voidDisableICUINT(void);
void TIMER1_voidSetOCR1A(uint16t copy_u16OCR1A);
void TIMER1_voidSetTop(uint16t  copy_u16TopVal);

#if (TIMER0_u8MODE == u8FASTPWM_MODE) || (TIMER0_u8MODE == u8PHASECORRECT_MODE)
void TIMER0_voidSetDutyCycle(uint8t copy_u8DutyCycle);
#endif

uint8t  TIMER0_u8Init(const TIMER0_Config_t * copy_pTImer0Config);
uint8t TIMER0_u8ReadTimer(uint8t * copy_pu8Result);
uint8t TIMER_voidSetCallBack(INTSRc_t copy_IntSource,void(*copy_pfCallback)(void));
uint8t TIMER1_u8ReadTimer(uint16t * copy_pu16Result);
uint8t TIMER1_u8ReadICR1(uint16t * copy_pu16Result);
uint8t TIMER1_u8ChangeICUSesnseCntrl(TIMER1_ICUSENSECNTRL_t copy_ICUSenseCntrl);
uint8t TIMER_voidEnableINTSrc(INTSRc_t copy_INTsrc);
uint8t TIMER_voidDisableINTSrc(INTSRc_t copy_INTsrc);
uint8t  TIMER1_u8Init(const TIMER1_Config_t * copy_pTImer1Config);
uint8t TIMER1_voidICUHWInit(TIMER_Prescalar_t copy_Prescalar);


#endif /* TIMER_INTERFACE_H_ */
