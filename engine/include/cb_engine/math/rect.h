#ifndef CB_RECT_H
#define CB_RECT_H

#include "vec2.h"

typedef struct {
  Vec2 position;
  Vec2 size;
} Rect;

#define RECT(x, y, width, height)                                              \
  (Rect) { .position = VEC2(x, y), .size = VEC2(width, height) }

Rect rect_from_axis(f32 left, f32 right, f32 top, f32 bottom);
b8 rect_contains(Rect rect, Vec2 point);
b8 rect_intersects(Rect a, Rect b);

f32 rect_left(Rect rect);
f32 rect_right(Rect rect);
f32 rect_top(Rect rect);
f32 rect_bottom(Rect rect);

#endif
