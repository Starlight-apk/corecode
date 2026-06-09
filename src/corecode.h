/*
** $Id: corecode.h $
** CoreCode - A Scripting Language
** CoreCode.org, PUC-Rio, Brazil (www.lua.org)
** See Copyright Notice at the end of this file
*/


#ifndef corecode_h
#define corecode_h

#include <stdarg.h>
#include <stddef.h>


#define CC_COPYRIGHT	CC_RELEASE "  Copyright (C) 2026 Passnux (code.passnux.com)"
#define CC_AUTHORS	"R. Ierusalimschy, L. H. de Figueiredo, W. Celes"


#define CC_VERSION_MAJOR_N	5
#define CC_VERSION_MINOR_N	5
#define CC_VERSION_RELEASE_N	0

#define CC_VERSION_NUM  (CC_VERSION_MAJOR_N * 100 + CC_VERSION_MINOR_N)
#define CC_VERSION_RELEASE_NUM  (CC_VERSION_NUM * 100 + CC_VERSION_RELEASE_N)


#include "corecodeconf.h"


/* mark for precompiled code ('<esc>Lua') */
#define CC_SIGNATURE	"\x1bLua"

/* option for multiple returns in 'lua_pcall' and 'lua_call' */
#define CC_MULTRET	(-1)


/*
** Pseudo-indices
** (The stack size is limited to INT_MAX/2; we keep some free empty
** space after that to help overflow detection.)
*/
#define CC_REGISTRYINDEX	(-(INT_MAX/2 + 1000))
#define lua_upvalueindex(i)	(CC_REGISTRYINDEX - (i))


/* thread status */
#define CC_OK		0
#define CC_YIELD	1
#define CC_ERRRUN	2
#define CC_ERRSYNTAX	3
#define CC_ERRMEM	4
#define CC_ERRERR	5


typedef struct corecode_State corecode_State;


/*
** basic types
*/
#define CC_TNONE		(-1)

#define CC_TNIL		0
#define CC_TBOOLEAN		1
#define CC_TLIGHTUSERDATA	2
#define CC_TNUMBER		3
#define CC_TSTRING		4
#define CC_TTABLE		5
#define CC_TFUNCTION		6
#define CC_TUSERDATA		7
#define CC_TTHREAD		8

#define CC_NUMTYPES		9



/* minimum Lua stack available to a C function */
#define CC_MINSTACK	20


/* predefined values in the registry */
/* index 1 is reserved for the reference mechanism */
#define CC_RIDX_GLOBALS	2
#define CC_RIDX_MAINTHREAD	3
#define CC_RIDX_LAST		3


/* type of numbers in Lua */
typedef CC_NUMBER corecode_Number;


/* type for integer functions */
typedef CC_INTEGER corecode_Integer;

/* unsigned integer type */
typedef CC_UNSIGNED corecode_Unsigned;

/* type for continuation-function contexts */
typedef CC_KCONTEXT corecode_KContext;


/*
** Type for C functions registered with Lua
*/
typedef int (*corecode_CFunction) (corecode_State *L);

/*
** Type for continuation functions
*/
typedef int (*corecode_KFunction) (corecode_State *L, int status, corecode_KContext ctx);


/*
** Type for functions that read/write blocks when loading/dumping Lua chunks
*/
typedef const char * (*corecode_Reader) (corecode_State *L, void *ud, size_t *sz);

typedef int (*corecode_Writer) (corecode_State *L, const void *p, size_t sz, void *ud);


/*
** Type for memory-allocation functions
*/
typedef void * (*corecode_Alloc) (void *ud, void *ptr, size_t osize, size_t nsize);


/*
** Type for warning functions
*/
typedef void (*lua_WarnFunction) (void *ud, const char *msg, int tocont);


/*
** Type used by the debug API to collect debug information
*/
typedef struct lua_Debug lua_Debug;


/*
** Functions to be called by the debugger in specific events
*/
typedef void (*lua_Hook) (corecode_State *L, lua_Debug *ar);


/*
** generic extra include file
*/
#if defined(CC_USER_H)
#include CC_USER_H
#endif


