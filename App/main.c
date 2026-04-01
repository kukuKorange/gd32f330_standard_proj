/*!
    \file    main.c
    \brief   UART periodic print demo
    
    \version 2022-03-06, V1.0.0, demo for GD32F3x0
*/

/*
    Copyright (c) 2022, GigaDevice Semiconductor Inc.
*/

#include "gd32f3x0.h"
#include "systick.h"
#include "uart.h"
#include "timer.h"

/*!
    \brief      main function
    \param[in]  none
    \param[out] none
    \retval     none
*/
int main(void)
{
    uint32_t last_print_time = 0;
    uint32_t current_time = 0;
    uint32_t print_interval = 1000;  /* print every 1000ms (1 second) */
    uint32_t count = 0;
    
    /* initialize systick for delay functions */
    systick_config();
    
    /* initialize UART0 for serial communication */
    uart_init();
    
    /* initialize TIMER2 for millisecond timing */
    app_timer_init();
    
    /* print welcome message */
    uart_put_string("\n");
    uart_put_string("=================================\r\n");
    uart_put_string("GD32F330 UART Timer Print Demo\r\n");
    uart_put_string("=================================\r\n");
    uart_printf("System Clock: %u Hz\r\n", SystemCoreClock);
    uart_put_string("Starting periodic print in 1 second...\r\n");
    uart_put_string("=================================\r\n\n");
    
    /* delay 1 second before starting main loop */
    delay_1ms(1000);
    
    /* main loop */
    while(1){
        /* get current timer count in milliseconds */
        current_time = app_timer_get_count();
        
        /* check if it's time to print (every print_interval milliseconds) */
        if(current_time - last_print_time >= print_interval){
            last_print_time = current_time;
            count++;
            
            /* print information to UART */
            uart_printf(">>> Count: %u | Time: %u ms\r\n", count, current_time);
            
            /* optional: print additional info every 5 seconds */
            if(count % 5 == 0){
                uart_printf("    [5-second mark reached]\r\n");
            }
            
            /* optional: print every 10 seconds */
            if(count % 10 == 0){
                uart_printf("    [10-second mark reached]\r\n");
            }
        }
    }
}
