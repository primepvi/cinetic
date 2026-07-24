#ifndef CB_ASSETS_H
#define CB_ASSETS_H

#include <cb_engine/core/array_list.h>
#include <cb_engine/core/hashmap.h>
#include <cb_engine/gl/texture.h>
#include <cb_engine/types.h>

typedef enum {
  ASSET_INVALID = -1,
  ASSET_TEXTURE,
} AssetKind;

typedef struct {
  AssetKind kind;
  u32 index;
} Asset;

typedef struct {
  CB_OWNED ArrayList *textures;
  CB_OWNED HashMap *handles;
} Assets;

Assets *assets_new(void);
void assets_destroy(Assets *assets);

CB_API Texture *assets_load_texture(Assets *assets, const char *path,
                                     const char *name);
CB_API Texture *assets_get_texture(Assets *assets, const char *name);
CB_API b8 assets_has_texture(Assets *assets, const char *name);

#endif
