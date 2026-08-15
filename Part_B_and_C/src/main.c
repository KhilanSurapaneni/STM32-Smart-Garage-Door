#include "stm32l476xx.h"
#include "SysClock.h"
#include "SysTimer.h"
#include "LED.h"
#include "DMA.h"
#include "UART.h"
#include "motor.h"
#include "SPI.h"
#include "I2C.h"
#include "accelerometer.h"
#include "stepper_shared.h"
#include <stdio.h>
#include <math.h>

static char buffer[IO_SIZE];
static double x, y, z;
static uint8_t SecondaryAddress, Data_Receive, Data_Send;
static int moving = 0;
static int door_state = 1; // Open = 0, Closed = 1
extern volatile int step, old_step;
extern int manualOverride;
static char recentCommand = 'X'; // Initialize with dummy value, check if it's not a dummy value right when we are allowed to change the door again and use that as the command. Then set it back to this value

static int8_t tempBuf[5] = {0};
static uint8_t tempIdx = 0;
static uint8_t tempCount = 0;

static double xBuf[5] = {0};
static double yBuf[5] = {0};
static double zBuf[5] = {0};
static uint8_t accIdx   = 0;
static uint8_t accCount = 0;

void UART_onInput(char* inputs, uint32_t size) 
{
	if (!size || !inputs)
	{
		return;
	}
	
	char ch = inputs[0];
	
	if (ch == 'S' || ch == 's')
	{
		setDire(-1);
		moving = 0;
		sprintf(buffer, "Stopping.\n");
		UART_print(buffer);
		old_step = step;
		manualOverride = 1;
		recentCommand = 'X';
		return;
	}	
	
	if (!manualOverride && !moving) 
	{
		if ((ch == 'C' || ch == 'c') && door_state != 1) 
		{
			setDire(1);
			moving = 1;
			sprintf(buffer, "Closing Door.\n");
			UART_print(buffer);
		} 
		else if ((ch == 'O' || ch == 'o') && door_state != 0) 
		{
			setDire(0);
			moving = 1;
			sprintf(buffer, "Opening Door.\n");
			UART_print(buffer);
		}
		else
		{
			sprintf(buffer, "Input: %c\r\nInvalid. Try again.\r\n", ch);
			UART_print(buffer);
		}
	}
	else
	{
		if (ch == 'C' || ch == 'c' || ch == 'O' || ch == 'o')
		{
				recentCommand = ch; 
				sprintf(buffer, "Door busy, queued command %c after 4-second delay.\r\n", ch);
				UART_print(buffer);
		}
		else
		{
				sprintf(buffer, "Operation invalid, you must wait at least 4 seconds until your next command\r\n");
				UART_print(buffer);
		}
	}
}

static int8_t printTemperature()
{
	// Default Address for TC74A0: 0b1001000 = 0x48
	SecondaryAddress = (0x48u << 1);

	// Command byte for reading temperature register (RTR = 0x00)
	Data_Send = 0x00;

	// Send the command byte
	I2C_SendData(I2C1, SecondaryAddress, &Data_Send, 1);
	
	// Receive 1 byte of temperature data
	I2C_ReceiveData(I2C1, SecondaryAddress, &Data_Receive, 1);
	
	//sprintf(buffer, "Current Temp: %d\r\n", (int8_t)Data_Receive);
	//UART_print(buffer);
	
	return (int8_t)Data_Receive;
}

static void printAccelerationData()
{
	readValues(&x, &y, &z);
	//sprintf(buffer, "Acceleration: %.2f, %.2f, %.2f\r\n", x, y, z);
	//UART_print(buffer);
}

