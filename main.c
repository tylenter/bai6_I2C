#include "stm32f10x.h"
#include <stdio.h>

#define DS1307_ADDRESS 0xD0 
void GPIO_Configuration(void);
void I2C_Configuration(void);
void UART_Configuration(void);
void UART_SendChar(char c);
void UART_SendString(char* s);
uint8_t BCD_to_Decimal(uint8_t bcd);
uint8_t Decimal_to_BCD(uint8_t decimal);
void DS1307_SetTime(uint8_t sec, uint8_t min, uint8_t hour, uint8_t dow, uint8_t day, uint8_t month, uint8_t year);
void DS1307_GetTime(uint8_t* sec, uint8_t* min, uint8_t* hour, uint8_t* dow, uint8_t* day, uint8_t* month, uint8_t* year);

void delay_ms(uint32_t ms) {
    for (uint32_t i = 0; i < ms; i++)
        for (uint32_t j = 0; j < 5000; j++);
}


int main(void) {
    uint8_t sec, min, hour, dow, day, month, year;
    char buffer[50];

    GPIO_Configuration();
    I2C_Configuration();
    UART_Configuration();

    UART_SendString("STM32 I2C DS1307 RTC\r\n");

    DS1307_SetTime(00, 55, 13, 5, 21, 9, 25);

    while (1) {
        DS1307_GetTime(&sec, &min, &hour, &dow, &day, &month, &year);

        sprintf(buffer, "Time: %02d:%02d:%02d Date: %02d/%02d/20%02d\r\n", hour, min, sec, day, month, year);
        UART_SendString(buffer);

        delay_ms(10000);
    }
}

void GPIO_Configuration(void) {
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP; 
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
}

void I2C_Configuration(void) {
    I2C_InitTypeDef I2C_InitStructure;
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);

    I2C_InitStructure.I2C_ClockSpeed = 100000; 
    I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
    I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
    I2C_InitStructure.I2C_OwnAddress1 = 0;
    I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
    I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;

    I2C_Init(I2C1, &I2C_InitStructure);
    I2C_Cmd(I2C1, ENABLE);
}

void UART_Configuration(void) {
    USART_InitTypeDef USART_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);

    USART_InitStructure.USART_BaudRate = 9600;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx;

    USART_Init(USART1, &USART_InitStructure);
    USART_Cmd(USART1, ENABLE);
}

void UART_SendChar(char c) {
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    USART_SendData(USART1, c);
}

void UART_SendString(char* s) {
    while (*s) {
        UART_SendChar(*s++);
    }
}

uint8_t BCD_to_Decimal(uint8_t bcd) {
    return ((bcd & 0xF0) >> 4) * 10 + (bcd & 0x0F);
}

uint8_t Decimal_to_BCD(uint8_t decimal) {
    return ((decimal / 10) << 4) | (decimal % 10);
}

void DS1307_SetTime(uint8_t sec, uint8_t min, uint8_t hour, uint8_t dow, uint8_t day, uint8_t month, uint8_t year) {

    while (I2C_GetFlagStatus(I2C1, I2C_FLAG_BUSY));

    I2C_GenerateSTART(I2C1, ENABLE);
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT));

    I2C_Send7bitAddress(I2C1, DS1307_ADDRESS, I2C_Direction_Transmitter);
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));

    I2C_SendData(I2C1, 0x00);
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));

    I2C_SendData(I2C1, Decimal_to_BCD(sec));
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));
    I2C_SendData(I2C1, Decimal_to_BCD(min));
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));
    I2C_SendData(I2C1, Decimal_to_BCD(hour));
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));
    I2C_SendData(I2C1, Decimal_to_BCD(dow));
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));
    I2C_SendData(I2C1, Decimal_to_BCD(day));
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));
    I2C_SendData(I2C1, Decimal_to_BCD(month));
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));
    I2C_SendData(I2C1, Decimal_to_BCD(year));
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));

    I2C_GenerateSTOP(I2C1, ENABLE);
}

void DS1307_GetTime(uint8_t* sec, uint8_t* min, uint8_t* hour, uint8_t* dow, uint8_t* day, uint8_t* month, uint8_t* year) {
    while (I2C_GetFlagStatus(I2C1, I2C_FLAG_BUSY));

    I2C_GenerateSTART(I2C1, ENABLE);
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT));

    I2C_Send7bitAddress(I2C1, DS1307_ADDRESS, I2C_Direction_Transmitter);
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));
   
    I2C_SendData(I2C1, 0x00);
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));

    I2C_GenerateSTART(I2C1, ENABLE);
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT));

    I2C_Send7bitAddress(I2C1, DS1307_ADDRESS, I2C_Direction_Receiver);
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED));
    for (int i = 0; i < 6; i++) {
        while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_RECEIVED));
        if (i == 0) *sec = BCD_to_Decimal(I2C_ReceiveData(I2C1) & 0x7F); //
        else if (i == 1) *min = BCD_to_Decimal(I2C_ReceiveData(I2C1));
        else if (i == 2) *hour = BCD_to_Decimal(I2C_ReceiveData(I2C1));
        else if (i == 3) *dow = BCD_to_Decimal(I2C_ReceiveData(I2C1));
        else if (i == 4) *day = BCD_to_Decimal(I2C_ReceiveData(I2C1));
        else if (i == 5) *month = BCD_to_Decimal(I2C_ReceiveData(I2C1));
    }
    
    I2C_AcknowledgeConfig(I2C1, DISABLE);
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_RECEIVED));
    *year = BCD_to_Decimal(I2C_ReceiveData(I2C1));

    I2C_GenerateSTOP(I2C1, ENABLE);
    I2C_AcknowledgeConfig(I2C1, ENABLE);
}
