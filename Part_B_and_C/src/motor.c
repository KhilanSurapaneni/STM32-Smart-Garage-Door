#include "stm32l476xx.h"
#include "motor.h"
#include <stdio.h>

static const uint32_t MASK = 0x360;
static const uint32_t HalfStep[8] = {0x220, 0x20, 0x120, 0x100, 0x140, 0x40, 0x240, 0x200}; 
volatile int8_t dire = -1;


static volatile uint8_t index = 0;

void Motor_Init(void) 
{	
	// Enable clock for GPIO port C
	RCC->AHB2ENR |= (uint32_t)RCC_AHB2ENR_GPIOCEN;
	
	// Configure pins 5, 6, 8, and 9 as output
	GPIOC->MODER &= ~GPIO_MODER_MODE5;
	GPIOC->MODER |= GPIO_MODER_MODE5_0; 
	
	GPIOC->MODER &= ~GPIO_MODER_MODE6; 
	GPIOC->MODER |= GPIO_MODER_MODE6_0; 
	
	GPIOC->MODER &= ~GPIO_MODER_MODE8; 
	GPIOC->MODER |= GPIO_MODER_MODE8_0; 
	
	GPIOC->MODER &= ~GPIO_MODER_MODE9; 
	GPIOC->MODER |= GPIO_MODER_MODE9_0; 
	
	// Set the output speed of the pins to fast
	GPIOC->OSPEEDR &= ~GPIO_OSPEEDER_OSPEEDR5;
	GPIOC->OSPEEDR |= GPIO_OSPEEDER_OSPEEDR5_1;
	
	GPIOC->OSPEEDR &= ~GPIO_OSPEEDER_OSPEEDR6;
	GPIOC->OSPEEDR |= GPIO_OSPEEDER_OSPEEDR6_1;
	
	GPIOC->OSPEEDR &= ~GPIO_OSPEEDER_OSPEEDR8;
	GPIOC->OSPEEDR |= GPIO_OSPEEDER_OSPEEDR8_1;
	
	GPIOC->OSPEEDR &= ~GPIO_OSPEEDER_OSPEEDR9;
	GPIOC->OSPEEDR |= GPIO_OSPEEDER_OSPEEDR9_1;
	
	// Set the output type of the pins push-pull
	GPIOC->OTYPER &= ~GPIO_OTYPER_OT5;
	GPIOC->OTYPER &= ~GPIO_OTYPER_OT6;
	GPIOC->OTYPER &= ~GPIO_OTYPER_OT8;
	GPIOC->OTYPER &= ~GPIO_OTYPER_OT9;
	
	// Set the pins to no pull-up, no pull-down
	GPIOC->PUPDR &= ~GPIO_PUPDR_PUPD5;
	GPIOC->PUPDR &= ~GPIO_PUPDR_PUPD6;
	GPIOC->PUPDR &= ~GPIO_PUPDR_PUPD8;
	GPIOC->PUPDR &= ~GPIO_PUPDR_PUPD9;
}

void rotate(void) 
{
	GPIOC->ODR &= ~MASK;
	GPIOC->ODR |= HalfStep[index];
	
	if (dire == 1) // Clockwise
	{
		if (index == 7)
		{
			index = 0;
		}
		else
		{
			index++;
		}
	}
	else if (dire == 0) // Counterclockwise
	{
		if (index == 0)
		{
			index = 7;
		}
		else
		{
			index--;
		}
	}
	else // STOP
	{
		GPIOC->ODR &= ~MASK;
	}
}

void setDire(int8_t direction) 
{
    if (direction == -1){
			dire = -1;
		}
		else if (direction == 0){
			dire = 0;
		}
		else if (direction == 1){
			dire = 1;
		}
		
		return;
}

	