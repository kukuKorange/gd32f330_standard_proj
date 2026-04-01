/*!
    \file    uart.h
    \brief   UART driver header file for GD32F3x0

    \version 2022-03-06, V1.0.0, demo for GD32F3x0
*/

/*
    Copyright (c) 2022, GigaDevice Semiconductor Inc.
*/

#ifndef UART_H
#define UART_H

#include "gd32f3x0_gpio.h"
#include "gd32f3x0_usart.h"
#include "gd32f3x0_rcu.h"

/* function declarations */
void uart_init(void);
void uart_put_char(char ch);
void uart_put_string(const char *str);
int uart_printf(const char *fmt, ...);

#endif /* UART_H */
