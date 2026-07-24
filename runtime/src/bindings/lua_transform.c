#include <cb_engine/types.h>
#include <cb_runtime/bindings/lua_transform.h>
#include <cb_runtime/bindings/lua_vec2.h>
#include <lauxlib.h>
#include <string.h>

static i32 lua_transform_get_position(lua_State *L) {
  Transform *transform = *(Transform **)luaL_checkudata(L, 1, "Transform");
  lua_push_vec2(L, transform->position);

  return 1;
}

static i32 lua_transform_set_position(lua_State *L) {
  Transform *transform = *(Transform **)luaL_checkudata(L, 1, "Transform");
  LuaVec2 *position = luaL_checkudata(L, 2, "Vec2");

  transform->previous_position = transform->position;
  transform->position = *position->ptr;

  return 0;
}

static i32 lua_transform_translate(lua_State *L) {
  Transform *transform = *(Transform **)luaL_checkudata(L, 1, "Transform");
  LuaVec2 *delta = luaL_checkudata(L, 2, "Vec2");

  transform->previous_position = transform->position;
  transform->position = vec2_add(transform->position, *delta->ptr);

  return 0;
}

static i32 lua_transform_index(lua_State *L) {
  const char *key = luaL_checkstring(L, 2);

  if (strcmp(key, "GetPosition") == 0) {
    lua_pushcfunction(L, lua_transform_get_position);
    return 1;
  }

  if (strcmp(key, "SetPosition") == 0) {
    lua_pushcfunction(L, lua_transform_set_position);
    return 1;
  }

  if (strcmp(key, "Translate") == 0) {
    lua_pushcfunction(L, lua_transform_translate);
    return 1;
  }

  return 0;
}

static i32 lua_transform_new_index(lua_State *L) {
  luaL_checkstring(L, 2);
  return luaL_error(L, "Transform properties is read only use transform methods instead.");
}

void lua_push_transform(lua_State *L, Transform *transform) {
  if (transform == NULL) {
    lua_pushnil(L);
    return;
  }

  Transform **transform_data = lua_newuserdatauv(L, sizeof(Transform *), 0);
  *transform_data = transform;

  luaL_getmetatable(L, "Transform");
  lua_setmetatable(L, -2);
}

void lua_transform_bind(lua_State *L) {
  luaL_newmetatable(L, "Transform");

  lua_pushcfunction(L, lua_transform_index);
  lua_setfield(L, -2, "__index");

  lua_pushcfunction(L, lua_transform_new_index);
  lua_setfield(L, -2, "__newindex");

  lua_pop(L, 1);
}
