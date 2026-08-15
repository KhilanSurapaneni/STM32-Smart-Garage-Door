#include "SPI.h"
#include "SysTimer.h"

void SPI1_GPIO_Init(void) 
{
	// Enable the GPIO Clock for Pins A & B
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
	
	// Clearing the MODER Register for PA4, PB3, PB4. PB5 
	GPIOA->MODER &= ~(GPIO_MODER_MODE4);
	GPIOB->MODER &= ~(GPIO_MODER_MODE3);
	GPIOB->MODER &= ~(GPIO_MODER_MODE4);
	GPIOB->MODER &= ~(GPIO_MODER_MODE5);
	
	// Setting PA4, PB3, PB4. PB5 to Alternative Function Mode
	GPIOA->MODER |= (GPIO_MODER_MODE4_1);
	GPIOB->MODER |= (GPIO_MODER_MODE3_1);
	GPIOB->MODER |= (GPIO_MODER_MODE4_1);
	GPIOB->MODER |= (GPIO_MODER_MODE5_1);
	
	// Configuring PA4, PB3, PB4. PB5 AFR to SPI1 (AF5)
	GPIOA->AFR[0] &= ~(GPIO_AFRL_AFSEL4);
	GPIOB->AFR[0] &= ~(GPIO_AFRL_AFSEL3);
	GPIOB->AFR[0] &= ~(GPIO_AFRL_AFSEL4);
	GPIOB->AFR[0] &= ~(GPIO_AFRL_AFSEL5);
	
	GPIOA->AFR[0] |= (GPIO_AFRL_AFSEL4_2 | GPIO_AFRL_AFSEL4_0);
	GPIOB->AFR[0] |= (GPIO_AFRL_AFSEL3_2 | GPIO_AFRL_AFSEL3_0);
	GPIOB->AFR[0] |= (GPIO_AFRL_AFSEL4_2 | GPIO_AFRL_AFSEL4_0);
	GPIOB->AFR[0] |= (GPIO_AFRL_AFSEL5_2 | GPIO_AFRL_AFSEL5_0);
	
	
	// Set GPIO Pins to: Very High Output speed, Output Type Push-Pull, and No Pull-Up/Down
	
	// Setting PA4, PB3, PB4, PB5 to operate at very high speed
	GPIOA->OSPEEDR |= GPIO_OSPEEDR_OSPEED4;
	GPIOB->OSPEEDR |= GPIO_OSPEEDR_OSPEED3;
	GPIOB->OSPEEDR |= GPIO_OSPEEDR_OSPEED4;
	GPIOB->OSPEEDR |= GPIO_OSPEEDR_OSPEED5;
	
	// Setting PA4, PB3, PB4, PB5 to have push-pull output type
	GPIOA->OTYPER &= ~(GPIO_OTYPER_OT_4);
	GPIOB->OTYPER &= ~(GPIO_OTYPER_OT_3);
	GPIOB->OTYPER &= ~(GPIO_OTYPER_OT_4);
	GPIOB->OTYPER &= ~(GPIO_OTYPER_OT_5);
	
	// Setting to No Pull-Up/Down for PA4, PB3, PB4, PB5
	GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPD4);
	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD3);
	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD4);
	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD5);	
}


void SPI1_Init(void)
{	
	// Enabling SPI1 Clock
	RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
	
	// Resetting SPI1 then clearing the bit so SPI1 no longer resets
	RCC->APB2RSTR |= RCC_APB2RSTR_SPI1RST;
	RCC->APB2RSTR &= ~(RCC_APB2RSTR_SPI1RST);
	
	// Disabling SPI1
	SPI1->CR1 &= ~(SPI_CR1_SPE);
	
	// Configuring for Full Duplex Communication - [TODO]
	
	// Configuring SPI1 for 2-line Unidirectional Data Mode
	SPI1->CR1 &= ~(SPI_CR1_BIDIMODE);
	
	// Disabling Output in Bidirectional Mode
	SPI1->CR1 &= ~(SPI_CR1_BIDIOE);
	
	// Configuring the Frame Format to MSB First
	SPI1->CR1 &= ~(SPI_CR1_LSBFIRST);
	
	// Setting 16 Bit Mode for SPI1 Data Size
	SPI1->CR2 &= ~(SPI_CR2_DS);
	SPI1->CR2 |= (SPI_CR2_DS_3 | SPI_CR2_DS_2 | SPI_CR2_DS_1 | SPI_CR2_DS_0);
	
	// Setting SPI1 in Motorola Mode
	SPI1->CR2 &= ~(SPI_CR2_FRF);
	
	// Configuring Clock as per Accelerometer Datasheet
	SPI1->CR1 |= SPI_CR1_CPOL;
	SPI1->CR1 |= SPI_CR1_CPHA;
	
	// Setting Baud Rate Prescaler to 16
	SPI1->CR1 &= ~(SPI_CR1_BR);
	SPI1->CR1 |= (SPI_CR1_BR_1 | SPI_CR1_BR_0);
	
	// Disabling Hardware CRC Calculation
	SPI1->CR1 &= ~(SPI_CR1_CRCEN);
	
	// Setting as Master
	SPI1->CR1 |= (SPI_CR1_MSTR);
	
	// Disabling Software Slave Management
	SPI1->CR1 &= ~(SPI_CR1_SSM);
	
	// Enabling NSS Pulse Management
	SPI1->CR2 |= SPI_CR2_NSSP;
	
	// Enabling Output
	SPI1->CR2 |= SPI_CR2_SSOE;
	
	// Set FIFO Reception Threshold to 1/2
	SPI1->CR2 &= ~(SPI_CR2_FRXTH);
	
	// Enabling SPI1
	SPI1->CR1 |= SPI_CR1_SPE;
}

uint16_t SPI_Transfer_Data(uint16_t write_data)
{
    uint16_t read_data;

    // Wait for TXE = 1 (transmit buffer empty)
    while ((SPI1->SR & SPI_SR_TXE) == 0);

    // Write 16-bit data to DR
    SPI1->DR = write_data;

    // Wait for BSY = 0 (transfer finished on the wire)
    while ((SPI1->SR & SPI_SR_BSY) != 0);

    // Wait for RXNE = 1 (receive buffer not empty)
    while ((SPI1->SR & SPI_SR_RXNE) == 0);

    // Read received 16-bit data
    read_data = (uint16_t)SPI1->DR;

    return read_data;
}
