/**
 * @file interr.c
 * @brief Interrupt service routines for the STM32F4 platform.
 * @author SDG2. Román Cárdenas (r.cardenas@upm.es) and Josué Pagán (j.pagan@upm.es)
 * @date 2026-01-01
 */
// Include HW dependencies:
#include "port_system.h"
#include "stm32f4_system.h"
#include "port_button.h"
#include "stm32f4_button.h"

// Include headers of different port elements:

//------------------------------------------------------
// INTERRUPT SERVICE ROUTINES
//------------------------------------------------------
/**
 * @brief Interrupt service routine for the System tick timer (SysTick).
 *
 * @note This ISR is called when the SysTick timer generates an interrupt.
 * The program flow jumps to this ISR and increments the tick counter by one millisecond.
 *
 * > **TO-DO alumnos:**
 * >
 * > ✅ 1. **Increment the System tick counter `msTicks` in 1 count.** To do so, use the function `port_system_get_millis()` and `port_system_set_millis()`.
 *
 * @warning **The variable `msTicks` must be declared volatile!** Just because it is modified by a call of an ISR, in order to avoid [*race conditions*](https://en.wikipedia.org/wiki/Race_condition). **Added to the definition** after *static*.
 *
 */
void SysTick_Handler(void){
    /* Increment the System tick counter (msTicks) by one millisecond */
    port_system_set_millis(port_system_get_millis() + 1);
}	


void EXTI15_10_IRQHandler(void)
{
    /* ISR user button */
    if (EXTI->PR & BIT_POS_TO_MASK(buttons_arr[PORT_USER_BUTTON_ID].pin))
    {
        // Obtenemos el puerto y el pin usando el índice PORT_USER_BUTTON_ID
        GPIO_TypeDef *port = buttons_arr[PORT_USER_BUTTON_ID].p_port;
        uint8_t pin = buttons_arr[PORT_USER_BUTTON_ID].pin;

        // Leemos el estado actual del pin para identificar el flanco
        uint8_t pin_value = stm32f4_system_gpio_read(port, pin);

        if (pin_value == HIGH) 
        {
            buttons_arr[PORT_USER_BUTTON_ID].flag_pressed = false;
        }
        else 
        {
            buttons_arr[PORT_USER_BUTTON_ID].flag_pressed = true;
        }

        // Escribimos un '1' en el bit correspondiente para limpiar la interrupción
        EXTI->PR = BIT_POS_TO_MASK(pin); 
    }
}
