#include <cb_runtime/components/transform.h>

Transform transform_create(Vec2 position, Vec2 scale) {
  return (Transform){
      .position = position, .previous_position = position, .scale = scale};
}
