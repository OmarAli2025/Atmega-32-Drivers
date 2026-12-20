/*
 * TWI_reg.h
 *
 *  Created on: Nov 15, 2026
 *      Author: hp
 */

#ifndef TWI_REG_H_
#define TWI_REG_H_

/*Register Definations */

# define TWCR (*(volatile uint8t*)0x56)						 /*Control Register*/
/*TWCR pin Defination*/
/*-----------------------------*/
# define TWCR_TWIE 			0
# define TWCR_TWEN			2
# define TWCR_TWWC			3
# define TWCR_TWSTO		4
# define TWCR_TWSTA		5
# define TWCR_TWEA			6
# define TWCR_TWINT		7
/*-----------------------------*/


# define TWDR (*(volatile uint8t*)0x23)						/* Data Register*/
# define TWAR (*(volatile uint8t*)0x22)						/*(Slave) Address Register*/
# define TWSR (*(volatile uint8t*)0x21)							/*Status Register */

/*TWSR pin Defination*/
/*-----------------------------*/
# define TWSR_TWPS0  		0
# define TWSR_TWPS1  		1
# define TWSR_TWS3  			3
# define TWSR_TWS4  			4
# define TWSR_TWS5  			5
# define TWSR_TWS6  			6
# define TWSR_TWS7  			7
/*-----------------------------*/

# define TWBR (*(volatile uint8t*)0x20)  					/*Bit Rate Register*/


#endif /* TWI_REG_H_ */
