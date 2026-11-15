/*
 * Ultrasonic_interface.h
 *
 *  Created on: Nov 7, 2026
 *      Author: hp
 */

#ifndef ULTRASONIC_INTERFACE_H_
#define ULTRASONIC_INTERFACE_H_

typedef struct
{
	uint8t TrigPin;
	uint8t TrigPort;
	uint8t EchoPin;
	uint8t EchoPort;

}UltrasonicConfig_t;


void ULTRASONIC_voidInit(uint8t copy_u8TrigPin,uint8t copyl_u8TrigPort);

uint8t ULTRASONIC_u8GetDistance(uint16t * copy_pu16Distance,uint8t copy_u8TrigPin,uint8t Copy_u8TrigPort);

#endif /* ULTRASONIC_INTERFACE_H_ */
