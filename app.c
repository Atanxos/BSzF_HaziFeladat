/***************************************************************************//**
 * @file
 * @brief Top level application functions
 *******************************************************************************

/***************************************************************************//**
 * @file     app.c
 * @brief    EFM32 Segment LCD Display driver extension demonstration
 *
 * @details  mikrovezérlő UART0 perifériája és a Board Controller összekötése
 *
 * Created on:  2025. 11. 11.
 *
 * Updated on:
 *
 * Author:      Felső Fruzsina
 *              Szabó Patrik
 ******************************************************************************/

/***************************************************************************//**
 * Includes
 ******************************************************************************/

#include "em_device.h"
#include "stdbool.h"
#include "em_cmu.h"
#include "em_usart.h"
#include "em_gpio.h"
#include "segmentlcd.h"
#include <stdio.h>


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

USART_InitAsync_TypeDef UART0_init = USART_INITASYNC_DEFAULT;//UART0 periféria inicializálásához szükséges struktúra

void app_init(void)
{
    //Órajel----------------------------------------------
    CMU_ClockEnable(cmuClock_GPIO, true);                 //GPIO órajel engedélyezés
    CMU_ClockEnable(cmuClock_UART0, true);                //UART órajel engedélyezés
    //GPIO alaphelyzet------------------------------------
    GPIO_PinModeSet(gpioPortF, 7, gpioModePushPull, 1);
    GPIO_PinModeSet(gpioPortE, 0, gpioModePushPull, 1);   //Portok inicializálása: Output port. Tisztán digitális
    GPIO_PinModeSet(gpioPortE, 1, gpioModeInput, 0);      //Portok inicializálása: Input port.
    USART_InitAsync(UART0, &UART0_init);                  //UART inicializálása
    //UART jeleinek kivezetése----------------------------
    //UART0->ROUTE |= UART_ROUTE_LOCATION_LOC1;             //RX TX fizikai lábakhoz rendeklése
    //UART0->ROUTE |= UART_ROUTE_TXPEN | UART_ROUTE_RXPEN;  //RX TX jelek engedélyezése
    UART0->ROUTE = UART_ROUTE_LOCATION_LOC1 | UART_ROUTE_TXPEN | UART_ROUTE_RXPEN;

    //UART interrupt engedélyezése olvasáshoz
    USART_IntEnable(UART0, USART_IF_RXDATAV);             //Karakter érkezés esetén interrupt kérés
    NVIC_ClearPendingIRQ(UART0_RX_IRQn);                  //Függő megszakítás flagek törlése
    NVIC_EnableIRQ(UART0_RX_IRQn);                        //Megszakítás engedélyezése
    SegmentLCD_Init(false);
}


/***************************************************************************//**
 * App ticking function.
 ******************************************************************************/
void app_process_action(void)
{
  draw_snake_test();
}
