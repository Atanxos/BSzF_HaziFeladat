/***************************************************************************//**
 * @file
 * @brief Top level application functions
 *******************************************************************************
 * # License
 * <b>Copyright 2020 Silicon Laboratories Inc. www.silabs.com</b>
 *******************************************************************************
 *
 * The licensor of this software is Silicon Laboratories Inc. Your use of this
 * software is governed by the terms of Silicon Labs Master Software License
 * Agreement (MSLA) available at
 * www.silabs.com/about-us/legal/master-software-license-agreement. This
 * software is distributed to you in Source Code format and is governed by the
 * sections of the MSLA applicable to Source Code.
 *
 ******************************************************************************/

#include <snake.h>
#include <stdio.h>
#include <stdlib.h>
#include "em_lcd.h"
#include "em_gpio.h"
#include "em_msc.h"
#include "segmentlcd_individual.h"
#include "segmentlcd.h"
#include "uart.h"

//Snake inicializálása. Lenullázzuk, illetve a megadott pozícióba állítjuk
void Snake_init(struct snake *snake)
{
  int i, j;
  for(i=0; i<7; i++)
  {
    for(j=0; j<44; j++)
    {
       snake->SnakeSegment[j][i].a=0;
       snake->SnakeSegment[j][i].b=0;
       snake->SnakeSegment[j][i].c=0;
       snake->SnakeSegment[j][i].d=0;
       snake->SnakeSegment[j][i].e=0;
       snake->SnakeSegment[j][i].f=0;
       snake->SnakeSegment[j][i].g=0;
       snake->SnakeSegment[j][i].h=0;
       snake->SnakeSegment[j][i].j=0;
       snake->SnakeSegment[j][i].k=0;
       snake->SnakeSegment[j][i].m=0;
       snake->SnakeSegment[j][i].n=0;
       snake->SnakeSegment[j][i].p=0;
       snake->SnakeSegment[j][i].q=0;
       snake->SnakeSegment[j][i].raw=0;
       snake->head=0;
       snake->points=0;
       snake->size=1;
       snake->direction_x=1;
       snake->direction_y=0;
    }
  }
  snake->SnakeSegment[0][0].m=1;
  snake->SnakeSegment[0][0].g=1;

  SegmentLCD_LowerCharSegments_TypeDef FullSnake[SEGMENT_LCD_NUM_OF_LOWER_CHARS];
  Sum_ForArray(snake, FullSnake);
  SegmentLCD_LowerSegments(FullSnake);
}

//A tömbként eltárolt pozíciók "összemosása"/"összemaszkolása"
void Sum_ForArray(struct snake* snake, SegmentLCD_LowerCharSegments_TypeDef FullSnake[SEGMENT_LCD_NUM_OF_LOWER_CHARS])
{
  int i,j;
  for(j = 0; j < 7; j++)
  {
      FullSnake[j].raw = 0;                                              //Nullázás
  }
  for(i=0; i<=snake->size; i++)
  {
    for(j=0; j<7;j++)
    {
      FullSnake[j].raw=FullSnake[j].raw | snake->SnakeSegment[i][j].raw; //Bitenkénti vagy művelet
    }
  }
}

//Eltolja a tömböt, az első elemét kinullázza.
void SetNextSegment (struct snake *snake)
{
  int i ,j;
  for (i = snake->size; i > 0; i--)
    {
      for (j = 0; j < 7; j++)
        {
          snake->SnakeSegment[i][j].raw = snake->SnakeSegment[i - 1][j].raw;
        }
    }
  for (i = 0; i < 7; i++)
    {
      snake->SnakeSegment[0][i].raw = 0;
    }
}

//Vízszintes mozgást kezeli
void move_horizontal (struct snake *snake)
{
  if ('x' == UARTVALUE)                             //Ha nem változtatunk irányt
    {
      int newhead=-1;
      if(1==snake->direction_x)
      {
          newhead = snake->head+1;
          newhead = newhead%7;
      }
      else if(-1==snake->direction_x)
      {
          if(0==snake->head)
          {
            newhead=6;
          }
          else
          {
            newhead=snake->head-1;
          }
      }
      else
      {
          printf("baj van");
      }
      snake->SnakeSegment[0][newhead] = snake->SnakeSegment[1][snake->head];    //Előreléptet
      snake->head=newhead;
      int i;
      for(i=0; i<7;i++){
            snake->SnakeSegment[snake->size][i].raw=0;                          //Végét nullázzuk
      }
    }
  else
    {
      int headCorrection=-1;
      if (1 == snake->direction_x && 'j' == UARTVALUE)
        {
          snake->direction_x=0;
          snake->direction_y=-1;
          snake->head++;
          snake->SnakeSegment[0][snake->head].f = 1;
          headCorrection=snake->head-1;
        }
      else if (1 == snake->direction_x && 'b' == UARTVALUE)
        {
          snake->direction_x=0;
          snake->direction_y=1;
          snake->head++;
          snake->SnakeSegment[0][snake->head].e = 1;
          headCorrection=snake->head-1;
        }
      else if (-1 == snake->direction_x && 'j' == UARTVALUE)
        {
          snake->direction_x=0;
          snake->direction_y=1;
          snake->SnakeSegment[0][snake->head].e = 1;
          headCorrection=snake->head;
        }
      else if (-1 == snake->direction_x && 'b' == UARTVALUE)
        {
          snake->direction_x=0;
          snake->direction_y=-1;
          snake->SnakeSegment[0][snake->head].f = 1;
          headCorrection=snake->head;
        }
      if (1088 == snake->SnakeSegment[1][headCorrection].raw) // VISSZATÉRNI
        {
          if (1 == snake->SnakeSegment[0][snake->head].f)
            {
              snake->SnakeSegment[0][snake->head].f = 0;
              snake->SnakeSegment[0][snake->head].e = 1;

            }
          else
            {
              snake->SnakeSegment[0][snake->head].f = 1;
              snake->SnakeSegment[0][snake->head].e = 0;
            }
        }
    }
  int i;
  for(i=0; i<7;i++){
        snake->SnakeSegment[snake->size][i].raw=0;                          //Végét nullázzuk
  }
  if(-1==snake->head)
    {
      snake->head=6;
    }
}

