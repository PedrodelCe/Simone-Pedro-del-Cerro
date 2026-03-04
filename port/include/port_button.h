/**
 * @file port_button.h
 * @brief Header for the portable functions to interact with the HW of the buttons. The functions must be implemented in the platform-specific code.
 * @author alumno1
 * @author alumno2
 * @date fecha
 */

#ifndef PORT_BUTTON_H_
#define PORT_BUTTON_H_
#define PORT_USER_BUTTON_ID 0 /*!< button identifier */
#define PORT_USER_BUTTON_DEBOUNCE_TIME_MS 150 /*!< waiting time in MS to avoid bouncing */


/* Includes ------------------------------------------------------------------*/
/* Standard C includes */
#include <stdint.h>
#include <stdbool.h>


/* Defines and enums ----------------------------------------------------------*/
/* Defines */
// Define here all the button identifiers that are used in the system
/**
 * @brief 
 * 
 * 
 * @param button_id 
 */
void port_button_init(uint8_t button_id);


/**
 * @brief Initialize the button hardware.
 * 
 * @param button_id Button ID.
 */
bool port_button_get_pressed(uint32_t button_id);

/* Function prototypes and explanation -------------------------------------------------*/

#endif