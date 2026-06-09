/*
** $Id: ldo.h $
** Stack and Call structure of Lua
** See Copyright Notice in corecode.h
*/

#ifndef ldo_h
#define ldo_h


#include "cclimits.h"
#include "ccobject.h"
#include "ccstate.h"
#include "cczio.h"


/*
** Macro to check stack size and grow stack if needed.  Parameters
** 'pre'/'pos' allow the macro to preserve a pointer into the
** stack across reallocations, doing the work only when needed.
** It also allows the running of one GC step when the stack is
** reallocated.
** 'condmovestack' is used in heavy tests to force a stack reallocation
** at every check.
*/

#if !defined(HARDSTACKTESTS)
#define condmovestack(L,pre,pos)	((void)0)
#else
/* realloc stack keeping its size */
#define condmovestack(L,pre,pos)  \
  { int sz_ = stacksize(L); pre; corecodeD_reallocstack((L), sz_, 0); pos; }
#endif

#define corecodeD_checkstackaux(L,n,pre,pos)  \
	if (l_unlikely(L->stack_last.p - L->top.p <= (n))) \
	  { pre; corecodeD_growstack(L, n, 1); pos; } \
	else { condmovestack(L,pre,pos); }

/* In general, 'pre'/'pos' are empty (nothing to save) */
#define corecodeD_checkstack(L,n)	corecodeD_checkstackaux(L,n,(void)0,(void)0)



#define savestack(L,pt)		(cast_charp(pt) - cast_charp(L->stack.p))
#define restorestack(L,n)	cast(StkId, cast_charp(L->stack.p) + (n))


/* macro to check stack size, preserving 'p' */
#define checkstackp(L,n,p)  \
  corecodeD_checkstackaux(L, n, \
    ptrdiff_t t__ = savestack(L, p),  /* save 'p' */ \
    p = restorestack(L, t__))  /* 'pos' part: restore 'p' */


/*
** Maximum depth for nested C calls, syntactical nested non-terminals,
** and other features implemented through recursion in C. (Value must
** fit in a 16-bit unsigned integer. It must also be compatible with
** the size of the C stack.)
*/
#if !defined(CCAI_MAXCCALLS)
#define CCAI_MAXCCALLS		200
#endif


/* type of protected functions, to be ran by 'runprotected' */
typedef void (*Pfunc) (corecode_State *L, void *ud);

CCAI_FUNC l_noret corecodeD_errerr (corecode_State *L);
CCAI_FUNC void corecodeD_seterrorobj (corecode_State *L, TStatus errcode, StkId oldtop);
CCAI_FUNC TStatus corecodeD_protectedparser (corecode_State *L, ZIO *z,
                                                  const char *name,
                                                  const char *mode);
CCAI_FUNC void corecodeD_hook (corecode_State *L, int event, int line,
                                        int fTransfer, int nTransfer);
CCAI_FUNC void corecodeD_hookcall (corecode_State *L, CallInfo *ci);
CCAI_FUNC int corecodeD_pretailcall (corecode_State *L, CallInfo *ci, StkId func,
                                              int narg1, int delta);
CCAI_FUNC CallInfo *corecodeD_precall (corecode_State *L, StkId func, int nResults);
CCAI_FUNC void corecodeD_call (corecode_State *L, StkId func, int nResults);
CCAI_FUNC void corecodeD_callnoyield (corecode_State *L, StkId func, int nResults);
CCAI_FUNC TStatus corecodeD_closeprotected (corecode_State *L, ptrdiff_t level,
                                                     TStatus status);
CCAI_FUNC TStatus corecodeD_pcall (corecode_State *L, Pfunc func, void *u,
                                        ptrdiff_t oldtop, ptrdiff_t ef);
CCAI_FUNC void corecodeD_poscall (corecode_State *L, CallInfo *ci, int nres);
CCAI_FUNC int corecodeD_reallocstack (corecode_State *L, int newsize, int raiseerror);
CCAI_FUNC int corecodeD_growstack (corecode_State *L, int n, int raiseerror);
CCAI_FUNC void corecodeD_shrinkstack (corecode_State *L);
CCAI_FUNC void corecodeD_inctop (corecode_State *L);
CCAI_FUNC int corecodeD_checkminstack (corecode_State *L);

CCAI_FUNC l_noret corecodeD_throw (corecode_State *L, TStatus errcode);
CCAI_FUNC l_noret corecodeD_throwbaselevel (corecode_State *L, TStatus errcode);
CCAI_FUNC TStatus corecodeD_rawrunprotected (corecode_State *L, Pfunc f, void *ud);

#endif

