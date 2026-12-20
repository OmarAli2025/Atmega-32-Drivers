/*
 * Kernel_prog.c
 *
 *  Created on: Nov 19, 2026
 *      Author: hp
 */
#include "StdLib.h"
#include "ErrorStates.h"

#include  "Timer_interface.h"
#include "GIE_interface.h"

#include "Kernel_Interface.h"
#include "Kernel_cfg.h"
#include "Kernel_pvt.h"

static Task_t global_Tasks[TASKNUM]={{0}};

uint8t Kernel_u8CreateTask(uint8t copy_u8Priotity,uint16t copy_u16Periodicity,void (*copy_TaskHandler)(void),uint16t copy_u16FirstDelay)
{
	uint8t local_u8ErrorState=OK;

	if(copy_TaskHandler==NULL)
	{
		local_u8ErrorState=NULLPTR;
	}
	else if(copy_u8Priotity>=TASKNUM || copy_u16Periodicity==0u)
	{
		local_u8ErrorState=NOK;
	}
	/*Check if there was  a previous task */
	else if(global_Tasks[copy_u8Priotity].TaskHandler!=NULL)
	{
		local_u8ErrorState=NOK;
	}
	else
	{
		global_Tasks[copy_u8Priotity].Periodicity=copy_u16Periodicity;
		global_Tasks[copy_u8Priotity].TaskHandler=copy_TaskHandler;
		global_Tasks[copy_u8Priotity].TaskState=WORKING;
		global_Tasks[copy_u8Priotity].TaskTicks=0;
		global_Tasks[copy_u8Priotity].FirstDelay=copy_u16FirstDelay;

	}

	return local_u8ErrorState;

}

void Kernel_voidStartSchedular(void)
{
	TIMER_voidSetCallBack(TIMER0_CTC,Kernel_voidSchedular);
	TIMER0_voidInit();
	GIE_voidEnableGlobal();


}

static void Kernel_voidSchedular(void)
{
	volatile uint8t local_u8Iterator;
	for(local_u8Iterator=0;local_u8Iterator<TASKNUM;local_u8Iterator++)
	{
		if(global_Tasks[local_u8Iterator].TaskState==WORKING )
		{

			if((global_Tasks[local_u8Iterator].Periodicity != 0u) &&
					(global_Tasks[local_u8Iterator].TaskHandler != NULL) &&
					((global_Tasks[local_u8Iterator].FirstDelay == 0)))
			{

				global_Tasks[local_u8Iterator].FirstDelay=global_Tasks[local_u8Iterator].Periodicity-1; /*Due to shifitng one in Tick*/
				global_Tasks[local_u8Iterator].TaskHandler();
			}

			else if(global_Tasks[local_u8Iterator].FirstDelay != 0)
			{
				global_Tasks[local_u8Iterator].FirstDelay--;
			}

			else
			{
				/*Do no thing*/
			}

		}



		else
		{
			/*Do no thing*/
		}

	}
}

uint8t Kernel_u8SuspendTask(void(*copy_TaskHandler)(void))
{
	uint8t local_u8ErrorState=OK;
	uint8t local_u8Iterator;

	if(copy_TaskHandler==NULL)
	{
		local_u8ErrorState=NULLPTR;
	}
	else
	{
		for(local_u8Iterator=0u;local_u8Iterator<TASKNUM;local_u8Iterator++)
		{
			if(global_Tasks[local_u8Iterator].TaskHandler==copy_TaskHandler)
			{
				global_Tasks[local_u8Iterator].TaskState=SUSPENDED;
				break;
			}

		}
		if(local_u8Iterator==TASKNUM)
		{
			local_u8ErrorState=NOK;
		}
		else
		{
			/*Do nothing*/
		}
	}

	return local_u8ErrorState;
}

uint8t Kernel_u8ResumeTask(void(*copy_TaskHandler)(void))
{
	uint8t local_u8ErrorState=OK;
	uint8t local_u8Iterator;

	if(copy_TaskHandler==NULL)
	{
		local_u8ErrorState=NULLPTR;
	}
	else
	{
		for(local_u8Iterator=0u;local_u8Iterator<TASKNUM;local_u8Iterator++)
		{
			if(global_Tasks[local_u8Iterator].TaskHandler==copy_TaskHandler)
			{
				global_Tasks[local_u8Iterator].TaskState=WORKING;
				break;
			}

		}
		if(local_u8Iterator==TASKNUM)
		{
			local_u8ErrorState=NOK;
		}
		else
		{
			/*Do nothing*/
		}
	}

	return local_u8ErrorState;
}

uint8t Kernel_u8DeleteTask(void(*copy_TaskHandler)(void))
{
	uint8t local_u8ErrorState=OK;
	uint8t local_u8Iterator;

	if(copy_TaskHandler==NULL)
	{
		local_u8ErrorState=NULLPTR;
	}
	else
	{


		for(local_u8Iterator=0;local_u8Iterator<TASKNUM;local_u8Iterator++)
		{
			if(global_Tasks[local_u8Iterator].TaskHandler==copy_TaskHandler)
			{
				global_Tasks[local_u8Iterator].TaskHandler=NULL;
				global_Tasks[local_u8Iterator].Periodicity=0;
				global_Tasks[local_u8Iterator].TaskState=SUSPENDED;
				global_Tasks[local_u8Iterator].TaskTicks=0;
				global_Tasks[local_u8Iterator].FirstDelay=0;


				break;
			}
		}
		if(local_u8Iterator==TASKNUM)
		{
			local_u8ErrorState=NOK;

		}
		else
		{
			/*Do nothing*/
		}
	}

	return local_u8ErrorState;
}
