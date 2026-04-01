/*!
    \file    timer.c
    \brief   TIMER driver for GD32F3x0

    \version 2022-03-06, V1.0.0, demo for GD32F3x0
*/

/*
    Copyright (c) 2022, GigaDevice Semiconductor Inc.
*/

#include "timer.h"

volatile uint32_t timer_ms_counter = 0;

void app_timer_init(void)
{
    rcu_periph_clock_enable(RCU_TIMER2);
    rcu_periph_reset_enable(RCU_TIMER2RST);
    rcu_periph_reset_disable(RCU_TIMER2RST);

    timer_ms_counter = 0U;

    timer_prescaler_config(TIMER2, 107U, TIMER_PSC_RELOAD_NOW);
    timer_autoreload_value_config(TIMER2, 999U);

    timer_flag_clear(TIMER2, TIMER_FLAG_UP);
    timer_interrupt_flag_clear(TIMER2, TIMER_INT_FLAG_UP);
    timer_interrupt_enable(TIMER2, TIMER_INT_UP);
    nvic_irq_enable(TIMER2_IRQn, 0U, 0U);

    timer_enable(TIMER2);
}

void app_timer_start(void)
{
    timer_enable(TIMER2);
}

void app_timer_stop(void)
{
    timer_disable(TIMER2);
}

uint32_t app_timer_get_count(void)
{
    return timer_ms_counter;
}

void TIMER2_IRQHandler(void)
{
    if(SET == timer_flag_get(TIMER2, TIMER_FLAG_UP)) {
        timer_flag_clear(TIMER2, TIMER_FLAG_UP);
        timer_ms_counter++;
    }
}
