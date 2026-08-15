 
#include "DMA.h"
#include "SysTimer.h"

// HAVE NOT DONE INTERRUPT LOGIC YET 

void DMA_Init_UARTx(DMA_Channel_TypeDef * tx, USART_TypeDef * uart) 
{
	// Enable the clock for DMA
	RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN;
	
	// Wait ~20us for DMA to finish setting up (???)
	for (volatile int i = 0; i < 1000; i++);
	
	// Disable channel 
	tx->CCR &= ~DMA_CCR_EN;
	
	// Disable Memory-to-memory mode 
	tx->CCR &= ~DMA_CCR_MEM2MEM;
	
	// Set channel priority to high
	tx->CCR &= ~DMA_CCR_PL;
	tx->CCR |= DMA_CCR_PL_1;
	
	// Set peripheral size to 8-bit
	tx->CCR &= ~DMA_CCR_PSIZE;
	
	// Set memory size to 8-bit
	tx->CCR &= ~DMA_CCR_MSIZE;
	
  // Disable peripheral increment mode
	tx->CCR &= ~DMA_CCR_PINC;
	
  // Enable memory increment mode
	tx->CCR |= DMA_CCR_MINC;
	
  // Disable circular mode
	tx->CCR &= ~DMA_CCR_CIRC;
	
	// Set data transfer direction to Memory-To-Peripheral
	tx->CCR |= DMA_CCR_DIR;
	
	// Setting the DMA Channel
	if (uart == USART2) {
		// clear channel 7 select bits, then set to 0b0010
		DMA1_CSELR->CSELR &= ~DMA_CSELR_C7S;   // clear bits 27:24
		DMA1_CSELR->CSELR |=  (0x2 << 24);     // set to 0010
	} else if (uart == USART1) {
		// clear channel 4 select bits, then set to 0b0010
		DMA1_CSELR->CSELR &= ~DMA_CSELR_C4S;   // clear bits 15:12
		DMA1_CSELR->CSELR |=  (0x2 << 12);     // set to 0010
	}
	
	// Set the data destination to the Transmit Data Register of UART
	// Need to use & operator to get address after using -> for dereferencing
	tx->CPAR = (uint32_t)&(uart->TDR);
	
	// Disable half transfer interrupt
	tx->CCR &= ~DMA_CCR_HTIE;
	
	// Disable transfer error interrupt
	tx->CCR &= ~DMA_CCR_TEIE;
	
	// Enable transfer complete interrupt -> NEEDED?
	tx->CCR |= DMA_CCR_TCIE;
}
