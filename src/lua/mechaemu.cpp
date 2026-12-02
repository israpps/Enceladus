#include "../secrsif_mechaemu.h"
#include "../include/luaplayer.h"

static int lua_init(lua_State *L){
	lua_pushinteger(L, mechaemu_init());
    return 1;
}

static int lua_downloadfile(lua_State *L){
    int port = luaL_checkinteger(L, 1);
    int slot = luaL_checkinteger(L, 2);
	char* ptr = (char*)luaL_checkstring(L, 3);
    int ret = mechaemu_downloadfile(port, slot, ptr);

    lua_pushinteger(L, ret);
    lua_pushstring(L, ptr);
    return 2;
}

static int lua_changekeys(lua_State *L){
    lua_pushinteger(L, mechaemu_keychange((enum MGENUM)luaL_checkinteger(L,1)));
    return 1;
}


static int lua_authcard(lua_State *L){
    int port = luaL_checkinteger(L, 1);
    int slot = luaL_checkinteger(L, 2);
    int cnum = ((port & 1) << 3) + slot;
    int ret2 = 0, ret;
    ret = mechaemu_authcard(port, slot, cnum, &ret2);
    lua_pushinteger(L, ret);
    lua_pushinteger(L, ret2);
    return 2;
}

static const luaL_Reg functions[] = {
  {"init",        	        lua_init},
  {"downloadfile",    	    lua_downloadfile},
  {"changekey",    	        lua_changekeys},
  {"authcard",    	        lua_authcard},
  {0, 0}
};

void luaSecr_init(lua_State *L) {
	lua_newtable(L);
	luaL_setfuncs(L, functions, 0);
	lua_setglobal(L, "Secr");

    lua_pushinteger(L, MGINT_RETAIL); lua_setglobal(L, "KEY_CEX");
    lua_pushinteger(L, MGINT_DEVELOPER); lua_setglobal(L, "KEY_DEX");
    lua_pushinteger(L, MGINT_ARCADE); lua_setglobal(L, "KEY_COH");
    lua_pushinteger(L, MGINT_PROTOTYPE); lua_setglobal(L, "KEY_PROTO");
    lua_pushinteger(L, MGINT_ARCADE2); lua_setglobal(L, "KEY_CEX_COH");

}


