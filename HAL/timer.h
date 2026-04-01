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

#include <stdint.h>
#include "gd32f3x0_timer.h"
#include "gd32f3x0_rcu.h"
#include "gd32f3x0_misc.h"

/* function declarations */
void app_timer_init(void);
void app_timer_start(void);
void app_timer_stop(void);
uint32_t app_timer_get_count(void);

#endif /* TIMER_H */
