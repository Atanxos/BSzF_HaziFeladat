/***************************************************************************//**
 * Globals
 ******************************************************************************/

/***************************************************************************//**
 * Function definitions
 ******************************************************************************/

/***************************************************************************//**
 * @brief SysTick_Handler
 *   Interrupt Service Routine for system tick counter
 * @note
 *   No wrap around protection
 ******************************************************************************/


/***************************************************************************//**
 * @brief Delays number of msTick Systicks (typically 1 ms)
 * @param dlyTicks Number of ticks to delay
 ******************************************************************************/


/***************************************************************************//**
 * @brief Demo function for upper segments
 ******************************************************************************/

/***************************************************************************//**
 * @brief Demo function for lower segments
 ******************************************************************************/

/***************************************************************************//**
 * Initialize application.
 ******************************************************************************/


#include <snake.h>
#include "em_device.h"
#include "stdbool.h"
#include "em_cmu.h"
#include "em_usart.h"
#include "em_gpio.h"
//---------------------
#include "segmentlcd.h"
#include <stdio.h>
#include "uart.h"

volatile int UARTflag = false;
char UARTVALUE='x';                   //Ide mentjük a beérkező karaktereket. Alapértelmezetten'x'

void UART0_RX_IRQHandler(void)
{
  UARTflag=true;
  GetChar();                            //Bekérjük a beérkező karaktert

  uint32_t flags = USART_IntGet(UART0);
  USART_IntClear(UART0, flags);         //Töröljük a flaget
}

void GetChar(void){
  UARTVALUE = USART_Rx(UART0);
}
