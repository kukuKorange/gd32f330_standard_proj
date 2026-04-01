/*!
    \file    timer.c
    \brief   TIMER driver for GD32F3x0

    \version 2022-03-06, V1.0.0, demo for GD32F3x0
*/

/*
    Copyright (c) 2022, GigaDevice Semiconductor Inc.
*/

#include "timer.h"

/* internal timer counter for timing events */
volatile uint32_t timer_ms_counter = 0;

/*!
    \brief      initialize TIMER2 for 1ms interrupt
    \param[in]  none
    \param[out] none
    \retval     none
*/
void timer_init(void)
{
    /* enable TIMER2 clock */
    rcu_periph_clock_enable(RCU_TIMER2);
    
    /* reset TIMER2 */
    rcu_periph_reset_enable(RCU_TIMER2RST);
    rcu_periph_reset_disable(RCU_TIMER2RST);
    
    timer_ms_counter = 0;
    
    /* TIMER2 is a 32-bit timer
     * SystemCoreClock = 108MHz
     * Prescaler = 107 (0-based), so clock frequency = 108MHz / 108 = 1MHz
     * Counter period (ARR) = 999 (0-based), so 1MHz / 1000 = 1kHz (1ms interrupt)
     */
    timer_prescaler_config(TIMER2, 107, TIMER_PSC_RELOAD_NOW);
    timer_autoreload_value_config(TIMER2, 999);
    
    /* clear update flag */
    timer_flag_clear(TIMER2, TIMER_FLAG_UP);
    
    /* enable update interrupt */
    timer_interrupt_flag_clear(TIMER2, TIMER_INT_FLAG_UP);
    timer_interrupt_enable(TIMER2, TIMER_INT_UP);
    
    /* enable TIMER2 interrupt in NVIC */
    nvic_irq_enable(TIMER2_IRQn, 0, 0);
    
    /* enable TIMER2 */
    timer_enable(TIMER2);
}

/*!
    \brief      enable TIMER2
    \param[in]  none
    \param[out] none
    \retval     none
*/
void timer_enable(void)
{
    timer_enable(TIMER2);
}

/*!
    \brief      disable TIMER2
    \param[in]  none
    \param[out] none
    \retval     none
*/
void timer_disable(void)
{
    timer_disable(TIMER2);
}

/*!
    \brief      get current timer millisecond counter
    \param[in]  none
    \param[out] none
    \retval     timer counter value in milliseconds
*/
uint32_t timer_get_count(void)
{
    return timer_ms_counter;
}

/*!
    \brief      TIMER2 interrupt handler
    \param[in]  none
    \param[out] none
    \retval     none
*/
void TIMER2_IRQHandler(void)
{
    if(timer_flag_get(TIMER2, TIMER_FLAG_UP)){
        timer_flag_clear(TIMER2, TIMER_FLAG_UP);
        timer_ms_counter++;
    }
}
