#ifndef CB_SCRIPT_H
#define CB_SCRIPT_H

#include <cb_engine/types.h>
#include <lua.h>

#define CB_INVALID_LUA_SCRIPT_REF -1

typedef struct {
  CB_OWNED char *path;
  i32 ref;
} Script;

CB_API Script script_new(const char *path, lua_State *lua_vm);
CB_API void script_destroy(Script *script, lua_State *lua_vm);

#endif
