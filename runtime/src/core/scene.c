#include <cb_engine/core/logger.h>
#include <cb_runtime/bindings/lua_node.h>
#include <cb_runtime/components/sprite.h>
#include <cb_runtime/core/runtime.h>
#include <cb_runtime/core/scene.h>

#include <cJSON.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *read_scene_json_file(const char *path) {
  FILE *file = fopen(path, "rb");
  if (file == NULL) {
    CB_ERROR("Cannot open scene file at: '%s'", path);
    return NULL;
  }

  fseek(file, 0, SEEK_END);
  u32 len = ftell(file);
  fseek(file, 0, SEEK_SET);

  char *buffer = malloc(len + 1);
  if (buffer == NULL) {
    CB_ERROR("Cannot allocate buffer to read scene source.");
    return NULL;
  }

  fread(buffer, 1, len, file);
  fclose(file);

  buffer[len] = '\0';

  return buffer;
}

Scene *scene_new(const char *name, Camera camera) {
  Scene *scene = malloc(sizeof(Scene));
  scene->name = strdup(name);
  scene->nodes = array_list_new(32, sizeof(Node));
  scene->root = node_new(NULL, "Root");
  scene->camera = camera;

  return scene;
}

void scene_destroy(Scene *scene) {
  free(scene->name);
  node_destroy(scene->root);
  array_list_destroy(scene->nodes);
}

// TODO: refactor this function with reflection module.
Scene *scene_from_json(Assets *assets, Camera camera, const char *path) {
  const char *source = read_scene_json_file(path);
  cJSON *json = cJSON_Parse(source);

  cJSON *scene_name = cJSON_GetObjectItem(json, "name");
  cJSON *scene_nodes = cJSON_GetObjectItem(json, "nodes");

  Scene *scene = scene_new(scene_name->valuestring, camera);
  CB_INFO("Loading scene %s...", scene_name->valuestring);

  for (i32 i = 0; i < cJSON_GetArraySize(scene_nodes); i++) {
    cJSON *node_raw = cJSON_GetArrayItem(scene_nodes, i);
    cJSON *node_name = cJSON_GetObjectItem(node_raw, "name");

    Node *node = scene_node_create(scene, node_name->valuestring);
    CB_INFO("Loading node %s...", node_name->valuestring);

    cJSON *node_transform = cJSON_GetObjectItem(node_raw, "transform");
    cJSON *node_sprite = cJSON_GetObjectItem(node_raw, "sprite");
    cJSON *node_script = cJSON_GetObjectItem(node_raw, "script");
    cJSON *node_collider = cJSON_GetObjectItem(node_raw, "collider");

    // load node transform component
    if (node_transform != NULL) {
      cJSON *transform_position =
          cJSON_GetObjectItem(node_transform, "position");
      cJSON *transform_scale = cJSON_GetObjectItem(node_transform, "scale");

      f32 pos_x = cJSON_GetArrayItem(transform_position, 0)->valuedouble;
      f32 pos_y = cJSON_GetArrayItem(transform_position, 1)->valuedouble;
      Vec2 position = VEC2(pos_x, pos_y);

      f32 scale_x = cJSON_GetArrayItem(transform_scale, 0)->valuedouble;
      f32 scale_y = cJSON_GetArrayItem(transform_scale, 1)->valuedouble;
      Vec2 scale = VEC2(scale_x, scale_y);

      Transform transform = transform_create(position, scale);
      node_set_transform(node, transform);

      CB_INFO("Node %s transform component has been loaded.",
              node_name->valuestring);
    }

    // load node sprite component
    if (node_sprite != NULL) {
      cJSON *sprite_texture = cJSON_GetObjectItem(node_sprite, "texture");
      cJSON *sprite_texture_path =
          cJSON_GetObjectItem(node_sprite, "texturePath");
      cJSON *sprite_color = cJSON_GetObjectItem(node_sprite, "color");
      cJSON *sprite_flip = cJSON_GetObjectItem(node_sprite, "flip");

      f32 color_r = cJSON_GetArrayItem(sprite_color, 0)->valuedouble;
      f32 color_g = cJSON_GetArrayItem(sprite_color, 1)->valuedouble;
      f32 color_b = cJSON_GetArrayItem(sprite_color, 2)->valuedouble;
      f32 color_a = cJSON_GetArrayItem(sprite_color, 3)->valuedouble;
      Color color = RGBA(color_r, color_g, color_b, color_a);

      b8 flip_x = cJSON_GetArrayItem(sprite_flip, 0)->valueint;
      b8 flip_y = cJSON_GetArrayItem(sprite_flip, 1)->valueint;

      Texture *texture =
          assets_has_texture(assets, sprite_texture->valuestring)
              ? assets_get_texture(assets, sprite_texture->valuestring)
              : assets_load_texture(assets, sprite_texture_path->valuestring,
                                    sprite_texture->valuestring);

      Sprite sprite = sprite_create(texture, color, flip_x, flip_y);
      node_set_sprite(node, sprite);

      CB_INFO("Node %s sprite component has been loaded.",
              node_name->valuestring);
    }

    // load node script component
    if (node_script != NULL) {
      cJSON *script_path = cJSON_GetObjectItem(node_script, "path");

      Script script = script_new(script_path->valuestring, runtime_get_luavm());
      node_set_script(node, script);

      CB_INFO("Node %s script component has been loaded.",
              node_name->valuestring);
    }

    if (node_collider != NULL) {
      cJSON *collider_size = cJSON_GetObjectItem(node_collider, "size");
      cJSON *collider_is_trigger =
          cJSON_GetObjectItem(node_collider, "isTrigger");

      f32 size_x = cJSON_GetArrayItem(collider_size, 0)->valuedouble;
      f32 size_y = cJSON_GetArrayItem(collider_size, 1)->valuedouble;
      Vec2 size = VEC2(size_x, size_y);

      Collider collider = collider_create(size, collider_is_trigger->valueint);
      node_set_collider(node, collider);

      CB_INFO("Node %s collider component has been loaded.",
              node_name->valuestring);
    }

    CB_INFO("Node %s has been loaded.", node_name->valuestring);
  }

  cJSON_Delete(json);
  return scene;
}

