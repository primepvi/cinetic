#include <cb_runtime/core/assets.h>
#include <stdlib.h>

Assets *assets_new(void) {
  Assets *assets = malloc(sizeof(Assets));

  assets->textures = array_list_new(128, sizeof(Texture));
  assets->handles = hashmap_new(128);

  Texture tex = texture_white_1x1();
  u32 tex_handle = array_list_push(assets->textures, &tex);
  hashmap_put(assets->handles, "internal/1x1", sizeof(Asset),
              &(Asset){ASSET_TEXTURE, tex_handle});

  return assets;
}

void assets_destroy(Assets *assets) {
  for (u32 i = 0; i < array_list_length(assets->textures); i++) {
    Texture *texture = array_list_at(assets->textures, i);
    if (texture != NULL)
      texture_free(texture);
  }

  array_list_destroy(assets->textures);
  hashmap_destroy(assets->handles);
  free(assets);
}

Texture *assets_load_texture(Assets *assets, const char *path,
                             const char *name) {

  Texture texture = texture_from_file(path, true);
  u32 texture_handle = array_list_push(assets->textures, &texture);
  Asset texture_asset = {ASSET_TEXTURE, texture_handle};
  hashmap_put(assets->handles, name, sizeof(Asset), &texture_asset);

  // returning texture ptr
  return array_list_at(assets->textures, texture_handle);
}

Texture *assets_get_texture(Assets *assets, const char *name) {
  Asset *texture_asset = hashmap_get(assets->handles, name);
  return texture_asset->kind == ASSET_TEXTURE
             ? array_list_at(assets->textures, texture_asset->index)
             : NULL;
}

b8 assets_has_texture(Assets *assets, const char *name) {
  Asset *texture_asset = hashmap_get(assets->handles, name);
  return texture_asset->kind == ASSET_TEXTURE ? true : false;
}
