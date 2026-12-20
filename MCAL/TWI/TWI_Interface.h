/*
 * TWI_Interface.h
 *
 *  Created on: Nov 15, 2026
 *      Author: hp
 */

#ifndef TWI_INTERFACE_H_
#define TWI_INTERFACE_H_

uint8t TWI_u8MasterInit(uint8t copy_u8Address);
uint8t TWI_u8SlaveInit(uint8t copy_u8Address);
uint8t TWI_u8StartCondSync(void);
uint8t TWI_u8RepStartCondSync(void);
uint8t TWI_u8StopCondSync(void);
uint8t  TWI_u8SendSlaveAddressWrite(uint8t copy_u8SLA);
uint8t  TWI_u8SendSlaveAddressRead(uint8t  copy_u8SLA);
uint8t TWI_u8MasterWriteDataByte(uint8t copy_u8Data);
uint8t TWI_u8MasterReadDataByte(uint8t * copy_u8Data);

#endif /* TWI_INTERFACE_H_ */
