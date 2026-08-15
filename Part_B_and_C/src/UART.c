// STILL NEED TO DO THE INTERRUPT IRQ STUFF FOR UART AND FOR DMA AS WELL!!!!!!!

#include "UART.h"
#include "DMA.h"
#include <string.h>

static volatile DMA_Channel_TypeDef * tx;
static volatile char inputs[IO_SIZE];
static volatile uint8_t data_t_0[IO_SIZE];
static volatile uint8_t data_t_1[IO_SIZE];
static volatile uint8_t input_size = 0;
static volatile uint8_t pending_size = 0;
static volatile uint8_t * active = data_t_0;
static volatile uint8_t * pending = data_t_1;

#define SEL_0 1
#define BUF_0_EMPTY 2
#define BUF_1_EMPTY 4
#define BUF_0_PENDING 8
#define BUF_1_PENDING 16

void transfer_data(char ch);
void on_complete_transfer(void);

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

void USART_Init(USART_TypeDef* USARTx) 
{
    // Disable USART
    USARTx->CR1 &= ~(USART_CR1_UE);
    
    // 8-bit word length
    USARTx->CR1 &= ~(USART_CR1_M1);
    
    // Oversample by 16
    USARTx->CR1 &= ~(USART_CR1_OVER8);
    
    // 1 stop bit
    USARTx->CR2 &= ~(USART_CR2_STOP);
    
    // Baud = 9600 @ 80 MHz
    USARTx->BRR = 80000000 / 9600;
    
    // Enable TX and RX
    USARTx->CR1 |= USART_CR1_TE | USART_CR1_RE;
    
    // Set up DMA channel + NVIC
    if (USARTx == USART1)
    {
        tx = DMA1_Channel4;
        NVIC_EnableIRQ(USART1_IRQn);
        DMA_Init_UARTx((DMA_Channel_TypeDef *)tx, USART1);
    }
    else
    {
        tx = DMA1_Channel7;
        NVIC_EnableIRQ(USART2_IRQn);
        DMA_Init_UARTx((DMA_Channel_TypeDef *)tx, USART2);
    }
    
    // Initial DMA memory address
    tx->CMAR = (uint32_t)active;
    
    // Enable RXNE interrupt (receive)
    USARTx->CR1 |= USART_CR1_RXNEIE;

    // Enable DMA for TX
    USARTx->CR3 |= USART_CR3_DMAT;
    
    // Enable USART
    USARTx->CR1 |= USART_CR1_UE;

    // Clear any pending TC flag (it powers up as 1 when TE=1, UE=1)
    USARTx->ICR = USART_ICR_TCCF;

    // Now enable TX-complete interrupt
    USARTx->CR1 |= USART_CR1_TCIE;
}


/**
 * This function accepts a string that should be sent through UART
*/
void UART_print(char* data) 
{
	if (!data)
	{
		return;
	}
	
	unsigned int length = strlen(data);
	if (!length || length > IO_SIZE)
	{
		return;
	}
	
	// Check DMA status
	// Correct condition??????
	if (tx->CCR & DMA_CCR_EN) // If a transfer is already ongoing
	{
		// Transfer char array to buffer
		for (int i = 0; i < (int)length; i++)
		{
			pending[i] = data[i];
		}
		
		pending_size = (uint8_t)length;
		
		// If DMA is not ready, put the data aside and do nothing
	}
	else // Idle
	{
		// Transfer char array to buffer
		for (int i = 0; i < (int)length; i++)
		{
			active[i] = data[i];
		}
		
		tx->CMAR  = (uint32_t)active;
    tx->CNDTR = length;
		
		// If DMA is ready, send data
		tx->CCR |= DMA_CCR_EN;
	}
}

/**
 * This function should be invoked when a character is accepted through UART
*/
void transfer_data(char ch) 
{
	// Append character to input buffer
	if (input_size < IO_SIZE - 1) 
	{
		inputs[input_size] = ch;
		input_size++;
  }
	else
	{
		return;
	}
	
	// If the character is end-of-line, invoke UART_onInput
	if (ch == '\n')
	{
		inputs[input_size] = '\0';
		UART_onInput(inputs, input_size);
		
		// Clear buffer
		for (int i = 0; i < input_size; i++)
		{
			inputs[i] = 0;
		}		
		
		// After clearing, the new input_size = 0
		input_size = 0;
	}
}

/**
 * This function should be invoked when DMA transaction is completed
*/
void on_complete_transfer(void) 
{
	// If there are pending data to send, switch active and pending buffer, and send data
	if (pending_size)
	{
		// Disable before making any changes
		tx->CCR &= ~DMA_CCR_EN;
		
		// Swap contents of `active` and `pending`
		volatile uint8_t* temp = active;
		active = pending;
		pending = temp;
		
		tx->CMAR  = (uint32_t)active;
    tx->CNDTR = pending_size;
		
		// Reset pending_size since there is no longer going to be anything pending
		pending_size = 0;
		// Send data
		tx->CCR |= DMA_CCR_EN;
	}
}

void USART1_IRQHandler(void)
{
	// When receive a character, invoke transfer_data
	if (USART1->ISR & USART_ISR_RXNE)
	{
		char ch = (char)USART1->RDR;
		transfer_data(ch);
	}
	
	// When complete sending data, invoke on_complete_transfer
	if (USART1->ISR & USART_ISR_TC)
	{
		// Clear TC flag -> NEEDED???
		USART1->ICR = USART_ICR_TCCF; 
		
		// Mark DMA as idle again
    tx->CCR &= ~DMA_CCR_EN;      
		
    on_complete_transfer();
	}
}

void USART2_IRQHandler(void)
{
	// When receive a character, invoke transfer_data
	if (USART2->ISR & USART_ISR_RXNE)
	{
		char ch = (char)USART2->RDR;
		transfer_data(ch);
	}
	
	// When complete sending data, invoke on_complete_transfer
	if (USART2->ISR & USART_ISR_TC)
	{
		// Clear TC flag -> NEEDED???
		USART2->ICR = USART_ICR_TCCF; 
		
		// Mark DMA as idle again
    tx->CCR &= ~DMA_CCR_EN;      
		
    on_complete_transfer();
	}
}
