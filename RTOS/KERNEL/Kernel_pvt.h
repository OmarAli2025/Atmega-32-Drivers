/*
 * Kernel_pvt.h
 *
 *  Created on: Nov 19, 2026
 *      Author: hp
 */

#ifndef KERNEL_PVT_H_
#define KERNEL_PVT_H_

typedef struct
{
	void (*TaskHandler)(void);
	uint16t Periodicity;
	TaskState_t TaskState;
	 uint16t TaskTicks;
	 uint16t FirstDelay;

}Task_t;
static void Kernel_voidSchedular(void);

#endif /* KERNEL_PVT_H_ */
