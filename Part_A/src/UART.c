#include "UART.h"

void UART1_Init(void) {
	// Enabling USART1 Clock
	RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
	
	// Clearing and Setting System Clock as USART2 Clock Source
	RCC->CCIPR &= ~(RCC_CCIPR_USART1SEL);
	RCC->CCIPR |= RCC_CCIPR_USART1SEL_0;
}

void UART2_Init(void) {
	// Enabling USART2 Clock
	RCC->APB1ENR1 |= RCC_APB1ENR1_USART2EN;
	
	// Clearing and Setting System Clock as USART1 Clock Source
	RCC->CCIPR &= ~(RCC_CCIPR_USART2SEL);
	RCC->CCIPR |= RCC_CCIPR_USART2SEL_0;
}

void UART1_GPIO_Init(void) {
	// Enabling Clock for GPIOB Pins
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
	
	// Clearing then Setting Alternative Function Mode for PB6 and PB7
	GPIOB->MODER &= ~(GPIO_MODER_MODE6);
	GPIOB->MODER &= ~(GPIO_MODER_MODE7);
	GPIOB->MODER |= (GPIO_MODER_MODE6_1);
	GPIOB->MODER |= (GPIO_MODER_MODE7_1);
	
	// Setting the Alternative Function Number for PB6(USART1_TX)
	GPIOB->AFR[0] &= ~(GPIO_AFRL_AFSEL6);
	GPIOB->AFR[0] |= (GPIO_AFRL_AFSEL6_2 | GPIO_AFRL_AFSEL6_1 | GPIO_AFRL_AFSEL6_0);
	
	// Setting the Alternative Function Number for PB7(USART1_RX)
	GPIOB->AFR[0] &= ~(GPIO_AFRL_AFSEL7);
	GPIOB->AFR[0] |= (GPIO_AFRL_AFSEL7_2 | GPIO_AFRL_AFSEL7_1 | GPIO_AFRL_AFSEL7_0);
	
	// Setting PB6 and PB7 to operate at very high speed
	GPIOB->OSPEEDR |= GPIO_OSPEEDR_OSPEED6;
	GPIOB->OSPEEDR |= GPIO_OSPEEDR_OSPEED7;
	
	// Setting PB6 and PB7 to have push-pull output type
	GPIOB->OTYPER &= ~(GPIO_OTYPER_OT_6);
	GPIOB->OTYPER &= ~(GPIO_OTYPER_OT_7);
	
	// Clearing Pull-Up Pull-Down Registers for PB6 and PB7
	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD6);
	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD7);
	
	// Setting PB6 and PB7 to use Pull-Up Resistors
	GPIOB->PUPDR |= (GPIO_PUPDR_PUPD6_0);
	GPIOB->PUPDR |= (GPIO_PUPDR_PUPD7_0);
}

void UART2_GPIO_Init(void) {
	// Enabling Clock for GPIOA Pins
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
	
	// Clearing then Setting Alternative Function Mode for PA2 and PA3
	GPIOA->MODER &= ~(GPIO_MODER_MODE2);
	GPIOA->MODER &= ~(GPIO_MODER_MODE3);
	GPIOA->MODER |= (GPIO_MODER_MODE2_1);
	GPIOA->MODER |= (GPIO_MODER_MODE3_1);
	
	// Setting the Alternative Function Number for PA2(USART2_TX)
	GPIOA->AFR[0] &= ~(GPIO_AFRL_AFSEL2);
	GPIOA->AFR[0] |= (GPIO_AFRL_AFSEL2_2 | GPIO_AFRL_AFSEL2_1 | GPIO_AFRL_AFSEL2_0);
	
	// Setting the Alternative Function Number for PA3(USART2_RX)
	GPIOA->AFR[0] &= ~(GPIO_AFRL_AFSEL3);
	GPIOA->AFR[0] |= (GPIO_AFRL_AFSEL3_2 | GPIO_AFRL_AFSEL3_1 | GPIO_AFRL_AFSEL3_0);
	
	// Setting PA2 and PA3 to operate at very high speed
	GPIOA->OSPEEDR |= GPIO_OSPEEDR_OSPEED2;
	GPIOA->OSPEEDR |= GPIO_OSPEEDR_OSPEED3;
	
	// Setting PA2 and PA3 to have push-pull output type
	GPIOA->OTYPER &= ~(GPIO_OTYPER_OT_2);
	GPIOA->OTYPER &= ~(GPIO_OTYPER_OT_3);
	
	// Clearing Pull-Up Pull-Down Registers for PA2 and PA3
	GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPD2);
	GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPD3);
	
	// Setting PA2 and PA3 to use Pull-Up Resistors
	GPIOA->PUPDR |= (GPIO_PUPDR_PUPD2_0);
	GPIOA->PUPDR |= (GPIO_PUPDR_PUPD3_0);
}

void USART_Init(USART_TypeDef* USARTx) {
	// Disabling USART
	USARTx->CR1 &= ~(USART_CR1_UE);
	
	// Setting word length to 8 bits
	USARTx->CR1 &= ~(USART_CR1_M1);
	
	// Setting Oversampling Mode to oversample by 16
	USARTx->CR1 &= ~(USART_CR1_OVER8);
	
	// Setting number of Stop Bits to 1
	USARTx->CR2 &= ~(USART_CR2_STOP);
	
	// Setting baud rate to 9600 by solving the f_clk / USARTDIV equation
	USARTx->BRR = 80000000 / 9600;
	
	// Enable Transmitter and Receiver in Control Registers
	USARTx->CR1 |= USART_CR1_TE;
	USARTx->CR1 |= USART_CR1_RE;
	
	// Enabling USART
	USARTx->CR1 |= USART_CR1_UE;
}

uint8_t USART_Read (USART_TypeDef * USARTx) {
	// SR_RXNE (Read data register not empty) bit is set by hardware
	while (!(USARTx->ISR & USART_ISR_RXNE));  // Wait until RXNE (RX not empty) bit is set
	// USART resets the RXNE flag automatically after reading DR
	return ((uint8_t)(USARTx->RDR & 0xFF));
	// Reading USART_DR automatically clears the RXNE flag 
}

void USART_Write(USART_TypeDef * USARTx, uint8_t *buffer, uint32_t nBytes) {
	int i;
	// TXE is cleared by a write to the USART_DR register.
	// TXE is set by hardware when the content of the TDR 
	// register has been transferred into the shift register.
	for (i = 0; i < nBytes; i++) {
		while (!(USARTx->ISR & USART_ISR_TXE));   	// wait until TXE (TX empty) bit is set
		// Writing USART_DR automatically clears the TXE flag 	
		USARTx->TDR = buffer[i] & 0xFF;
		// USART_Delay(300); // Uncomment for Part 1
		USART_Delay(40000); // Uncomment for Part 2
	}
	while (!(USARTx->ISR & USART_ISR_TC));   		  // wait until TC bit is set
	USARTx->ISR &= ~USART_ISR_TC;
}   

void USART_Delay(uint32_t us) {
	uint32_t time = 100*us/7;    
	while(--time);   
}
