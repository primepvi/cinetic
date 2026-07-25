#include <cb_engine/math/rect.h>

Rect rect_from_axis(f32 left, f32 right, f32 top, f32 bottom) {
  return RECT(left, top, right - left, top - bottom);
}

b8 rect_contains(Rect rect, Vec2 point) {
  f32 left = rect.position.x;
  f32 right = rect.position.x + rect.size.x;
  f32 top = rect.position.y;
  f32 bottom = rect.position.y - rect.size.y;

  return point.x >= left && point.x <= right && point.y <= top &&
         point.y >= bottom;
}

b8 rect_intersects(Rect a, Rect b) {
  f32 a_left = a.position.x;
  f32 b_left = b.position.x;

  f32 a_right = a.position.x + a.size.x;
  f32 b_right = b.position.x + b.size.x;

  f32 a_top = a.position.y;
  f32 b_top = b.position.y;

  f32 a_bottom = a.position.y - a.size.y;
  f32 b_bottom = b.position.y - b.size.y;

  return a_right >= b_left && a_left <= b_right && a_top >= b_bottom &&
         a_bottom <= b_top;
}

f32 rect_left(Rect rect) { return rect.position.x; }
f32 rect_right(Rect rect) { return rect.position.x + rect.size.x; }
f32 rect_top(Rect rect) { return rect.position.y; }
f32 rect_bottom(Rect rect) { return rect.position.y - rect.size.y; }
