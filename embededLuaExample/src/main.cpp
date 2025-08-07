
//lua
//download is at:
//https://sourceforge.net/projects/luabinaries/files/5.4.2/Windows%20Libraries/Static/lua-5.4.2_Win64_vc17_lib.zip/download

extern "C" {
	#include "lua/include/lua.h"
	#include "lua/include/lauxlib.h"
	#include "lua/include/lualib.h"
}
#pragma comment(lib, "lua54.lib")

#include <iostream>

void handleLuaError(lua_State* L) {
	const char* errorMessage = lua_tostring(L, -1); //the error is at the top of stack right now

	std::printf("error message: %s \n", errorMessage);
}

//lua expects our functions to be defined as so
//one and only arg: the current state that lua is in
//return: the number of return values to return to the caller
//remeber that our caller is from lua, where multi returns exist
int lua_print(lua_State* L) {

	int argCount = lua_gettop(L);

	if (argCount < 1) {
		luaL_error(L, "to few args passed to print, expected 1 got: %d" , argCount);
		return 0;
	}

	if (!lua_isstring(L, 1)) {
		luaL_error(L, "the first argument cannot be converted to a string!");
		return 0;
	};

	std::printf("[lua] %s\n", lua_tostring(L, 1));
	return 0;
}

lua_CFunction origPrint = nullptr;

int lua_hkPrint(lua_State* L) {
	std::printf("[C++ hook] hooked em bois!\n");

	return origPrint(L);
}

int main() {


	//naming the state "L" is convention
	//would name it "state" but i wanna be consitent
	lua_State* L = luaL_newstate();
	
	lua_pushcclosure(L, lua_print, 0);
	
	//this would be our hook on setglobal
	//our hook execs before setglobal does its magic
	if (lua_iscfunction(L, -1)) {

		origPrint = lua_tocfunction(L, -1);
		lua_pop(L, -1);
		lua_pushcclosure(L, lua_hkPrint, 0);

	}

	lua_setglobal(L, "print");


	std::printf("[C++] running good lua.\n");
	const char* luaScript = "print('hello lua!')"; //this should run fine
	if (luaL_dostring(L, luaScript) != LUA_OK) {
		handleLuaError(L);
	};

	std::printf("[C++] running bad lua.\n");
	luaScript = "print()"; //this should raise a custom err
	if (luaL_dostring(L, luaScript) != LUA_OK) {
		handleLuaError(L);
	};

	std::printf("[C++] PROGRAM END, press enter to exit...\n");
	std::cin.get();
	lua_close(L);
}