void move_vertical (struct snake *snake)
{
  int newhead;
  if ('x' == UARTVALUE)
    {
      if (1 == snake->SnakeSegment[1][snake->head].e)
        {
          snake->SnakeSegment[0][snake->head].f = 1;
        }
      else if(1 == snake->SnakeSegment[1][snake->head].f)
        {
          snake->SnakeSegment[0][snake->head].e = 1;
        }
    }
  if (1 == snake->direction_y && 'j' == UARTVALUE)
    {
      snake->direction_x=1;
      snake->direction_y=0;
      if (1 == snake->SnakeSegment[1][snake->head].f)
        {
          snake->SnakeSegment[0][snake->head].a = 1;
        }
      else
        {
          snake->SnakeSegment[0][snake->head].g = 1;
          snake->SnakeSegment[0][snake->head].m = 1;
        }
    }
  else if (1 == snake->direction_y && 'b' == UARTVALUE)
    {
      snake->direction_x=-1;
      snake->direction_y=0;
      if(0==snake->head)
      {
          newhead=6;
      }
      else
      {
        newhead=snake->head-1;
      }
      if (1 == snake->SnakeSegment[1][snake->head+1].f)
        {
          snake->SnakeSegment[0][newhead].a = 1;
        }
      else
        {
          snake->SnakeSegment[0][newhead].g = 1;
          snake->SnakeSegment[0][newhead].m = 1;
        }
      snake->head=newhead;
    }
  else if (-1 == snake->direction_y && 'j' == UARTVALUE)
    {

      if(0==snake->head)
      {
          newhead=6;
      }
      else
      {
        newhead=snake->head-1;
      }
      snake->direction_x=-1;
      snake->direction_y=0;
      if (1 == snake->SnakeSegment[1][snake->head].f)
        {
          snake->SnakeSegment[0][newhead].g = 1;
          snake->SnakeSegment[0][newhead].m = 1;
        }
      else if(1 == snake->SnakeSegment[1][snake->head].e)
        {
          snake->SnakeSegment[0][newhead].d = 1;
        }
      snake->head=newhead;
    }
  else if (-1 == snake->direction_y && 'b' == UARTVALUE)
    {
      snake->direction_x=1;
      snake->direction_y=0;
      if (1 == snake->SnakeSegment[1][snake->head].e)
        {
          snake->SnakeSegment[0][snake->head].a = 1;
        }
      else if(1 == snake->SnakeSegment[1][snake->head].f)
        {
          snake->SnakeSegment[0][snake->head].g = 1;
          snake->SnakeSegment[0][snake->head].m = 1;
        }
    }
  int i = 0;
  for (i = 0; i < 7; i++)
    {
      snake->SnakeSegment[snake->size][i].raw=0;
    }
}

void move_snake(struct snake* snake)
{
  SetNextSegment(snake);
  int tmpCase=snake->SnakeSegment[1][snake->head].raw;

  switch(tmpCase) //Switch case 1088ra furin reagál!!! - Esetleg kivenni
  {
    case 1: //a
      move_horizontal(snake);
      break;
    case 2: //b
      break;
    case 4: //c
      break;
    case 8: //d
      move_horizontal(snake);
      break;
    case 16: //e
      move_vertical(snake);
      break;
    case 32: //f
      move_vertical(snake);
      break;
    case 1088: //g,m
      move_horizontal(snake);
      break;
    default:
      printf("Baj van");
  }
  UARTVALUE = 'x';
  SegmentLCD_LowerCharSegments_TypeDef FullSnake[SEGMENT_LCD_NUM_OF_LOWER_CHARS];
  Sum_ForArray(snake, FullSnake);

  sl_udelay_wait(500000);
  SegmentLCD_LowerSegments(FullSnake);
}

void draw_snake_test(void)
{
  SegmentLCD_LowerCharSegments_TypeDef snake[SEGMENT_LCD_NUM_OF_LOWER_CHARS]={0};
  snake[0].m = 1;
  snake[0].g = 1;
  SegmentLCD_LowerSegments(snake);
}

void move_snake_test(void)
{
  SegmentLCD_LowerCharSegments_TypeDef snake[SEGMENT_LCD_NUM_OF_LOWER_CHARS]={0};
    int i;
    for(i=0; i<7; i++){
      snake[i].m = 1;
      snake[i].g = 1;
      snake[i-1].m = 0;
      snake[i-1].g = 0;
     SegmentLCD_LowerSegments(snake);
    sl_udelay_wait(50000);
    }
}