/*
** RCS ident string
*/
extern const char lua_ident[];


/*
** state manipulation
*/
CC_API corecode_State *(lua_newstate) (corecode_Alloc f, void *ud, unsigned seed);
CC_API void       (lua_close) (corecode_State *L);
CC_API corecode_State *(lua_newthread) (corecode_State *L);
CC_API int        (lua_closethread) (corecode_State *L, corecode_State *from);

CC_API corecode_CFunction (lua_atpanic) (corecode_State *L, corecode_CFunction panicf);


CC_API corecode_Number (lua_version) (corecode_State *L);


/*
** basic stack manipulation
*/
CC_API int   (lua_absindex) (corecode_State *L, int idx);
CC_API int   (lua_gettop) (corecode_State *L);
CC_API void  (lua_settop) (corecode_State *L, int idx);
CC_API void  (lua_pushvalue) (corecode_State *L, int idx);
CC_API void  (lua_rotate) (corecode_State *L, int idx, int n);
CC_API void  (lua_copy) (corecode_State *L, int fromidx, int toidx);
CC_API int   (lua_checkstack) (corecode_State *L, int n);

CC_API void  (lua_xmove) (corecode_State *from, corecode_State *to, int n);


/*
** access functions (stack -> C)
*/

CC_API int             (lua_isnumber) (corecode_State *L, int idx);
CC_API int             (lua_isstring) (corecode_State *L, int idx);
CC_API int             (lua_iscfunction) (corecode_State *L, int idx);
CC_API int             (lua_isinteger) (corecode_State *L, int idx);
CC_API int             (lua_isuserdata) (corecode_State *L, int idx);
CC_API int             (lua_type) (corecode_State *L, int idx);
CC_API const char     *(lua_typename) (corecode_State *L, int tp);

CC_API corecode_Number      (lua_tonumberx) (corecode_State *L, int idx, int *isnum);
CC_API corecode_Integer     (lua_tointegerx) (corecode_State *L, int idx, int *isnum);
CC_API int             (lua_toboolean) (corecode_State *L, int idx);
CC_API const char     *(lua_tolstring) (corecode_State *L, int idx, size_t *len);
CC_API corecode_Unsigned    (lua_rawlen) (corecode_State *L, int idx);
CC_API corecode_CFunction   (lua_tocfunction) (corecode_State *L, int idx);
CC_API void	       *(lua_touserdata) (corecode_State *L, int idx);
CC_API corecode_State      *(lua_tothread) (corecode_State *L, int idx);
CC_API const void     *(lua_topointer) (corecode_State *L, int idx);


/*
** Comparison and arithmetic functions
*/

#define CC_OPADD	0	/* ORDER TM, ORDER OP */
#define CC_OPSUB	1
#define CC_OPMUL	2
#define CC_OPMOD	3
#define CC_OPPOW	4
#define CC_OPDIV	5
#define CC_OPIDIV	6
#define CC_OPBAND	7
#define CC_OPBOR	8
#define CC_OPBXOR	9
#define CC_OPSHL	10
#define CC_OPSHR	11
#define CC_OPUNM	12
#define CC_OPBNOT	13

CC_API void  (lua_arith) (corecode_State *L, int op);

#define CC_OPEQ	0
#define CC_OPLT	1
#define CC_OPLE	2

CC_API int   (lua_rawequal) (corecode_State *L, int idx1, int idx2);
CC_API int   (lua_compare) (corecode_State *L, int idx1, int idx2, int op);


/*
** push functions (C -> stack)
*/
CC_API void        (lua_pushnil) (corecode_State *L);
CC_API void        (lua_pushnumber) (corecode_State *L, corecode_Number n);
CC_API void        (lua_pushinteger) (corecode_State *L, corecode_Integer n);
CC_API const char *(lua_pushlstring) (corecode_State *L, const char *s, size_t len);
CC_API const char *(lua_pushexternalstring) (corecode_State *L,
		const char *s, size_t len, corecode_Alloc falloc, void *ud);
