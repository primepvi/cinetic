#include <cb_engine/math/vec2.h>
#include <cb_engine/types.h>
#include <cb_runtime/bindings/lua_vec2.h>

#include <lauxlib.h>
#include <string.h>

static i32 lua_vec2_new(lua_State *L) {
  f32 x = luaL_checknumber(L, 1);
  f32 y = luaL_checknumber(L, 2);
  lua_push_vec2(L, VEC2(x, y));

  return 1;
}

static i32 lua_vec2_normalize(lua_State *L) {
  LuaVec2 *data = luaL_checkudata(L, 1, "Vec2");
  lua_push_vec2(L, vec2_normalize(*data->ptr));

  return 1;
}

static i32 lua_vec2_scale(lua_State *L) {
  LuaVec2 *data = luaL_checkudata(L, 1, "Vec2");
  f32 scalar = luaL_checknumber(L, 2);
  lua_push_vec2(L, vec2_scale(*data->ptr, scalar));

  return 1;
}

static i32 lua_vec2_add(lua_State *L) {
  LuaVec2 *a = luaL_checkudata(L, 1, "Vec2");
  LuaVec2 *b = luaL_checkudata(L, 2, "Vec2");

  lua_push_vec2(L, vec2_add(*a->ptr, *b->ptr));
  return 1;
}

static i32 lua_vec2_mul(lua_State *L) {
  // vec2 * number
  if (luaL_testudata(L, 1, "Vec2") && lua_isnumber(L, 2)) {
    LuaVec2 *vec = luaL_checkudata(L, 1, "Vec2");
    f32 scalar = luaL_checknumber(L, 2);

    lua_push_vec2(L, vec2_scale(*vec->ptr, scalar));
    return 1;
  }

  // number * vec2
  if (lua_isnumber(L, 1) && luaL_testudata(L, 2, "Vec2")) {
    f32 scalar = luaL_checknumber(L, 1);
    LuaVec2 *vec = luaL_checkudata(L, 2, "Vec2");

    lua_push_vec2(L, vec2_scale(*vec->ptr, scalar));
    return 1;
  }

  return luaL_error(L, "Vec2 multiplication expects Vec2 * number or number * Vec2.");
}

static i32 lua_vec2_zero(lua_State *L) {
  lua_push_vec2(L, VEC2_ZERO);
  return 1;
}

static i32 lua_vec2_one(lua_State *L) {
  lua_push_vec2(L, VEC2_ONE);
  return 1;
}

static i32 lua_vec2_index(lua_State *L) {
  const char *key = luaL_checkstring(L, 2);

  if (strcmp(key, "x") == 0) {
    LuaVec2 *vec = luaL_checkudata(L, 1, "Vec2");
    lua_pushnumber(L, vec->ptr->x);
    return 1;
  }

  if (strcmp(key, "y") == 0) {
    LuaVec2 *vec = luaL_checkudata(L, 1, "Vec2");
    lua_pushnumber(L, vec->ptr->y);
    return 1;
  }

  if (strcmp(key, "normalized") == 0) {
    lua_pushcfunction(L, lua_vec2_normalize);
    return 1;
  }

  return 0;
}

static i32 lua_vec2_new_index(lua_State *L) {
  LuaVec2 *vec = luaL_checkudata(L, 1, "Vec2");
  const char *key = luaL_checkstring(L, 2);
  f32 value = luaL_checknumber(L, 3);

  if (strcmp(key, "x") == 0)
    vec->ptr->x = value;
  else if (strcmp(key, "y") == 0)
    vec->ptr->y = value;

  return 0;
}

void lua_push_vec2(lua_State *L, Vec2 vec) {
  LuaVec2 *data = lua_newuserdatauv(L, sizeof(LuaVec2), 0);

  data->value = vec;
  data->ptr = &data->value;

  luaL_getmetatable(L, "Vec2");
  lua_setmetatable(L, -2);
}

void lua_push_vec2_ptr(lua_State *L, Vec2 *vec) {
  LuaVec2 *data = lua_newuserdatauv(L, sizeof(LuaVec2), 0);

  data->ptr = vec;

  luaL_getmetatable(L, "Vec2");
  lua_setmetatable(L, -2);
}

void lua_vec2_bind(lua_State *L) {
  luaL_newmetatable(L, "Vec2");

  lua_pushcfunction(L, lua_vec2_index);
  lua_setfield(L, -2, "__index");

  lua_pushcfunction(L, lua_vec2_new_index);
  lua_setfield(L, -2, "__newindex");

  lua_pushcfunction(L, lua_vec2_add);
  lua_setfield(L, -2, "__add");

  lua_pushcfunction(L, lua_vec2_mul);
  lua_setfield(L, -2, "__mul");

  lua_pop(L, 1);

  lua_newtable(L);
  lua_pushcfunction(L, lua_vec2_new);
  lua_setfield(L, -2, "new");

  lua_pushcfunction(L, lua_vec2_normalize);
  lua_setfield(L, -2, "normalize");

  lua_pushcfunction(L, lua_vec2_scale);
  lua_setfield(L, -2, "scale");

  lua_pushcfunction(L, lua_vec2_add);
  lua_setfield(L, -2, "add");

  lua_pushcfunction(L, lua_vec2_zero);
  lua_setfield(L, -2, "zero");

  lua_pushcfunction(L, lua_vec2_one);
  lua_setfield(L, -2, "one");

  lua_setglobal(L, "Vec2");
}
