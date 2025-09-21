#include "stm32f10x.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_spi.h"
#include "stm32f10x_usart.h"
#include <stdio.h>

/* --------- Khai báo hàm --------- */
void USART1_Init(void);
void USART1_SendChar(char c);
void USART1_SendString(const char *s);
void SPI1_Init_Master(void);
uint8_t SPI1_Transfer(uint8_t data);
void MAX7219_Send(uint8_t address, uint8_t data);
void MAX7219_Init(void);

/* --------- Main --------- */
int main(void)
{
    SystemInit();
    USART1_Init();
    SPI1_Init_Master();

    USART1_SendString("STM32 SPI -> MAX7219 demo\r\n");

    MAX7219_Init();   // kh?i t?o MAX7219

    // G?i s? 7 lên digit 1
    MAX7219_Send(1, 7);

    USART1_SendString("Da gui so 7 den MAX7219 va hien thi len LED\r\n");

    while (1) {
        // vòng l?p vô t?n
    }
}

/* --------- UART --------- */
void USART1_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1, ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;
    USART_InitTypeDef USART_InitStruct;

    // PA9 (TX)
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // PA10 (RX)
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    USART_InitStruct.USART_BaudRate = 115200;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART1, &USART_InitStruct);

    USART_Cmd(USART1, ENABLE);
}

void USART1_SendChar(char c)
{
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    USART_SendData(USART1, (uint16_t)c);
}

void USART1_SendString(const char *s)
{
    while (*s) USART1_SendChar(*s++);
}

/* --------- SPI --------- */
void SPI1_Init_Master(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1 | RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;
    SPI_InitTypeDef SPI_InitStruct;

    // PA5 = SCK, PA7 = MOSI
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_7;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // PA6 = MISO
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // PA4 = CS
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);
    GPIO_SetBits(GPIOA, GPIO_Pin_4);

    SPI_I2S_DeInit(SPI1);
    SPI_InitStruct.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
    SPI_InitStruct.SPI_Mode = SPI_Mode_Master;
    SPI_InitStruct.SPI_DataSize = SPI_DataSize_8b;
    SPI_InitStruct.SPI_CPOL = SPI_CPOL_Low;      // Mode 0
    SPI_InitStruct.SPI_CPHA = SPI_CPHA_1Edge;    // Mode 0
    SPI_InitStruct.SPI_NSS = SPI_NSS_Soft;
    SPI_InitStruct.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_16;
    SPI_InitStruct.SPI_FirstBit = SPI_FirstBit_MSB;
    SPI_InitStruct.SPI_CRCPolynomial = 7;
    SPI_Init(SPI1, &SPI_InitStruct);

    SPI_Cmd(SPI1, ENABLE);
}

uint8_t SPI1_Transfer(uint8_t data)
{
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
    SPI_I2S_SendData(SPI1, data);

    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET);
    return (uint8_t)SPI_I2S_ReceiveData(SPI1);
}

/* --------- MAX7219 --------- */
void MAX7219_Send(uint8_t address, uint8_t data)
{
    GPIO_ResetBits(GPIOA, GPIO_Pin_4); // CS low
    SPI1_Transfer(address);
    SPI1_Transfer(data);
    GPIO_SetBits(GPIOA, GPIO_Pin_4);   // CS high
}

void MAX7219_Init(void)
{
    MAX7219_Send(0x0C, 0x01); // normal operation
    MAX7219_Send(0x09, 0xFF); // decode mode cho t?t c? digit
    MAX7219_Send(0x0B, 0x07); // scan limit = 8 digit
    MAX7219_Send(0x0A, 0x08); // intensity = m?c sáng trung bình
    MAX7219_Send(0x0F, 0x00); // test display off
}