CC_API const char *(lua_pushstring) (corecode_State *L, const char *s);
CC_API const char *(lua_pushvfstring) (corecode_State *L, const char *fmt,
                                                      va_list argp);
CC_API const char *(lua_pushfstring) (corecode_State *L, const char *fmt, ...);
CC_API void  (lua_pushcclosure) (corecode_State *L, corecode_CFunction fn, int n);
CC_API void  (lua_pushboolean) (corecode_State *L, int b);
CC_API void  (lua_pushlightuserdata) (corecode_State *L, void *p);
CC_API int   (lua_pushthread) (corecode_State *L);


/*
** get functions (Lua -> stack)
*/
CC_API int (lua_getglobal) (corecode_State *L, const char *name);
CC_API int (lua_gettable) (corecode_State *L, int idx);
CC_API int (lua_getfield) (corecode_State *L, int idx, const char *k);
CC_API int (lua_geti) (corecode_State *L, int idx, corecode_Integer n);
CC_API int (lua_rawget) (corecode_State *L, int idx);
CC_API int (lua_rawgeti) (corecode_State *L, int idx, corecode_Integer n);
CC_API int (lua_rawgetp) (corecode_State *L, int idx, const void *p);

CC_API void  (lua_createtable) (corecode_State *L, int narr, int nrec);
CC_API void *(lua_newuserdatauv) (corecode_State *L, size_t sz, int nuvalue);
CC_API int   (lua_getmetatable) (corecode_State *L, int objindex);
CC_API int  (lua_getiuservalue) (corecode_State *L, int idx, int n);


/*
** set functions (stack -> Lua)
*/
CC_API void  (lua_setglobal) (corecode_State *L, const char *name);
CC_API void  (lua_settable) (corecode_State *L, int idx);
CC_API void  (lua_setfield) (corecode_State *L, int idx, const char *k);
CC_API void  (lua_seti) (corecode_State *L, int idx, corecode_Integer n);
CC_API void  (lua_rawset) (corecode_State *L, int idx);
CC_API void  (lua_rawseti) (corecode_State *L, int idx, corecode_Integer n);
CC_API void  (lua_rawsetp) (corecode_State *L, int idx, const void *p);
CC_API int   (lua_setmetatable) (corecode_State *L, int objindex);
CC_API int   (lua_setiuservalue) (corecode_State *L, int idx, int n);


/*
** 'load' and 'call' functions (load and run Lua code)
*/
CC_API void  (lua_callk) (corecode_State *L, int nargs, int nresults,
                           corecode_KContext ctx, corecode_KFunction k);
#define lua_call(L,n,r)		lua_callk(L, (n), (r), 0, NULL)

CC_API int   (lua_pcallk) (corecode_State *L, int nargs, int nresults, int errfunc,
                            corecode_KContext ctx, corecode_KFunction k);
#define lua_pcall(L,n,r,f)	lua_pcallk(L, (n), (r), (f), 0, NULL)

CC_API int   (lua_load) (corecode_State *L, corecode_Reader reader, void *dt,
                          const char *chunkname, const char *mode);

CC_API int (lua_dump) (corecode_State *L, corecode_Writer writer, void *data, int strip);


/*
** coroutine functions
*/
CC_API int  (lua_yieldk)     (corecode_State *L, int nresults, corecode_KContext ctx,
                               corecode_KFunction k);
CC_API int  (lua_resume)     (corecode_State *L, corecode_State *from, int narg,
                               int *nres);
CC_API int  (lua_status)     (corecode_State *L);
CC_API int (lua_isyieldable) (corecode_State *L);

#define lua_yield(L,n)		lua_yieldk(L, (n), 0, NULL)


/*
** Warning-related functions
*/
CC_API void (lua_setwarnf) (corecode_State *L, lua_WarnFunction f, void *ud);
CC_API void (lua_warning)  (corecode_State *L, const char *msg, int tocont);


/*
** garbage-collection options
*/

#define CC_GCSTOP		0
#define CC_GCRESTART		1
#define CC_GCCOLLECT		2
#define CC_GCCOUNT		3
#define CC_GCCOUNTB		4
#define CC_GCSTEP		5
#define CC_GCISRUNNING		6
#define CC_GCGEN		7
#define CC_GCINC		8
#define CC_GCPARAM		9


