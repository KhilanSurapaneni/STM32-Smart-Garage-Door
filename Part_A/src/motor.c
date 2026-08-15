#include "stm32l476xx.h"
#include "motor.h"
#include <stdio.h>

static const uint32_t MASK = 0x360;
static const uint32_t HalfStep[8] = {0x220, 0x20, 0x120, 0x100, 0x140, 0x40, 0x240, 0x200}; 

// -1 default for error checking (see setDire())
static volatile int8_t dire = -1; // Assuming that dire = 0 means CCW, dire = 1 means CW? (change logic in rotate() if this is different) 
static volatile uint8_t step = 0;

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
	GPIOC->ODR |= HalfStep[step];
	
	if (dire) // Clockwise
	{
		if (step == 7)
		{
			step = 0;
		}
		else
		{
			step++;
		}
	}
	else // Counterclockwise
	{
		if (step == 0)
		{
			step = 7;
		}
		else
		{
			step--;
		}
	}
}

void setDire(int8_t direction) 
{
	if (direction == -1)
	{
		printf("Error, direction not set\n");
		return;
	}
	
	if (direction > 1)
	{
		direction = 1;
	}
	if (direction < 0)
	{
		direction = 0;
	}
	
	dire = direction;
}
	