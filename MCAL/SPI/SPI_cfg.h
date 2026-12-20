/*
 * SPI_cfg.h
 *
 *  Created on: Nov 12, 2026
 *      Author: hp
 */

#ifndef SPI_CFG_H_
#define SPI_CFG_H_

/*Configure The SPI mode 			:u8MASTER
 	 	 	 	 	 	 	 	 	 	 	 	 	 	 u8SLAVE	  */
# define SPI_u8Mode  					 u8MASTER

/*Configure Clock Polarity				:u8RAISGFALLG
 	 	 	 	 	 	 	 	 	 	 	 	 	 	 u8FALLGRAISG */
# define SPI_CPOLCONFIG			 u8RAISGFALLG

/*Configure Clock Phase				:	 u8SAMPSETUP
 	 	 	 	 	 	 	 	 	 	 	 	 	 	 u8SETUPSAMP */
# define SPI_CPHACONFIG			 u8SAMPSETUP



/*Confifure SPI Speed
														u8FOSCDIV4
														u8FOSCDIV16
														u8FOSCDIV64
														u8FOSCDIV128*/
# define SPI_u8SPEED 					u8FOSCDIV16

#endif /* SPI_CFG_H_ */
