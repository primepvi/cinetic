#include <cb_engine/types.h>

#include <cb_runtime/bindings/lua_camera.h>
#include <cb_runtime/bindings/lua_vec2.h>
#include <cb_runtime/core/runtime.h>

#include <lauxlib.h>
#include <string.h>

static i32 lua_camera_get_position(lua_State *L) {
  Camera *camera = *(Camera **)luaL_checkudata(L, 1, "Camera");
  lua_push_vec2(L, camera->position);

  return 1;
}

static i32 lua_camera_set_position(lua_State *L) {
  Camera *camera = *(Camera **)luaL_checkudata(L, 1, "Camera");
  LuaVec2 *position = luaL_checkudata(L, 2, "Vec2");
  camera_set_position(camera, *position->ptr);

  return 0;
}

static i32 lua_camera_get_viewport(lua_State *L) {
  Camera *camera = *(Camera **)luaL_checkudata(L, 1, "Camera");
  lua_push_vec2(L, camera->viewport);

  return 1;
}

static i32 lua_camera_set_viewport(lua_State *L) {
  Camera *camera = *(Camera **)luaL_checkudata(L, 1, "Camera");
  LuaVec2 *viewport = luaL_checkudata(L, 2, "Vec2");
  camera_set_viewport(camera, *viewport->ptr);

  return 0;
}

static i32 lua_camera_get_zoom(lua_State *L) {
  Camera *camera = *(Camera **)luaL_checkudata(L, 1, "Camera");
  lua_pushnumber(L, camera->zoom);

  return 1;
}

static i32 lua_camera_set_zoom(lua_State *L) {
  Camera *camera = *(Camera **)luaL_checkudata(L, 1, "Camera");
  f32 zoom = luaL_checknumber(L, 2);
  camera_set_zoom(camera, zoom);

  return 1;
}

static i32 lua_camera_index(lua_State *L) {
  const char *key = luaL_checkstring(L, 2);

  if (strcmp(key, "GetPosition") == 0) {
    lua_pushcfunction(L, lua_camera_get_position);
    return 1;
  }

  if (strcmp(key, "SetPosition") == 0) {
    lua_pushcfunction(L, lua_camera_set_position);
    return 1;
  }

  if (strcmp(key, "GetViewport") == 0) {
    lua_pushcfunction(L, lua_camera_get_viewport);
    return 1;
  }

  if (strcmp(key, "SetViewport") == 0) {
    lua_pushcfunction(L, lua_camera_set_viewport);
    return 1;
  }

  if (strcmp(key, "GetZoom") == 0) {
    lua_pushcfunction(L, lua_camera_get_zoom);
    return 1;
  }

  if (strcmp(key, "SetZoom") == 0) {
    lua_pushcfunction(L, lua_camera_set_zoom);
    return 1;
  }

  return 0;
}

static i32 lua_camera_new_index(lua_State *L) {
  luaL_checkstring(L, 2);
  return luaL_error(
      L, "Camera properties is read only use camera methods instead.");
}

void lua_push_camera(lua_State *L, Camera *camera) {
  Camera **camera_data = lua_newuserdatauv(L, sizeof(Camera *), 0);
  *camera_data = camera;

  luaL_getmetatable(L, "Camera");
  lua_setmetatable(L, -2);
}

void lua_camera_bind(lua_State *L) {
  luaL_newmetatable(L, "Camera");

  lua_pushcfunction(L, lua_camera_index);
  lua_setfield(L, -2, "__index");

  lua_pushcfunction(L, lua_camera_new_index);
  lua_setfield(L, -2, "__newindex");

  lua_pop(L, 1);
}
