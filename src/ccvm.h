/*
** $Id: lvm.h $
** Lua virtual machine
** See Copyright Notice in corecode.h
*/

#ifndef lvm_h
#define lvm_h


#include "ccdo.h"
#include "ccobject.h"
#include "cctm.h"


#if !defined(CC_NOCVTN2S)
#define cvt2str(o)	ttisnumber(o)
#else
#define cvt2str(o)	0	/* no conversion from numbers to strings */
#endif


#if !defined(CC_NOCVTS2N)
#define cvt2num(o)	ttisstring(o)
#else
#define cvt2num(o)	0	/* no conversion from strings to numbers */
#endif


/*
** You can define CC_FLOORN2I if you want to convert floats to integers
** by flooring them (instead of raising an error if they are not
** integral values)
*/
#if !defined(CC_FLOORN2I)
#define CC_FLOORN2I		F2Ieq
#endif


/*
** Rounding modes for float->integer coercion
 */
typedef enum {
  F2Ieq,     /* no rounding; accepts only integral values */
  F2Ifloor,  /* takes the floor of the number */
  F2Iceil    /* takes the ceiling of the number */
} F2Imod;


/* convert an object to a float (including string coercion) */
#define tonumber(o,n) \
	(ttisfloat(o) ? (*(n) = fltvalue(o), 1) : corecodeV_tonumber_(o,n))


/* convert an object to a float (without string coercion) */
#define tonumberns(o,n) \
	(ttisfloat(o) ? ((n) = fltvalue(o), 1) : \
	(ttisinteger(o) ? ((n) = cast_num(ivalue(o)), 1) : 0))


/* convert an object to an integer (including string coercion) */
#define tointeger(o,i) \
  (l_likely(ttisinteger(o)) ? (*(i) = ivalue(o), 1) \
                          : corecodeV_tointeger(o,i,CC_FLOORN2I))


/* convert an object to an integer (without string coercion) */
#define tointegerns(o,i) \
  (l_likely(ttisinteger(o)) ? (*(i) = ivalue(o), 1) \
                          : corecodeV_tointegerns(o,i,CC_FLOORN2I))


#define intop(op,v1,v2) l_castU2S(l_castS2U(v1) op l_castS2U(v2))

#define corecodeV_rawequalobj(t1,t2)		corecodeV_equalobj(NULL,t1,t2)


/*
** fast track for 'gettable'
*/
#define corecodeV_fastget(t,k,res,f, tag) \
  (tag = (!ttistable(t) ? CC_VNOTABLE : f(hvalue(t), k, res)))


/*
** Special case of 'corecodeV_fastget' for integers, inlining the fast case
** of 'corecodeH_getint'.
*/
#define corecodeV_fastgeti(t,k,res,tag) \
  if (!ttistable(t)) tag = CC_VNOTABLE; \
  else { corecodeH_fastgeti(hvalue(t), k, res, tag); }


#define corecodeV_fastset(t,k,val,hres,f) \
  (hres = (!ttistable(t) ? HNOTATABLE : f(hvalue(t), k, val)))

#define corecodeV_fastseti(t,k,val,hres) \
  if (!ttistable(t)) hres = HNOTATABLE; \
  else { corecodeH_fastseti(hvalue(t), k, val, hres); }


/*
** Finish a fast set operation (when fast set succeeds).
*/
#define corecodeV_finishfastset(L,t,v)	corecodeC_barrierback(L, gcvalue(t), v)


/*
** Shift right is the same as shift left with a negative 'y'
*/
#define corecodeV_shiftr(x,y)	corecodeV_shiftl(x,intop(-, 0, y))



CCAI_FUNC int corecodeV_equalobj (corecode_State *L, const TValue *t1, const TValue *t2);
CCAI_FUNC int corecodeV_lessthan (corecode_State *L, const TValue *l, const TValue *r);
CCAI_FUNC int corecodeV_lessequal (corecode_State *L, const TValue *l, const TValue *r);
CCAI_FUNC int corecodeV_tonumber_ (const TValue *obj, corecode_Number *n);
CCAI_FUNC int corecodeV_tointeger (const TValue *obj, corecode_Integer *p, F2Imod mode);
CCAI_FUNC int corecodeV_tointegerns (const TValue *obj, corecode_Integer *p,
                                F2Imod mode);
CCAI_FUNC int corecodeV_flttointeger (corecode_Number n, corecode_Integer *p, F2Imod mode);
CCAI_FUNC lu_byte corecodeV_finishget (corecode_State *L, const TValue *t, TValue *key,
                                                StkId val, lu_byte tag);
CCAI_FUNC void corecodeV_finishset (corecode_State *L, const TValue *t, TValue *key,
                                             TValue *val, int aux);
CCAI_FUNC void corecodeV_finishOp (corecode_State *L);
CCAI_FUNC void corecodeV_execute (corecode_State *L, CallInfo *ci);
CCAI_FUNC void corecodeV_concat (corecode_State *L, int total);
CCAI_FUNC corecode_Integer corecodeV_idiv (corecode_State *L, corecode_Integer x, corecode_Integer y);
CCAI_FUNC corecode_Integer corecodeV_mod (corecode_State *L, corecode_Integer x, corecode_Integer y);
CCAI_FUNC corecode_Number corecodeV_modf (corecode_State *L, corecode_Number x, corecode_Number y);
CCAI_FUNC corecode_Integer corecodeV_shiftl (corecode_Integer x, corecode_Integer y);
CCAI_FUNC void corecodeV_objlen (corecode_State *L, StkId ra, const TValue *rb);

#endif
