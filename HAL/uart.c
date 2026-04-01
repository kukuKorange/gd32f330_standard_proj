/*!
    \file    uart.c
    \brief   UART driver for GD32F3x0

    \version 2022-03-06, V1.0.0, demo for GD32F3x0
*/

/*
    Copyright (c) 2022, GigaDevice Semiconductor Inc.
*/

#include "uart.h"
#include <stdarg.h>
#include <stdio.h>

/*!
    \brief      initialize UART0 (PA9-TX, PA10-RX) at 115200 baud
    \param[in]  none
    \param[out] none
    \retval     none
*/
void uart_init(void)
{
    /* enable GPIO clock */
    rcu_periph_clock_enable(RCU_GPIOA);
    
    /* enable USART0 clock */
    rcu_periph_clock_enable(RCU_USART0);
    
    /* configure PA9 (TX) and PA10 (RX) */
    /* PA9 - USART0_TX */
    gpio_af_set(GPIOA, GPIO_AF_1, GPIO_PIN_9);
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_9);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);
    
    /* PA10 - USART0_RX */
    gpio_af_set(GPIOA, GPIO_AF_1, GPIO_PIN_10);
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_10);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_10);
    
    /* USART0 parameter configuration */
    usart_deinit(USART0);
    usart_baudrate_set(USART0, 115200U);
    usart_word_length_set(USART0, USART_WL_8BIT);
    usart_stop_bit_set(USART0, USART_STB_1BIT);
    usart_parity_config(USART0, USART_PM_NONE);
    usart_hardware_flow_rts_config(USART0, USART_RTS_DISABLE);
    usart_hardware_flow_cts_config(USART0, USART_CTS_DISABLE);
    usart_receive_config(USART0, USART_RECEIVE_ENABLE);
    usart_transmit_config(USART0, USART_TRANSMIT_ENABLE);
    
    /* enable USART0 */
    usart_enable(USART0);
}

/*!
    \brief      send a single character to UART
    \param[in]  ch: character to send
    \param[out] none
    \retval     none
*/
void uart_put_char(char ch)
{
    usart_data_transmit(USART0, (uint8_t)ch);
    while(RESET == usart_flag_get(USART0, USART_FLAG_TBE));
}

/*!
    \brief      send a string to UART
    \param[in]  str: pointer to string
    \param[out] none
    \retval     none
*/
void uart_put_string(const char *str)
{
    while(*str != '\0'){
        uart_put_char(*str++);
    }
}

/*!
    \brief      printf function via UART
    \param[in]  fmt: format string
    \param[out] none
    \retval     number of characters printed
*/
int uart_printf(const char *fmt, ...)
{
    va_list args;
    int len = 0;
    char buffer[256];
    
    va_start(args, fmt);
    len = vsnprintf(buffer, sizeof(buffer) - 1, fmt, args);
    va_end(args);
    
    if(len > 0){
        uart_put_string(buffer);
    }
    
    return len;
}
