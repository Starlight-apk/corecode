/*
** $Id: ltm.h $
** Tag methods
** See Copyright Notice in corecode.h
*/

#ifndef ltm_h
#define ltm_h


#include "ccobject.h"


/*
* WARNING: if you change the order of this enumeration,
* grep "ORDER TM" and "ORDER OP"
*/
typedef enum {
  TM_INDEX,
  TM_NEWINDEX,
  TM_GC,
  TM_MODE,
  TM_LEN,
  TM_EQ,  /* last tag method with fast access */
  TM_ADD,
  TM_SUB,
  TM_MUL,
  TM_MOD,
  TM_POW,
  TM_DIV,
  TM_IDIV,
  TM_BAND,
  TM_BOR,
  TM_BXOR,
  TM_SHL,
  TM_SHR,
  TM_UNM,
  TM_BNOT,
  TM_LT,
  TM_LE,
  TM_CONCAT,
  TM_CALL,
  TM_CLOSE,
  TM_N		/* number of elements in the enum */
} TMS;


/*
** Mask with 1 in all fast-access methods. A 1 in any of these bits
** in the flag of a (meta)table means the metatable does not have the
** corresponding metamethod field. (Bit 6 of the flag indicates that
** the table is using the dummy node; bit 7 is used for 'isrealasize'.)
*/
#define maskflags	cast_byte(~(~0u << (TM_EQ + 1)))


/*
** Test whether there is no tagmethod.
** (Because tagmethods use raw accesses, the result may be an "empty" nil.)
*/
#define notm(tm)	ttisnil(tm)

#define checknoTM(mt,e)	((mt) == NULL || (mt)->flags & (1u<<(e)))

#define gfasttm(g,mt,e)  \
  (checknoTM(mt, e) ? NULL : corecodeT_gettm(mt, e, (g)->tmname[e]))

#define fasttm(l,mt,e)	gfasttm(G(l), mt, e)

#define ttypename(x)	corecodeT_typenames_[(x) + 1]

CCAI_DDEC(const char *const corecodeT_typenames_[CC_TOTALTYPES];)


CCAI_FUNC const char *corecodeT_objtypename (corecode_State *L, const TValue *o);

CCAI_FUNC const TValue *corecodeT_gettm (Table *events, TMS event, TString *ename);
CCAI_FUNC const TValue *corecodeT_gettmbyobj (corecode_State *L, const TValue *o,
                                                       TMS event);
CCAI_FUNC void corecodeT_init (corecode_State *L);

CCAI_FUNC void corecodeT_callTM (corecode_State *L, const TValue *f, const TValue *p1,
                            const TValue *p2, const TValue *p3);
CCAI_FUNC lu_byte corecodeT_callTMres (corecode_State *L, const TValue *f,
                               const TValue *p1, const TValue *p2, StkId p3);
CCAI_FUNC void corecodeT_trybinTM (corecode_State *L, const TValue *p1, const TValue *p2,
                              StkId res, TMS event);
CCAI_FUNC void corecodeT_tryconcatTM (corecode_State *L);
CCAI_FUNC void corecodeT_trybinassocTM (corecode_State *L, const TValue *p1,
       const TValue *p2, int inv, StkId res, TMS event);
CCAI_FUNC void corecodeT_trybiniTM (corecode_State *L, const TValue *p1, corecode_Integer i2,
                               int inv, StkId res, TMS event);
CCAI_FUNC int corecodeT_callorderTM (corecode_State *L, const TValue *p1,
                                const TValue *p2, TMS event);
CCAI_FUNC int corecodeT_callorderiTM (corecode_State *L, const TValue *p1, int v2,
                                 int inv, int isfloat, TMS event);

CCAI_FUNC void corecodeT_adjustvarargs (corecode_State *L, struct CallInfo *ci,
                                                 const Proto *p);
CCAI_FUNC void corecodeT_getvararg (CallInfo *ci, StkId ra, TValue *rc);
CCAI_FUNC void corecodeT_getvarargs (corecode_State *L, struct CallInfo *ci, StkId where,
                                              int wanted, int vatab);


#endif
