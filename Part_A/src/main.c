#include "stm32l476xx.h"
#include "SysClock.h"
#include "SysTimer.h"
#include "UART.h"
#include "motor.h"
#include <stdio.h>

void Init_USARTx(int x) {
	if(x == 1) {
		UART1_Init();
		UART1_GPIO_Init();
		USART_Init(USART1);
	} else if(x == 2) {
		UART2_Init();
		UART2_GPIO_Init();
		USART_Init(USART2);
	} else {
		// Do nothing...
	}
}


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


int main(void) 
{
	LED_Init();
	LED_On();
	
	char ch;
	
	// Switch System Clock = 80 MHz
	System_Clock_Init(); 
	Motor_Init();
	SysTick_Init();
	Init_USARTx(2);
	
	printf("Program Starts.\r\n");
	
	while (1) 
	{
		printf("Enter C for Clockwise or W for Counterclockwise:\r\n");
    
		scanf("%c", &ch);

		if (ch == 'C' || ch == 'c') 
		{
				setDire(1);
				printf("Turning Clockwise.\n");
		} 
		else if (ch == 'W' || ch == 'w') 
		{
				setDire(0);
				printf("Turning Counterclockwise.\n");
		} 
		else
		{
				printf("Input: %c\r\nInvalid. Try again.\r\n", ch);
		}
		
		// Init_USARTx(2);
	}
}