void scene_update(Scene *scene) {
  for (u32 i = 0; i < array_list_length(scene->nodes); i++) {
    Node *node = array_list_at(scene->nodes, i);
    if (node == NULL) {
      CB_ERROR("Invalid node found during %s update.", scene->name);
      continue;
    }

    if (node->script == NULL)
      continue;

    Application *app = runtime_get_application();

    lua_State *L = runtime_get_luavm();
    lua_rawgeti(L, LUA_REGISTRYINDEX, node->script->ref);
    lua_getfield(L, -1, "Update");

    if (!lua_isfunction(L, -1)) {
      lua_pop(L, 2);
      CB_DEBUG("Script in %s dont have an update function.",
               node->script->path);
      continue;
    }

    lua_newtable(L);
    lua_push_node(L, node);
    lua_setfield(L, -2, "node");
    lua_pushnumber(L, application_delta_time(app));

    if (lua_pcall(L, 2, 0, 0) != LUA_OK) {
      const char *error = lua_tostring(L, -1);
      CB_ERROR("Lua Error\n Script Path: %s\n Error: %s", node->script->path,
               error);
      lua_pop(L, 1);
    }

    lua_pop(L, 1);
  }
}

void scene_physics_update(Scene *scene) {
  for (u32 i = 0; i < array_list_length(scene->nodes); i++) {
    Node *curr = array_list_at(scene->nodes, i);
    if (curr == NULL || curr->transform == NULL || curr->collider == NULL)
      continue;

    for (u32 j = i + 1; j < array_list_length(scene->nodes); j++) {
      Node *other = array_list_at(scene->nodes, j);
      if (other == NULL || other->transform == NULL || other->collider == NULL)
        continue;

      Rect curr_bounds =
          collider_world_bounds(curr->collider, curr->transform->position);
      Rect other_bounds =
          collider_world_bounds(other->collider, other->transform->position);

      if (!rect_intersects(curr_bounds, other_bounds))
        continue;

      Rect prev_bounds = collider_world_bounds(
          curr->collider, curr->transform->previous_position);

      if (curr->collider->is_trigger && other->collider->is_trigger) {
        // prev in left
        if (rect_right(prev_bounds) <= rect_left(other_bounds)) {
          curr->transform->position.x -=
              rect_right(curr_bounds) - rect_left(other_bounds);
          // prev in right
        } else if (rect_left(prev_bounds) >= rect_right(other_bounds)) {
          curr->transform->position.x +=
              rect_right(other_bounds) - rect_left(curr_bounds);
        }

        // prev in top
        if (rect_bottom(prev_bounds) >= rect_top(other_bounds)) {
          curr->transform->position.y +=
              rect_top(other_bounds) - rect_bottom(curr_bounds);

          // prev in bottom
        } else if (rect_top(prev_bounds) <= rect_bottom(other_bounds)) {
          curr->transform->position.y -=
              rect_top(curr_bounds) - rect_bottom(other_bounds);
        }

        curr_bounds =
            collider_world_bounds(curr->collider, curr->transform->position);
      }

      // running colision event in node "a"
      if (curr->script != NULL) {
        lua_State *L = runtime_get_luavm();
        lua_rawgeti(L, LUA_REGISTRYINDEX, curr->script->ref);
        lua_getfield(L, -1, "OnCollide");

        if (!lua_isfunction(L, -1)) {
          lua_pop(L, 2);
          continue;
        }

        lua_newtable(L);
        lua_push_node(L, curr);
        lua_setfield(L, -2, "node");

        // other param in OnCollide
        lua_push_node(L, curr);

        if (lua_pcall(L, 2, 0, 0) != LUA_OK) {
          const char *error = lua_tostring(L, -1);
          CB_ERROR("Lua Error\n Script Path: %s\n Error: %s",
                   curr->script->path, error);
          lua_pop(L, 1);
        }

        lua_pop(L, 1);
      }

      // running colision event in node "b"
      if (other->script != NULL) {
        lua_State *L = runtime_get_luavm();
        lua_rawgeti(L, LUA_REGISTRYINDEX, other->script->ref);
        lua_getfield(L, -1, "OnCollide");

        if (!lua_isfunction(L, -1)) {
          lua_pop(L, 2);
          continue;
        }

        lua_newtable(L);
        lua_push_node(L, other);
        lua_setfield(L, -2, "node");

        // other param in OnCollide
        lua_push_node(L, other);

        if (lua_pcall(L, 2, 0, 0) != LUA_OK) {
          const char *error = lua_tostring(L, -1);
          CB_ERROR("Lua Error\n Script Path: %s\n Error: %s",
                   other->script->path, error);
          lua_pop(L, 1);
        }

        lua_pop(L, 1);
      }
    }
  }
}

void scene_draw(Scene *scene, Renderer *renderer) {
  renderer_set_projection(renderer, scene->camera.projection);
  renderer_set_view(renderer, scene->camera.view);

  for (u32 i = 0; i < array_list_length(scene->nodes); i++) {
    Node *node = array_list_at(scene->nodes, i);
    if (node == NULL || node->sprite == NULL || node->transform == NULL)
      continue;

    renderer_draw_texture(renderer, node->transform->position,
                          node->transform->scale, node->sprite->texture,
                          node->sprite->color);
  }
}

Camera *scene_get_camera(Scene *scene) { return &scene->camera; }

Node *scene_find_node(Scene *scene, const char *name) {
  for (u32 i = 0; i < array_list_length(scene->nodes); i++) {
    Node *node = array_list_at(scene->nodes, i);
    if (node == NULL)
      continue;

    if (strcmp(node->name, name) == 0) {
      return node;
    }
  }

  return NULL;
}

Node *scene_node_create(Scene *scene, const char *name) {
  Node *node = node_new(scene->root, name);
  u32 node_index = array_list_push(scene->nodes, node);

  // free source because array_list_push create a copy
  free(node);

  return array_list_at(scene->nodes, node_index);
}
