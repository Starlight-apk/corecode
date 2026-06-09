/*
** $Id: lfunc.h $
** Auxiliary functions to manipulate prototypes and closures
** See Copyright Notice in corecode.h
*/

#ifndef lfunc_h
#define lfunc_h


#include "ccobject.h"


#define sizeCclosure(n)  \
	(offsetof(CClosure, upvalue) + sizeof(TValue) * cast_uint(n))

#define sizeLclosure(n)  \
	(offsetof(LClosure, upvals) + sizeof(UpVal *) * cast_uint(n))


/* test whether thread is in 'twups' list */
#define isintwups(L)	(L->twups != L)


/*
** maximum number of upvalues in a closure (both C and Lua). (Value
** must fit in a VM register.)
*/
#define MAXUPVAL	255


#define upisopen(up)	((up)->v.p != &(up)->u.value)


#define uplevel(up)	check_exp(upisopen(up), cast(StkId, (up)->v.p))


/*
** maximum number of misses before giving up the cache of closures
** in prototypes
*/
#define MAXMISS		10



/* special status to close upvalues preserving the top of the stack */
#define CLOSEKTOP	(CC_ERRERR + 1)


CCAI_FUNC Proto *corecodeF_newproto (corecode_State *L);
CCAI_FUNC CClosure *corecodeF_newCclosure (corecode_State *L, int nupvals);
CCAI_FUNC LClosure *corecodeF_newLclosure (corecode_State *L, int nupvals);
CCAI_FUNC void corecodeF_initupvals (corecode_State *L, LClosure *cl);
CCAI_FUNC UpVal *corecodeF_findupval (corecode_State *L, StkId level);
CCAI_FUNC void corecodeF_newtbcupval (corecode_State *L, StkId level);
CCAI_FUNC void corecodeF_closeupval (corecode_State *L, StkId level);
CCAI_FUNC StkId corecodeF_close (corecode_State *L, StkId level, TStatus status, int yy);
CCAI_FUNC void corecodeF_unlinkupval (UpVal *uv);
CCAI_FUNC lu_mem corecodeF_protosize (Proto *p);
CCAI_FUNC void corecodeF_freeproto (corecode_State *L, Proto *f);
CCAI_FUNC const char *corecodeF_getlocalname (const Proto *func, int local_number,
                                         int pc);


#endif
