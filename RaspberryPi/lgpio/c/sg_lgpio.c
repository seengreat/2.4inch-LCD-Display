#define _GNU_SOURCE

#include "sg_lgpio.h"
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <string.h>

int res;
int I2C_handle;
int SPI_handle;
int Gpio_handle;
int h_lgpio=-1;    // GPIO chip handle for lgpio library


void DEV_Digital_Write(UWORD Pin,UBYTE Value)
{
    if(h_lgpio>=0)
    {
        lgGpioWrite(h_lgpio,Pin,Value);
    }
}

void delay(uint32_t xms)
{
    lguSleep(xms/1000.0);
}

int Lgpio_export(void)
{
    FILE *fp;
    char buff[64] = {0};
    int is_pi5 = 0;

    fp = popen("grep -m1 'Raspberry Pi 5' /proc/cpuinfo", "r");
    if (fp != NULL)
    {
        if (fgets(buff, sizeof(buff), fp) != NULL)
            is_pi5 = 1;
        pclose(fp);
    }

    if (is_pi5)
    {
        Gpio_handle = lgGpiochipOpen(4);
        if (Gpio_handle < 0)
        {
            printf("gpiochip4 open failed\n");
            return -1;
        }
        printf("open pi 5 gpiochip\n");
    }
    else
    {
        Gpio_handle = lgGpiochipOpen(0);
        if (Gpio_handle < 0)
        {
            printf("gpiochip0 open failed\n");
            return -1;
        }
        printf("open pi gpiochip\n");
    }

    return 0;
}

int Lgpio_set_pinmode(int pin_number,int mode)
{
    if(mode == LGPIO_OUTPUT)
    {
        lgGpioClaimOutput(Gpio_handle, 0, pin_number, LGPIO_LOW);
    }
    if(mode == LGPIO_INPUT)
    {
        lgGpioClaimInput(Gpio_handle, LG_SET_PULL_UP,pin_number);		
    }
    return 0;
    
}

int Lgpio_read_pin(int pin_number)
{
    uint8_t res = 0;
    res = lgGpioRead(Gpio_handle,pin_number);
    return (res);	
}

int Lgpio_write_pin(int pin_number, int value)
{
    return lgGpioWrite(Gpio_handle, pin_number, value);
}

void LG_I2C_Init(uint8_t dev_addr)
{
    I2C_handle = lgI2cOpen(1, dev_addr, 0);
}

void LG_SPI_Init(int dev, int chain, int baud)
{
    SPI_handle = lgSpiOpen(dev, chain, baud, 0);
}

void LG_SPI_writebyte(uint8_t value)
{
   lgSpiWrite(SPI_handle,(char*)&value, 1);
}

void LG_SPI_write_bytes(uint8_t *data, uint32_t len)
{
    while(len > 0)
    {
        uint32_t chunk = len > 4096U ? 4096U : len;
        lgSpiWrite(SPI_handle, (char *)data, (int)chunk);
        data += chunk;
        len -= chunk;
    }
}

//freq:0.1-10000
//duty:pwm duty cycle in %:0-100
void LG_PWM(int pin_number, float freq, float duty)
{
    lgTxPwm(Gpio_handle,pin_number,freq,duty,0,0);//for infinite
}

int LG_I2C_Read_Regs(int reg ,uint8_t *data,int len)
{
    return lgI2cReadI2CBlockData(I2C_handle, reg, (char*)data,len);
}
