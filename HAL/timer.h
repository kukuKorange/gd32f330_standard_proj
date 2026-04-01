/*!
    \file    timer.h
    \brief   TIMER driver header file for GD32F3x0

    \version 2022-03-06, V1.0.0, demo for GD32F3x0
*/

/*
    Copyright (c) 2022, GigaDevice Semiconductor Inc.
*/

#ifndef TIMER_H
#define TIMER_H

#include "gd32f3x0.h"
#include <stdint.h>

/* function declarations */
void timer_init(void);
void timer_enable(void);
void timer_disable(void);
uint32_t timer_get_count(void);

#endif /* TIMER_H */