/*
** garbage-collection parameters
*/
/* parameters for generational mode */
#define CC_GCPMINORMUL		0  /* control minor collections */
#define CC_GCPMAJORMINOR	1  /* control shift major->minor */
#define CC_GCPMINORMAJOR	2  /* control shift minor->major */

/* parameters for incremental mode */
#define CC_GCPPAUSE		3  /* size of pause between successive GCs */
#define CC_GCPSTEPMUL		4  /* GC "speed" */
#define CC_GCPSTEPSIZE		5  /* GC granularity */

/* number of parameters */
#define CC_GCPN		6


CC_API int (lua_gc) (corecode_State *L, int what, ...);


/*
** miscellaneous functions
*/

CC_API int   (lua_error) (corecode_State *L);

CC_API int   (lua_next) (corecode_State *L, int idx);

CC_API void  (lua_concat) (corecode_State *L, int n);
CC_API void  (lua_len)    (corecode_State *L, int idx);

#define CC_N2SBUFFSZ	64
CC_API unsigned  (lua_numbertocstring) (corecode_State *L, int idx, char *buff);
CC_API size_t  (lua_stringtonumber) (corecode_State *L, const char *s);

CC_API corecode_Alloc (lua_getallocf) (corecode_State *L, void **ud);
CC_API void      (lua_setallocf) (corecode_State *L, corecode_Alloc f, void *ud);

CC_API void (lua_toclose) (corecode_State *L, int idx);
CC_API void (lua_closeslot) (corecode_State *L, int idx);


/*
** {==============================================================
** some useful macros
** ===============================================================
*/

#define lua_getextraspace(L)	((void *)((char *)(L) - CC_EXTRASPACE))

#define lua_tonumber(L,i)	lua_tonumberx(L,(i),NULL)
#define lua_tointeger(L,i)	lua_tointegerx(L,(i),NULL)

#define lua_pop(L,n)		lua_settop(L, -(n)-1)

#define lua_newtable(L)		lua_createtable(L, 0, 0)

#define lua_register(L,n,f) (lua_pushcfunction(L, (f)), lua_setglobal(L, (n)))

#define lua_pushcfunction(L,f)	lua_pushcclosure(L, (f), 0)

#define lua_isfunction(L,n)	(lua_type(L, (n)) == CC_TFUNCTION)
#define lua_istable(L,n)	(lua_type(L, (n)) == CC_TTABLE)
#define lua_islightuserdata(L,n)	(lua_type(L, (n)) == CC_TLIGHTUSERDATA)
#define lua_isnil(L,n)		(lua_type(L, (n)) == CC_TNIL)
#define lua_isboolean(L,n)	(lua_type(L, (n)) == CC_TBOOLEAN)
#define lua_isthread(L,n)	(lua_type(L, (n)) == CC_TTHREAD)
#define lua_isnone(L,n)		(lua_type(L, (n)) == CC_TNONE)
#define lua_isnoneornil(L, n)	(lua_type(L, (n)) <= 0)

#define lua_pushliteral(L, s)	lua_pushstring(L, "" s)

#define lua_pushglobaltable(L)  \
	((void)lua_rawgeti(L, CC_REGISTRYINDEX, CC_RIDX_GLOBALS))

#define lua_tostring(L,i)	lua_tolstring(L, (i), NULL)


#define lua_insert(L,idx)	lua_rotate(L, (idx), 1)

#define lua_remove(L,idx)	(lua_rotate(L, (idx), -1), lua_pop(L, 1))

#define lua_replace(L,idx)	(lua_copy(L, -1, (idx)), lua_pop(L, 1))

/* }============================================================== */


/*
** {==============================================================
** compatibility macros
** ===============================================================
*/

#define lua_newuserdata(L,s)	lua_newuserdatauv(L,s,1)
#define lua_getuservalue(L,idx)	lua_getiuservalue(L,idx,1)
#define lua_setuservalue(L,idx)	lua_setiuservalue(L,idx,1)

