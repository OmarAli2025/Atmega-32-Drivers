/*
 * WDT_interface.h
 *
 *  Created on: Nov 6, 2026
 *      Author: hp
 */

#ifndef WDT_INTERFACE_H_
#define WDT_INTERFACE_H_

//
//
//0.13 s
//0.26 s
//0.52 s
//1.0 s
//2.1 s

typedef enum
{
	WDT_16_3ms,
	WDT_32_5ms,
	WDT_65_ms,
	WDT_0_13s,
	WDT_0_26s,
	WDT_0_52s,
	WDT_1_0s,
	WDT_2_1s


}WDTCfgTime_t;


void WDT_voidEnable(void);
void WDT_voidDisable(void);
void WDT_voidRefresh(void);
uint8t WDT_u8SetTime(WDTCfgTime_t copy_cfgTime);

#endif /* WDT_INTERFACE_H_ */
