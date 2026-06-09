/*
** $Id: lauxlib.h $
** Auxiliary functions for building Lua libraries
** See Copyright Notice in corecode.h
*/


#ifndef corecodeauxlib_h
#define corecodeauxlib_h


#include <stddef.h>
#include <stdio.h>

#include "corecodeconf.h"
#include "corecode.h"


/* global table */
#define CC_GNAME	"_G"


typedef struct corecodeL_Buffer corecodeL_Buffer;


/* extra error code for 'corecodeL_loadfilex' */
#define CC_ERRFILE     (CC_ERRERR+1)


/* key, in the registry, for table of loaded modules */
#define CC_LOADED_TABLE	"_LOADED"


/* key, in the registry, for table of preloaded loaders */
#define CC_PRELOAD_TABLE	"_PRELOAD"


typedef struct corecodeL_Reg {
  const char *name;
  corecode_CFunction func;
} corecodeL_Reg;


#define LUAL_NUMSIZES	(sizeof(corecode_Integer)*16 + sizeof(corecode_Number))

LUALIB_API void (corecodeL_checkversion_) (corecode_State *L, corecode_Number ver, size_t sz);
#define corecodeL_checkversion(L)  \
	  corecodeL_checkversion_(L, CC_VERSION_NUM, LUAL_NUMSIZES)

LUALIB_API int (corecodeL_getmetafield) (corecode_State *L, int obj, const char *e);
LUALIB_API int (corecodeL_callmeta) (corecode_State *L, int obj, const char *e);
LUALIB_API const char *(corecodeL_tolstring) (corecode_State *L, int idx, size_t *len);
LUALIB_API int (corecodeL_argerror) (corecode_State *L, int arg, const char *extramsg);
LUALIB_API int (corecodeL_typeerror) (corecode_State *L, int arg, const char *tname);
LUALIB_API const char *(corecodeL_checklstring) (corecode_State *L, int arg,
                                                          size_t *l);
LUALIB_API const char *(corecodeL_optlstring) (corecode_State *L, int arg,
                                          const char *def, size_t *l);
LUALIB_API corecode_Number (corecodeL_checknumber) (corecode_State *L, int arg);
LUALIB_API corecode_Number (corecodeL_optnumber) (corecode_State *L, int arg, corecode_Number def);

LUALIB_API corecode_Integer (corecodeL_checkinteger) (corecode_State *L, int arg);
LUALIB_API corecode_Integer (corecodeL_optinteger) (corecode_State *L, int arg,
                                          corecode_Integer def);

LUALIB_API void (corecodeL_checkstack) (corecode_State *L, int sz, const char *msg);
LUALIB_API void (corecodeL_checktype) (corecode_State *L, int arg, int t);
LUALIB_API void (corecodeL_checkany) (corecode_State *L, int arg);

LUALIB_API int   (corecodeL_newmetatable) (corecode_State *L, const char *tname);
LUALIB_API void  (corecodeL_setmetatable) (corecode_State *L, const char *tname);
LUALIB_API void *(corecodeL_testudata) (corecode_State *L, int ud, const char *tname);
LUALIB_API void *(corecodeL_checkudata) (corecode_State *L, int ud, const char *tname);

LUALIB_API void (corecodeL_where) (corecode_State *L, int lvl);
LUALIB_API int (corecodeL_error) (corecode_State *L, const char *fmt, ...);

LUALIB_API int (corecodeL_checkoption) (corecode_State *L, int arg, const char *def,
                                   const char *const lst[]);

LUALIB_API int (corecodeL_fileresult) (corecode_State *L, int stat, const char *fname);
LUALIB_API int (corecodeL_execresult) (corecode_State *L, int stat);

LUALIB_API void *corecodeL_alloc (void *ud, void *ptr, size_t osize,
                                                  size_t nsize);


/* predefined references */
#define CC_NOREF       (-2)
#define CC_REFNIL      (-1)

LUALIB_API int (corecodeL_ref) (corecode_State *L, int t);
LUALIB_API void (corecodeL_unref) (corecode_State *L, int t, int ref);

LUALIB_API int (corecodeL_loadfilex) (corecode_State *L, const char *filename,
                                               const char *mode);

#define corecodeL_loadfile(L,f)	corecodeL_loadfilex(L,f,NULL)

LUALIB_API int (corecodeL_loadbufferx) (corecode_State *L, const char *buff, size_t sz,
                                   const char *name, const char *mode);
LUALIB_API int (corecodeL_loadstring) (corecode_State *L, const char *s);

LUALIB_API corecode_State *(corecodeL_newstate) (void);

LUALIB_API unsigned corecodeL_makeseed (corecode_State *L);

LUALIB_API corecode_Integer (corecodeL_len) (corecode_State *L, int idx);

LUALIB_API void (corecodeL_addgsub) (corecodeL_Buffer *b, const char *s,
                                     const char *p, const char *r);
LUALIB_API const char *(corecodeL_gsub) (corecode_State *L, const char *s,
                                    const char *p, const char *r);

LUALIB_API void (corecodeL_setfuncs) (corecode_State *L, const corecodeL_Reg *l, int nup);

LUALIB_API int (corecodeL_getsubtable) (corecode_State *L, int idx, const char *fname);

LUALIB_API void (corecodeL_traceback) (corecode_State *L, corecode_State *L1,
                                  const char *msg, int level);

LUALIB_API void (corecodeL_requiref) (corecode_State *L, const char *modname,
                                 corecode_CFunction openf, int glb);

/*
** ===============================================================
** some useful macros
** ===============================================================
*/


