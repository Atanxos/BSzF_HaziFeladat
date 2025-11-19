#ifndef LCD_H
#define LCD_H
#include "segmentlcd_individual.h"


struct snake{
  SegmentLCD_LowerCharSegments_TypeDef SnakeSegment[44][SEGMENT_LCD_NUM_OF_LOWER_CHARS];
  int head;
  int size;
  int points;
  int direction_x;
  int direction_y;
};


typedef enum {
    SEG_A = 0,
    SEG_B,
    SEG_C,
    SEG_D,
    SEG_E,
    SEG_F,
    SEG_G,
    SEG_H,
    SEG_J,
    SEG_K,
    SEG_M
} SegmentID;


void Snake_init(struct snake*);

void Sum_ForArray(struct snake*, SegmentLCD_LowerCharSegments_TypeDef*);
void SetNextSegment(struct snake*);
void move_horizontal (struct snake*);
void move_vertical (struct snake*);
void move_snake(struct snake*);

void draw_snake_test(void);
void move_snake_test(void);

#endif

