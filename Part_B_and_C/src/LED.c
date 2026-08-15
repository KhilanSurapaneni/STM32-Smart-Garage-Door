#include "LED.h"

void LED_Init(void) {
	// Enable GPIO Clocks
	RCC->AHB2ENR |= (uint32_t)RCC_AHB2ENR_GPIOAEN;
  RCC->AHB2ENR |= (uint32_t)RCC_AHB2ENR_GPIOCEN;
	
	
	// Initialize Green LED
	GPIOA->MODER &= ~GPIO_MODER_MODE5; // Clearing bits 11 and 12 (setting PA5 to Output)
	GPIOA->MODER |= GPIO_MODER_MODE5_0; // Setting bit 0 to 1 (setting PA5 to Output)

	GPIOA->OTYPER &= ~GPIO_OTYPER_OT5; // Clearing output type of PA 5

	GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD5; // Set PA5 to No Pull-Up, No Pull-Down
}

void LED_Off(void) 
{
	GPIOA->ODR &= ~(GPIO_ODR_OD5);
}

void LED_On(void) 
{
	GPIOA->ODR |= GPIO_ODR_OD5;
}

void LED_Toggle(void) 
{
	GPIOA->ODR ^= (1 << 5); 
}