#define corecodeL_newlibtable(L,l)	\
  lua_createtable(L, 0, sizeof(l)/sizeof((l)[0]) - 1)

#define corecodeL_newlib(L,l)  \
  (corecodeL_checkversion(L), corecodeL_newlibtable(L,l), corecodeL_setfuncs(L,l,0))

#define corecodeL_argcheck(L, cond,arg,extramsg)	\
	((void)(luai_likely(cond) || corecodeL_argerror(L, (arg), (extramsg))))

#define corecodeL_argexpected(L,cond,arg,tname)	\
	((void)(luai_likely(cond) || corecodeL_typeerror(L, (arg), (tname))))

#define corecodeL_checkstring(L,n)	(corecodeL_checklstring(L, (n), NULL))
#define corecodeL_optstring(L,n,d)	(corecodeL_optlstring(L, (n), (d), NULL))

#define corecodeL_typename(L,i)	lua_typename(L, lua_type(L,(i)))

#define corecodeL_dofile(L, fn) \
	(corecodeL_loadfile(L, fn) || lua_pcall(L, 0, CC_MULTRET, 0))

#define corecodeL_dostring(L, s) \
	(corecodeL_loadstring(L, s) || lua_pcall(L, 0, CC_MULTRET, 0))

#define corecodeL_getmetatable(L,n)	(lua_getfield(L, CC_REGISTRYINDEX, (n)))

#define corecodeL_opt(L,f,n,d)	(lua_isnoneornil(L,(n)) ? (d) : f(L,(n)))

#define corecodeL_loadbuffer(L,s,sz,n)	corecodeL_loadbufferx(L,s,sz,n,NULL)


/*
** Perform arithmetic operations on corecode_Integer values with wrap-around
** semantics, as the Lua core does.
*/
#define corecodeL_intop(op,v1,v2)  \
	((corecode_Integer)((corecode_Unsigned)(v1) op (corecode_Unsigned)(v2)))


/* push the value used to represent failure/error */
#if defined(CC_FAILISFALSE)
#define corecodeL_pushfail(L)	lua_pushboolean(L, 0)
#else
#define corecodeL_pushfail(L)	lua_pushnil(L)
#endif



/*
** {======================================================
** Generic Buffer manipulation
** =======================================================
*/

struct corecodeL_Buffer {
  char *b;  /* buffer address */
  size_t size;  /* buffer size */
  size_t n;  /* number of characters in buffer */
  corecode_State *L;
  union {
    LUAI_MAXALIGN;  /* ensure maximum alignment for buffer */
    char b[LUAL_BUFFERSIZE];  /* initial buffer */
  } init;
};


#define corecodeL_bufflen(bf)	((bf)->n)
#define corecodeL_buffaddr(bf)	((bf)->b)


#define corecodeL_addchar(B,c) \
  ((void)((B)->n < (B)->size || corecodeL_prepbuffsize((B), 1)), \
   ((B)->b[(B)->n++] = (c)))

#define corecodeL_addsize(B,s)	((B)->n += (s))

#define corecodeL_buffsub(B,s)	((B)->n -= (s))

LUALIB_API void (corecodeL_buffinit) (corecode_State *L, corecodeL_Buffer *B);
LUALIB_API char *(corecodeL_prepbuffsize) (corecodeL_Buffer *B, size_t sz);
LUALIB_API void (corecodeL_addlstring) (corecodeL_Buffer *B, const char *s, size_t l);
LUALIB_API void (corecodeL_addstring) (corecodeL_Buffer *B, const char *s);
LUALIB_API void (corecodeL_addvalue) (corecodeL_Buffer *B);
LUALIB_API void (corecodeL_pushresult) (corecodeL_Buffer *B);
LUALIB_API void (corecodeL_pushresultsize) (corecodeL_Buffer *B, size_t sz);
LUALIB_API char *(corecodeL_buffinitsize) (corecode_State *L, corecodeL_Buffer *B, size_t sz);

#define corecodeL_prepbuffer(B)	corecodeL_prepbuffsize(B, LUAL_BUFFERSIZE)

/* }====================================================== */



/*
** {======================================================
** File handles for IO library
** =======================================================
*/

/*
** A file handle is a userdata with metatable 'CC_FILEHANDLE' and
** initial structure 'corecodeL_Stream' (it may contain other fields
** after that initial structure).
*/

#define CC_FILEHANDLE          "FILE*"


typedef struct corecodeL_Stream {
  FILE *f;  /* stream (NULL for incompletely created streams) */
  corecode_CFunction closef;  /* to close stream (NULL for closed streams) */
} corecodeL_Stream;

/* }====================================================== */


/*
** {============================================================
** Compatibility with deprecated conversions
** =============================================================
*/
#if defined(CC_COMPAT_APIINTCASTS)

#define corecodeL_checkunsigned(L,a)	((corecode_Unsigned)corecodeL_checkinteger(L,a))
#define corecodeL_optunsigned(L,a,d)	\
	((corecode_Unsigned)corecodeL_optinteger(L,a,(corecode_Integer)(d)))

#define corecodeL_checkint(L,n)	((int)corecodeL_checkinteger(L, (n)))
#define corecodeL_optint(L,n,d)	((int)corecodeL_optinteger(L, (n), (d)))

#define corecodeL_checklong(L,n)	((long)corecodeL_checkinteger(L, (n)))
#define corecodeL_optlong(L,n,d)	((long)corecodeL_optinteger(L, (n), (d)))

#endif
/* }============================================================ */



#endif


