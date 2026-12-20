/*
 * TWI_pvt.h
 *
 *  Created on: Nov 15, 2026
 *      Author: hp
 */

#ifndef TWI_PVT_H_
#define TWI_PVT_H_

#define TIMEOUT 5000UL
# define u8RESERVEDADDRESS1					0b1111000UL
# define u8RESERVEDADDRESS2					0b0
/*Status Register Values*/
# define u8STARTCOND 								0x08UL
# define u8REPSTARTCOND 						0x10UL
# define u8SLAWACK  	  								0x18UL
# define u8SLAWNACK  	  							0x20UL
# define u8SLARACK  	  								0x40UL
# define u8SLARNACK  	  							0x48UL
# define u8DATABYTESENDACK					0x28UL
# define u8DATABYTESENDNACK				0x30UL
# define u8DATABYTERECIEVEDACK			0x50UL
# define u8DATABYTERECIEVEDNACK		0x58UL
# define u8ARBITRATIONLOST					0x38UL
# define u8SLAWACKRECEIVED  	  				0x60UL
# define u8SLAWDATAACKRECEIVED			0x80UL
# define u8SLASTOPCOND   						0xA0UL
# define u8BUSERROR       							0x00UL


# define u8STATUSMUSK 								0xF8

#endif /* TWI_PVT_H_ */
