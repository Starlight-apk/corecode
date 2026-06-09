/*
** $Id: ldebug.h $
** Auxiliary functions from Debug Interface module
** See Copyright Notice in corecode.h
*/

#ifndef ldebug_h
#define ldebug_h


#include "ccstate.h"


#define pcRel(pc, p)	(cast_int((pc) - (p)->code) - 1)


/* Active Lua function (given call info) */
#define ci_func(ci)		(clLvalue(s2v((ci)->func.p)))


#define resethookcount(L)	(L->hookcount = L->basehookcount)

/*
** mark for entries in 'lineinfo' array that has absolute information in
** 'abslineinfo' array
*/
#define ABSLINEINFO	(-0x80)


/*
** MAXimum number of successive Instructions WiTHout ABSolute line
** information. (A power of two allows fast divisions.)
*/
#if !defined(MAXIWTHABS)
#define MAXIWTHABS	128
#endif


CCAI_FUNC int corecodeG_getfuncline (const Proto *f, int pc);
CCAI_FUNC const char *corecodeG_findlocal (corecode_State *L, CallInfo *ci, int n,
                                                    StkId *pos);
CCAI_FUNC l_noret corecodeG_typeerror (corecode_State *L, const TValue *o,
                                                const char *opname);
CCAI_FUNC l_noret corecodeG_callerror (corecode_State *L, const TValue *o);
CCAI_FUNC l_noret corecodeG_forerror (corecode_State *L, const TValue *o,
                                               const char *what);
CCAI_FUNC l_noret corecodeG_concaterror (corecode_State *L, const TValue *p1,
                                                  const TValue *p2);
CCAI_FUNC l_noret corecodeG_opinterror (corecode_State *L, const TValue *p1,
                                                 const TValue *p2,
                                                 const char *msg);
CCAI_FUNC l_noret corecodeG_tointerror (corecode_State *L, const TValue *p1,
                                                 const TValue *p2);
CCAI_FUNC l_noret corecodeG_ordererror (corecode_State *L, const TValue *p1,
                                                 const TValue *p2);
CCAI_FUNC l_noret corecodeG_errnnil (corecode_State *L, LClosure *cl, int k);
CCAI_FUNC l_noret corecodeG_runerror (corecode_State *L, const char *fmt, ...);
CCAI_FUNC const char *corecodeG_addinfo (corecode_State *L, const char *msg,
                                                  TString *src, int line);
CCAI_FUNC l_noret corecodeG_errormsg (corecode_State *L);
CCAI_FUNC int corecodeG_traceexec (corecode_State *L, const Instruction *pc);
CCAI_FUNC int corecodeG_tracecall (corecode_State *L);


#endif
