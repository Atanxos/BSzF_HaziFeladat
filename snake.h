#ifndef SNAKE_H
#define SNAKE_H
#include "segmentlcd_individual.h"


struct snake{
  SegmentLCD_LowerCharSegments_TypeDef SnakeSegment[44][SEGMENT_LCD_NUM_OF_LOWER_CHARS];
  int head;
  int size;
  int points;
  int direction_x;
  int direction_y;
};


void Snake_init(struct snake*);

void Sum_ForArray(struct snake*, SegmentLCD_LowerCharSegments_TypeDef*);
void SetNextSegment(struct snake*);
void move_horizontal (struct snake*);
void move_vertical (struct snake*);
void move_snake(struct snake*);

void draw_snake_test(void);
void move_snake_test(void);

#endif

