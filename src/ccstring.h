/*
** $Id: lstring.h $
** String table (keep all strings handled by Lua)
** See Copyright Notice in corecode.h
*/

#ifndef lstring_h
#define lstring_h

#include "ccgc.h"
#include "ccobject.h"
#include "ccstate.h"


/*
** Memory-allocation error message must be preallocated (it cannot
** be created after memory is exhausted)
*/
#define MEMERRMSG       "not enough memory"


/*
** Maximum length for short strings, that is, strings that are
** internalized. (Cannot be smaller than reserved words or tags for
** metamethods, as these strings must be internalized;
** #("function") = 8, #("__newindex") = 10.)
*/
#if !defined(CCAI_MAXSHORTLEN)
#define CCAI_MAXSHORTLEN	40
#endif


/*
** Size of a short TString: Size of the header plus space for the string
** itself (including final '\0').
*/
#define sizestrshr(l)  \
	(offsetof(TString, contents) + ((l) + 1) * sizeof(char))


#define corecodeS_newliteral(L, s)	(corecodeS_newlstr(L, "" s, \
                                 (sizeof(s)/sizeof(char))-1))


/*
** test whether a string is a reserved word
*/
#define isreserved(s)	(strisshr(s) && (s)->extra > 0)


/*
** equality for short strings, which are always internalized
*/
#define eqshrstr(a,b)	check_exp((a)->tt == CC_VSHRSTR, (a) == (b))


CCAI_FUNC unsigned corecodeS_hashlongstr (TString *ts);
CCAI_FUNC int corecodeS_eqstr (TString *a, TString *b);
CCAI_FUNC void corecodeS_resize (corecode_State *L, int newsize);
CCAI_FUNC void corecodeS_clearcache (global_State *g);
CCAI_FUNC void corecodeS_init (corecode_State *L);
CCAI_FUNC void corecodeS_remove (corecode_State *L, TString *ts);
CCAI_FUNC Udata *corecodeS_newudata (corecode_State *L, size_t s,
                                              unsigned short nuvalue);
CCAI_FUNC TString *corecodeS_newlstr (corecode_State *L, const char *str, size_t l);
CCAI_FUNC TString *corecodeS_new (corecode_State *L, const char *str);
CCAI_FUNC TString *corecodeS_createlngstrobj (corecode_State *L, size_t l);
CCAI_FUNC TString *corecodeS_newextlstr (corecode_State *L,
		const char *s, size_t len, corecode_Alloc falloc, void *ud);
CCAI_FUNC size_t corecodeS_sizelngstr (size_t len, int kind);
CCAI_FUNC TString *corecodeS_normstr (corecode_State *L, TString *ts);

#endif
