#pragma once
#include <stdint.h>
#include <stdbool.h>
enum { A=0x40010800, B=0x40010c00, C=0x40011000 };
void io_init(void);
bool mode(unsigned port,unsigned pin,unsigned config);
void output(unsigned port,unsigned pin,bool on);
bool uart_tx(const char *s);
int uart_rx(void);
void spi_init(void);
int spi_byte(uint8_t data);
void i2c_init(void);
bool i2c_write(uint8_t address,const uint8_t *data,unsigned n);
bool adc_init(void);
int adc_sample(void);
void pwm_init(void);
bool pwm(unsigned permille);
void tick_init(void);
extern volatile uint32_t ticks;
