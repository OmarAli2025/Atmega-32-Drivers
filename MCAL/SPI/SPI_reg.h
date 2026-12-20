/*
 * SPI_reg.h
 *
 *  Created on: Nov 12, 2026
 *      Author: hp
 */

#ifndef SPI_REG_H_
#define SPI_REG_H_

# define SPDR (*(volatile uint8t*) 0x2F)
# define SPSR (*(volatile uint8t*) 0x2E)

/*SPSR Bit Defination The rest are Reserved*/
#define SPSR_SPIF   		 7
#define SPSR_WCOL	    6
#define SPSR_SPI2X 	    0




# define SPCR (*(volatile uint8t*) 0x2D)
/*SPCR Bit Defination*/
#define SPCR_SPIE 		7
#define SPCR_SPE  		6
#define SPCR_DORD 	5
#define SPCR_MSTR 	4
#define SPCR_CPOL 	    3
#define SPCR_CPHA	    2
#define SPCR_SPR1 	    1
#define SPCR_SPR0 	    0


#endif /* SPI_REG_H_ */