#define lua_resetthread(L)	lua_closethread(L,NULL)

/* }============================================================== */

/*
** {======================================================================
** Debug API
** =======================================================================
*/


/*
** Event codes
*/
#define CC_HOOKCALL	0
#define CC_HOOKRET	1
#define CC_HOOKLINE	2
#define CC_HOOKCOUNT	3
#define CC_HOOKTAILCALL 4


/*
** Event masks
*/
#define CC_MASKCALL	(1 << CC_HOOKCALL)
#define CC_MASKRET	(1 << CC_HOOKRET)
#define CC_MASKLINE	(1 << CC_HOOKLINE)
#define CC_MASKCOUNT	(1 << CC_HOOKCOUNT)


CC_API int (lua_getstack) (corecode_State *L, int level, lua_Debug *ar);
CC_API int (lua_getinfo) (corecode_State *L, const char *what, lua_Debug *ar);
CC_API const char *(lua_getlocal) (corecode_State *L, const lua_Debug *ar, int n);
CC_API const char *(lua_setlocal) (corecode_State *L, const lua_Debug *ar, int n);
CC_API const char *(lua_getupvalue) (corecode_State *L, int funcindex, int n);
CC_API const char *(lua_setupvalue) (corecode_State *L, int funcindex, int n);

CC_API void *(lua_upvalueid) (corecode_State *L, int fidx, int n);
CC_API void  (lua_upvaluejoin) (corecode_State *L, int fidx1, int n1,
                                               int fidx2, int n2);

CC_API void (lua_sethook) (corecode_State *L, lua_Hook func, int mask, int count);
CC_API lua_Hook (lua_gethook) (corecode_State *L);
CC_API int (lua_gethookmask) (corecode_State *L);
CC_API int (lua_gethookcount) (corecode_State *L);


struct lua_Debug {
  int event;
  const char *name;	/* (n) */
  const char *namewhat;	/* (n) 'global', 'local', 'field', 'method' */
  const char *what;	/* (S) 'Lua', 'C', 'main', 'tail' */
  const char *source;	/* (S) */
  size_t srclen;	/* (S) */
  int currentline;	/* (l) */
  int linedefined;	/* (S) */
  int lastlinedefined;	/* (S) */
  unsigned char nups;	/* (u) number of upvalues */
  unsigned char nparams;/* (u) number of parameters */
  char isvararg;        /* (u) */
  unsigned char extraargs;  /* (t) number of extra arguments */
  char istailcall;	/* (t) */
  int ftransfer;   /* (r) index of first value transferred */
  int ntransfer;   /* (r) number of transferred values */
  char short_src[CC_IDSIZE]; /* (S) */
  /* private part */
  struct CallInfo *i_ci;  /* active function */
};

/* }====================================================================== */


#define LUAI_TOSTRAUX(x)	#x
#define LUAI_TOSTR(x)		LUAI_TOSTRAUX(x)

#define CC_VERSION_MAJOR	LUAI_TOSTR(CC_VERSION_MAJOR_N)
#define CC_VERSION_MINOR	LUAI_TOSTR(CC_VERSION_MINOR_N)
#define CC_VERSION_RELEASE	LUAI_TOSTR(CC_VERSION_RELEASE_N)

#define CC_VERSION	"CoreCode " CC_VERSION_MAJOR "." CC_VERSION_MINOR
#define CC_RELEASE	CC_VERSION "." CC_VERSION_RELEASE


/******************************************************************************
* Copyright (C) 2026 Passnux (code.passnux.com).
*
* Permission is hereby granted, free of charge, to any person obtaining
* a copy of this software and associated documentation files (the
* "Software"), to deal in the Software without restriction, including
* without limitation the rights to use, copy, modify, merge, publish,
* distribute, sublicense, and/or sell copies of the Software, and to
* permit persons to whom the Software is furnished to do so, subject to
* the following conditions:
*
* The above copyright notice and this permission notice shall be
* included in all copies or substantial portions of the Software.
*
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
******************************************************************************/


#endif
