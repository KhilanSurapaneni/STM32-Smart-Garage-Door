#include "SPI.h"
#include "SysTimer.h"
#include "accelerometer.h"

// R/W Bits for Command Byte
#define ACC_RW_READ   (1U << 7)
#define ACC_RW_WRITE  (0U << 7)

// MB bit
#define ACC_MB_SINGLE (0U << 6)

void accWrite(uint8_t addr, uint8_t val){
  
	// Command Byte, making address 6 bits
	uint8_t cmd = ACC_RW_WRITE | ACC_MB_SINGLE | (addr & 0x3F); 
	
	// Builing the 16 bit Frame
	uint16_t frame = (((uint16_t)cmd << 8) | (uint16_t)val);
    
	// Send Bits, no need to save results
	(void)SPI_Transfer_Data(frame);
}

uint8_t accRead(uint8_t addr){
	
	// Command Byte, making address 6 bits
	uint8_t cmd = ACC_RW_READ | ACC_MB_SINGLE | (addr & 0x3F);
  
	// Building the Frame, Second Byte is Dummy since it is a Read
	uint16_t frame = ((uint16_t)cmd << 8) | 0x00;
	
	// Saving Response from SPI
	uint16_t resp  = SPI_Transfer_Data(frame);
	
	// Only Keep the Second Byte of the Response
  return (uint8_t)(resp & 0x00FF);
}

// Sending the Data over SPI to intialize the accelerometer
void initAcc(void){
    
	// 100 Hz output data rate
	accWrite(0x2C, 0x0A);
    
	// full-resolution,
	accWrite(0x31, 0x08);
    
	// enable measurement
	accWrite(0x2D, 0x08);
}

void readValues(double* x, double* y, double* z)
{
    uint8_t xl = accRead(0x32);
    uint8_t xh = accRead(0x33);
    uint8_t yl = accRead(0x34);
    uint8_t yh = accRead(0x35);
    uint8_t zl = accRead(0x36);
    uint8_t zh = accRead(0x37);

    int16_t x_raw = (int16_t)((xh << 8) | xl);
    int16_t y_raw = (int16_t)((yh << 8) | yl);
    int16_t z_raw = (int16_t)((zh << 8) | zl);

    const double scale_g   = 0.0039;    // g/LSB
    double g_to_ms2  = 9.81;      // m/s^2 per g
	
		g_to_ms2 = 1.0;
			
    // first get g
    double ax_g = (double)x_raw * scale_g;
    double ay_g = (double)y_raw * scale_g;
    double az_g = (double)z_raw * scale_g;

    // then convert to m/s^2
    double ax = ax_g * g_to_ms2;
    double ay = ay_g * g_to_ms2;
    double az = az_g * g_to_ms2;

    if (x)   *x   = ax;
    if (y)   *y   = ay;
    if (z)   *z   = az;
}
