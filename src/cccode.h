/*
** $Id: lcode.h $
** Code generator for Lua
** See Copyright Notice in corecode.h
*/

#ifndef lcode_h
#define lcode_h

#include "cclex.h"
#include "ccobject.h"
#include "ccopcodes.h"
#include "ccparser.h"


/*
** Marks the end of a patch list. It is an invalid value both as an absolute
** address, and as a list link (would link an element to itself).
*/
#define NO_JUMP (-1)


/*
** grep "ORDER OPR" if you change these enums  (ORDER OP)
*/
typedef enum BinOpr {
  /* arithmetic operators */
  OPR_ADD, OPR_SUB, OPR_MUL, OPR_MOD, OPR_POW,
  OPR_DIV, OPR_IDIV,
  /* bitwise operators */
  OPR_BAND, OPR_BOR, OPR_BXOR,
  OPR_SHL, OPR_SHR,
  /* string operator */
  OPR_CONCAT,
  /* comparison operators */
  OPR_EQ, OPR_LT, OPR_LE,
  OPR_NE, OPR_GT, OPR_GE,
  /* logical operators */
  OPR_AND, OPR_OR,
  OPR_NOBINOPR
} BinOpr;


/* true if operation is foldable (that is, it is arithmetic or bitwise) */
#define foldbinop(op)	((op) <= OPR_SHR)


#define corecodeK_codeABC(fs,o,a,b,c)	corecodeK_codeABCk(fs,o,a,b,c,0)


typedef enum UnOpr { OPR_MINUS, OPR_BNOT, OPR_NOT, OPR_LEN, OPR_NOUNOPR } UnOpr;


/* get (pointer to) instruction of given 'expdesc' */
#define getinstruction(fs,e)	((fs)->f->code[(e)->u.info])


#define corecodeK_setmultret(fs,e)	corecodeK_setreturns(fs, e, CC_MULTRET)

#define corecodeK_jumpto(fs,t)	corecodeK_patchlist(fs, corecodeK_jump(fs), t)

CCAI_FUNC int corecodeK_code (FuncState *fs, Instruction i);
CCAI_FUNC int corecodeK_codeABx (FuncState *fs, OpCode o, int A, int Bx);
CCAI_FUNC int corecodeK_codeABCk (FuncState *fs, OpCode o, int A, int B, int C,
                                            int k);
CCAI_FUNC int corecodeK_codevABCk (FuncState *fs, OpCode o, int A, int B, int C,
                                             int k);
CCAI_FUNC int corecodeK_exp2const (FuncState *fs, const expdesc *e, TValue *v);
CCAI_FUNC void corecodeK_fixline (FuncState *fs, int line);
CCAI_FUNC void corecodeK_nil (FuncState *fs, int from, int n);
CCAI_FUNC void corecodeK_codecheckglobal (FuncState *fs, expdesc *var, int k,
                                                    int line);
CCAI_FUNC void corecodeK_reserveregs (FuncState *fs, int n);
CCAI_FUNC void corecodeK_checkstack (FuncState *fs, int n);
CCAI_FUNC void corecodeK_int (FuncState *fs, int reg, corecode_Integer n);
CCAI_FUNC void corecodeK_vapar2local (FuncState *fs, expdesc *var);
CCAI_FUNC void corecodeK_dischargevars (FuncState *fs, expdesc *e);
CCAI_FUNC int corecodeK_exp2anyreg (FuncState *fs, expdesc *e);
CCAI_FUNC void corecodeK_exp2anyregup (FuncState *fs, expdesc *e);
CCAI_FUNC void corecodeK_exp2nextreg (FuncState *fs, expdesc *e);
CCAI_FUNC void corecodeK_exp2val (FuncState *fs, expdesc *e);
CCAI_FUNC void corecodeK_self (FuncState *fs, expdesc *e, expdesc *key);
CCAI_FUNC void corecodeK_indexed (FuncState *fs, expdesc *t, expdesc *k);
CCAI_FUNC void corecodeK_goiftrue (FuncState *fs, expdesc *e);
CCAI_FUNC void corecodeK_storevar (FuncState *fs, expdesc *var, expdesc *e);
CCAI_FUNC void corecodeK_setreturns (FuncState *fs, expdesc *e, int nresults);
CCAI_FUNC void corecodeK_setoneret (FuncState *fs, expdesc *e);
CCAI_FUNC int corecodeK_jump (FuncState *fs);
CCAI_FUNC void corecodeK_ret (FuncState *fs, int first, int nret);
CCAI_FUNC void corecodeK_patchlist (FuncState *fs, int list, int target);
CCAI_FUNC void corecodeK_patchtohere (FuncState *fs, int list);
CCAI_FUNC void corecodeK_concat (FuncState *fs, int *l1, int l2);
CCAI_FUNC int corecodeK_getlabel (FuncState *fs);
CCAI_FUNC void corecodeK_prefix (FuncState *fs, UnOpr op, expdesc *v, int line);
CCAI_FUNC void corecodeK_infix (FuncState *fs, BinOpr op, expdesc *v);
CCAI_FUNC void corecodeK_posfix (FuncState *fs, BinOpr op, expdesc *v1,
                            expdesc *v2, int line);
CCAI_FUNC void corecodeK_settablesize (FuncState *fs, int pc,
                                  int ra, int asize, int hsize);
CCAI_FUNC void corecodeK_setlist (FuncState *fs, int base, int nelems, int tostore);
CCAI_FUNC void corecodeK_finish (FuncState *fs);
CCAI_FUNC l_noret corecodeK_semerror (LexState *ls, const char *fmt, ...);


#endif
