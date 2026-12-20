#ifndef KERNERL_INTERFACE_H_
#define KERNERL_INTERFACE_H_

typedef enum
{
	SUSPENDED,
	WORKING
}TaskState_t;

uint8t Kernel_u8CreateTask(uint8t copy_u8Priotity,uint16t copy_u16Periodicity,void (*copy_TaskHandler)(void),uint16t copy_u16FirstDelay);
uint8t Kernel_u8SuspendTask(void(*copy_TaskHandler)(void));
uint8t Kernel_u8ResumeTask(void(*copy_TaskHandler)(void));
uint8t Kernel_u8DeleteTask(void(*copy_TaskHandler)(void));
void Kernel_voidStartSchedular(void);


#endif
