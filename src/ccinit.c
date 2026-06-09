/*
** $Id: linit.c $
** Initialization of libraries for lua.c and other clients
** See Copyright Notice in corecode.h
*/


#define linit_c
#define CC_LIB


#include "ccprefix.h"


#include <stddef.h>

#include "corecode.h"

#include "corecodelib.h"
#include "corecodeauxlib.h"
#include "cclimits.h"


/*
** Standard Libraries. (Must be listed in the same ORDER of their
** respective constants CC_<libname>K.)
*/
static const corecodeL_Reg stdlibs[] = {
  {CC_GNAME, ccopen_base},
  {CC_LOADLIBNAME, ccopen_package},
  {CC_COLIBNAME, ccopen_coroutine},
  {CC_DBLIBNAME, ccopen_debug},
  {CC_IOLIBNAME, ccopen_io},
  {CC_MATHLIBNAME, ccopen_math},
  {CC_OSLIBNAME, ccopen_os},
  {CC_STRLIBNAME, ccopen_string},
  {CC_TABLIBNAME, ccopen_table},
  {CC_UTF8LIBNAME, ccopen_utf8},
  {NULL, NULL}
};


/*
** require and preload selected standard libraries
*/
LUALIB_API void corecodeL_openselectedlibs (corecode_State *L, int load, int preload) {
  int mask;
  const corecodeL_Reg *lib;
  corecodeL_getsubtable(L, CC_REGISTRYINDEX, CC_PRELOAD_TABLE);
  for (lib = stdlibs, mask = 1; lib->name != NULL; lib++, mask <<= 1) {
    if (load & mask) {  /* selected? */
      corecodeL_requiref(L, lib->name, lib->func, 1);  /* require library */
      lua_pop(L, 1);  /* remove result from the stack */
    }
    else if (preload & mask) {  /* selected? */
      lua_pushcfunction(L, lib->func);
      lua_setfield(L, -2, lib->name);  /* add library to PRELOAD table */
    }
  }
  lua_assert((mask >> 1) == CC_UTF8LIBK);
  lua_pop(L, 1);  /* remove PRELOAD table */
}

