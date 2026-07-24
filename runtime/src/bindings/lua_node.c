#include <cb_runtime/bindings/lua_node.h>
#include <cb_runtime/bindings/lua_sprite.h>
#include <cb_runtime/bindings/lua_transform.h>
#include <cb_runtime/core/runtime.h>

#include <lauxlib.h>
#include <string.h>

static i32 lua_node_find_component(lua_State *L) {
  Node *node = luaL_checkudata(L, 1, "Node");
  const char *component_name = luaL_checkstring(L, 2);

  Assets *assets = runtime_get_assets();

  if (strcmp(component_name, "Transform") == 0) {
    ComponentHandle handle = node_find_component(node, COMPONENT_TRANSFORM);
    Transform *transform = assets_get_transform(assets, handle);
    lua_push_transform(L, transform);

    return 1;
  }

  if (strcmp(component_name, "Sprite") == 0) {
    ComponentHandle handle = node_find_component(node, COMPONENT_SPRITE);
    Sprite *sprite = assets_get_sprite(assets, handle);
    lua_push_sprite(L, sprite);

    return 1;
  }

  return 0;
}

static i32 lua_node_create_component(lua_State *L) {
  Scene *scene = runtime_get_scene();

  Node *node = luaL_checkudata(L, 1, "Node");
  NodeHandle node_handle = scene_find_node(scene, node->name);

  const char *component_kind = luaL_checkstring(L, 2);
  const char *component_name = luaL_checkstring(L, 3);

  Assets *assets = runtime_get_assets();

  if (strcmp(component_kind, "Transform") == 0) {
    Transform *transform = *(Transform **)luaL_checkudata(L, 4, "Transform");
    Component transform_component =
        assets_load_transform(assets, *transform, component_name);
    scene_node_attach_component(scene, node_handle, transform_component);
    return 1;
  }

  if (strcmp(component_kind, "Sprite") == 0) {
    Sprite *sprite = *(Sprite **)luaL_checkudata(L, 4, "Sprite");
    Component sprite_component =
        assets_load_sprite(assets, *sprite, component_name);
    scene_node_attach_component(scene, node_handle, sprite_component);
    return 1;
  }

  return 0;
}

static i32 lua_node_index(lua_State *L) {
  const char *key = luaL_checkstring(L, 2);
  Node *node = luaL_checkudata(L, 1, "Node");
  
  if (strcmp(key, "name") == 0) {
    lua_pushstring(L, node->name);
    return 1;
  }

  if (strcmp(key, "parent") == 0) {
    lua_push_node(L, scene_get_node(runtime_get_scene(), node->parent));
    return 1;
  }

  if (strcmp(key, "FindComponent") == 0) {
    lua_pushcfunction(L, lua_node_find_component);
    return 1;
  }

  if (strcmp(key, "CreateComponent") == 0) {
    lua_pushcfunction(L, lua_node_create_component);
    return 1;
  }

  return 0;
}

void lua_push_node(lua_State *L, Node *node) {
  if (node == NULL)
    return lua_pushnil(L);

  Node *node_data = lua_newuserdatauv(L, sizeof(Node), 0);
  *node_data = *node;

  luaL_getmetatable(L, "Node");
  lua_setmetatable(L, -2);
}

void lua_node_bind(lua_State *L) {
  luaL_newmetatable(L, "Node");

  lua_pushcfunction(L, lua_node_index);
  lua_setfield(L, -2, "__index");

  lua_pop(L, 1);
}
