/*
** $Id: corecodelib.h $
** Lua standard libraries
** See Copyright Notice in corecode.h
*/


#ifndef corecodelib_h
#define corecodelib_h

#include "corecode.h"


/* version suffix for environment variable names */
#define CC_VERSUFFIX          "_" CC_VERSION_MAJOR "_" CC_VERSION_MINOR

#define CC_GLIBK		1
LUAMOD_API int (ccopen_base) (corecode_State *L);

#define CC_LOADLIBNAME	"package"
#define CC_LOADLIBK	(CC_GLIBK << 1)
LUAMOD_API int (ccopen_package) (corecode_State *L);


#define CC_COLIBNAME	"coroutine"
#define CC_COLIBK	(CC_LOADLIBK << 1)
LUAMOD_API int (ccopen_coroutine) (corecode_State *L);

#define CC_DBLIBNAME	"debug"
#define CC_DBLIBK	(CC_COLIBK << 1)
LUAMOD_API int (ccopen_debug) (corecode_State *L);

#define CC_IOLIBNAME	"io"
#define CC_IOLIBK	(CC_DBLIBK << 1)
LUAMOD_API int (ccopen_io) (corecode_State *L);

#define CC_MATHLIBNAME	"math"
#define CC_MATHLIBK	(CC_IOLIBK << 1)
LUAMOD_API int (ccopen_math) (corecode_State *L);

#define CC_OSLIBNAME	"os"
#define CC_OSLIBK	(CC_MATHLIBK << 1)
LUAMOD_API int (ccopen_os) (corecode_State *L);

#define CC_STRLIBNAME	"string"
#define CC_STRLIBK	(CC_OSLIBK << 1)
LUAMOD_API int (ccopen_string) (corecode_State *L);

#define CC_TABLIBNAME	"table"
#define CC_TABLIBK	(CC_STRLIBK << 1)
LUAMOD_API int (ccopen_table) (corecode_State *L);

#define CC_UTF8LIBNAME	"utf8"
#define CC_UTF8LIBK	(CC_TABLIBK << 1)
LUAMOD_API int (ccopen_utf8) (corecode_State *L);


/* open selected libraries */
LUALIB_API void (corecodeL_openselectedlibs) (corecode_State *L, int load, int preload);

/* open all libraries */
#define corecodeL_openlibs(L)	corecodeL_openselectedlibs(L, ~0, 0)


#endif
