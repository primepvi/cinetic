#ifndef CB_SCENE_H
#define CB_SCENE_H

#include <cb_engine/core/array_list.h>
#include <cb_engine/renderer/renderer.h>

#include <cb_runtime/components/sprite.h>
#include <cb_runtime/core/assets.h>
#include <cb_runtime/core/camera.h>
#include <cb_runtime/core/node.h>

typedef struct {
  CB_OWNED char *name;
  CB_OWNED Node *root;
  CB_OWNED ArrayList *nodes;
  Camera camera;
} Scene;

CB_API Scene *scene_new(const char *name, Camera camera);
CB_API Scene *scene_from_json(Assets *assets, Camera camera, const char *path);

CB_API void scene_destroy(Scene *scene);

CB_API Camera *scene_get_camera(Scene *scene);

CB_API void scene_draw(Scene *scene, Renderer *renderer);
CB_API void scene_update(Scene *scene);
CB_API void scene_physics_update(Scene *scene);

CB_API Node *scene_find_node(Scene *scene, const char *name);
CB_API Node *scene_node_create(Scene *scene, const char *name);

#endif
