 
#include "SysTimer.h"
#include "motor.h"
#include "stepper_shared.h"

#define TMIN 2 // (in milliseconds)
#define THRESHOLD_TIME 4000

volatile int step = 0;
static int motorTicks = 0;
volatile int old_step = -1;
int manualOverride = 0;

void SysTick_Init(void) {
	// SysTick Control & Status Register
	SysTick->CTRL = 0; // Disable SysTick IRQ and SysTick Counter

	SysTick->LOAD = 79999;
	SysTick->VAL = 0;
	
	// Enables SysTick exception request
	// 1 = counting down to zero asserts the SysTick exception request
	// 0 = counting down to zero does not assert the SysTick exception request
	SysTick->CTRL |= SysTick_CTRL_TICKINT_Msk;
	
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk; 
	// Select clock source
	// If CLKSOURCE = 0, the external clock is used. The frequency of SysTick clock is the frequency of the AHB clock divided by 8.
	// If CLKSOURCE = 1, the processor clock is used.
	SysTick->CTRL |= SysTick_CTRL_CLKSOURCE_Msk;		
	
	// Enable SysTick IRQ and SysTick Timer
	// Configure and Enable SysTick interrupt in NVIC
	NVIC_EnableIRQ(SysTick_IRQn);
	NVIC_SetPriority(SysTick_IRQn, 1); // Set Priority to 1
}

// The code below will work for any value of TMIN, but if it's 1ms all we have to do is call rotate() (becasue SysTick interrupt is right now configured to be called every 1ms anyway)
void SysTick_Handler(void) 
{
	step++;
	motorTicks++;

	if (motorTicks >= TMIN)
	{
		rotate();
		motorTicks = 0;
	}
	
	if (manualOverride && (step - old_step >= THRESHOLD_TIME))
	{
		old_step = -1; // Reset
		manualOverride = 0;
	}
}

void delay(uint32_t ms) 	
{
	// Reset the counter
	// step = 0; // Don't want to anymore because we use steps for the 4sec delay!
	int32_t current = step;
	
	// Reset VAL to 0 for SysTick
	SysTick->VAL = 0;
	
	// Set LOAD to a "desirable" value for SysTick
	// Formula: LOAD = [(SysTick frequency) / (tick rate)] - 1, where tick rate = (1 / period) = 1ms = 0.001s
	SysTick->LOAD = 79999;
	
	// Enable SysTick Timer
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
	
	while ((step - current) < ms);
	
	// Disable SysTick Timer
  SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
}
