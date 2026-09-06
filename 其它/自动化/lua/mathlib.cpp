
#include <lua.hpp>

static int add(lua_State* L) {
	double a = luaL_checknumber(L, 1);
	double b = luaL_checknumber(L, 2);
	lua_pushnumber(L, a + b);
	return 1;
}

static int mul(lua_State* L) {
	double a = luaL_checknumber(L, 1);
	double b = luaL_checknumber(L, 2);
	lua_pushnumber(L, a * b);
	return 1;
}

extern "C" __declspec(dllexport) 
int luaopen_mathlib(lua_State* L) {
	static const luaL_Reg funcs[] = {
		{"add", add},
		{"mul", mul},
		{NULL, NULL}
	};
	luaL_newlib(L, funcs);
	return 1;
}