int main(void) 
{
	// Switch System Clock = 80 MHz
	System_Clock_Init(); 
	Motor_Init();
	SysTick_Init();
	
	// Termite
	//UART2_GPIO_Init();
	//UART2_Init();
	//USART_Init(USART2);
	
	// Bluetooth
	UART1_GPIO_Init();
	UART1_Init();
	USART_Init(USART1);

	LED_Init();	
	SPI1_GPIO_Init();
	SPI1_Init();
	initAcc();
	I2C_GPIO_Init();
	I2C_Initialization();
	
	sprintf(buffer, "Garage Door Start.\r\n");
	UART_print(buffer);

	int8_t tempC;
	
	printAccelerationData();
	
	xBuf[0] = x;
	yBuf[0] = y;
	zBuf[0] = z;
	accIdx = 1;
	accCount = 1;
	
	if (y < -0.5 || y > 0.5){
		door_state = 1;
	}
	else if (z < -0.5 || z > 0.5){
		door_state = 0;
	}
	
	while(1) 
	{
		tempC = printTemperature();
		printAccelerationData();
		
		xBuf[accIdx] = x;
		yBuf[accIdx] = y;
		zBuf[accIdx] = z;
		accIdx = (accIdx + 1) % 5;
		if (accCount < 5) {
			accCount++;
		}

		double sumX = 0.0, sumY = 0.0, sumZ = 0.0;
		for (uint8_t i = 0; i < accCount; i++) {
			sumX += xBuf[i];
			sumY += yBuf[i];
			sumZ += zBuf[i];
		}
		double avgX = sumX / accCount;
		double avgY = sumY / accCount;
		double avgZ = sumZ / accCount;

		x = avgX;
		y = avgY;
		z = avgZ;
		
		
		tempBuf[tempIdx] = tempC;
		tempIdx = (tempIdx + 1) % 5;
		if (tempCount < 5) {
			tempCount++;
		}

		int sum = 0;
		for (uint8_t i = 0; i < tempCount; i++) {
			sum += tempBuf[i];
		}
		int avgTemp = sum / tempCount;
		
		if (!manualOverride && !moving)
		{
			if (avgTemp >= 20 && door_state != 0) // CHANGE TO 20 LATER
			{
				sprintf(buffer, "Too hot! Opening garage door. Temperature is %d\r\n", avgTemp);
				setDire(0);
				moving = 1;
				UART_print(buffer);
			}
			else if (avgTemp <= 15 && door_state != 1) // SHOULD BE 15
			{
				sprintf(buffer, "Too cold! Closing garage door. Temperature is %d\r\n", avgTemp);
				setDire(1);
				moving = 1;
				UART_print(buffer);
			}
		}
		
		if (moving && dire == 1) 
		{
			//if ((x < -0.01 || x > 0.01) && (y < -0.99 || y > 0.99) && (z < -0.01 || z > 0.01)) // Stop, fully closed
			if ((fabs(x) >= 0.01 && fabs(x) <= 0.1) &&       // |x| in [0.01, 0.05]
				 ( fabs(y) >= 0.94 && fabs(y) <= 1.04) &&      // |y| in [0.99, 1.04]
				 ( fabs(z) >= 0.01 && fabs(z) <= 0.1) )       // |z| in [0.01, 0.05]	
			{ 
					setDire(-1);
					moving = 0;
					sprintf(buffer, "Door Closed. Accelerometer Values (x,y,z) = (%f,%f,%f)\r\n", x,y,z);
					UART_print(buffer);
					old_step = step;
					manualOverride = 1;
					door_state = 1;
			}
		}
		else if (moving && dire == 0)
		{
			//if ((x < -0.01 || x > 0.01) && (y < -0.01 || y > 0.01) && (z < -0.99 || z > 0.99)) // Stop, fully open
			if ((fabs(x) >= 0.01 && fabs(x) <= 0.1) &&       // |x| in [0.01, 0.05]
				 ( fabs(y) >= 0.01 && fabs(y) <= 0.1) &&       // |y| in [0.99, 1.04]
				 ( fabs(z) >= 0.94 && fabs(z) <= 1.04) )       // |z| in [0.01, 0.05]	
			{ 
					setDire(-1);
					moving = 0;
					sprintf(buffer, "Door Opened. Accelerometer Values (x,y,z) = (%f,%f,%f)\r\n", x,y,z);
					UART_print(buffer);
					old_step = step;
					manualOverride = 1;
					door_state = 0;
			}
		}
		
		if (!moving && !manualOverride && recentCommand != 'X')
		{
				char cmd = recentCommand;
				recentCommand = 'X'; 

				if ((cmd == 'C' || cmd == 'c') && door_state != 1)
				{
						setDire(1);
						moving = 1;
						sprintf(buffer, "Executing queued command: Closing Door.\r\n");
						UART_print(buffer);
				}
				else if ((cmd == 'O' || cmd == 'o') && door_state != 0)
				{
						setDire(0);
						moving = 1;
						sprintf(buffer, "Executing queued command: Opening Door.\r\n");
						UART_print(buffer);
				}
		}
		
		delay(20);
	}
}