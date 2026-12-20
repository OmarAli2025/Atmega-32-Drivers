/*
 * PWMSrv_Interface.h
 *
 *  Created on: Nov 5, 2026
 *      Author: hp
 */

#ifndef PWMSRV_INTERFACE_H_
#define PWMSRV_INTERFACE_H_

typedef enum
{
	u8PERIODIC,
	u8APERIODIC

}Periodicity_t;

uint8t PWMSrv_u8SetPWM(uint16t copy_u16PeriodTIme,uint16t copy_u16OnTIme);
uint8t PWMSrv_u8GetPWM(uint16t* copy_pu16PeriodTIme,uint16t* copy_pu16OnTIme);
uint8t PWMSrv_u8msSchedular(void (*copy_PFunc)(void),uint16t copy_u16MsTime,Periodicity_t copy_periodicity);


#endif /* PWMSRV_INTERFACE_H_ */
