#include <cb_runtime/components/sprite.h>

Sprite sprite_create(Texture *texture, Color color, b8 flip_x, b8 flip_y) {
  return (Sprite){
      .texture = texture,
      .color = color,
      .flip_x = flip_x,
      .flip_y = flip_y,
  };
}

void sprite_flip_horizontal(Sprite *sprite) {
  sprite->flip_x = !sprite->flip_x;
}

void sprite_flip_vertical(Sprite *sprite) { sprite->flip_y = !sprite->flip_y; }
