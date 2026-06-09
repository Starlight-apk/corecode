/*
** $Id: lundump.h $
** load precompiled Lua chunks
** See Copyright Notice in corecode.h
*/

#ifndef lundump_h
#define lundump_h

#include <limits.h>

#include "cclimits.h"
#include "ccobject.h"
#include "cczio.h"


/* data to catch conversion errors */
#define LUAC_DATA	"\x19\x93\r\n\x1a\n"

#define CCBC_INT	-0x5678
#define LUAC_INST	0x12345678
#define CCBC_NUM	cast_num(-370.5)

/*
** Encode major-minor version in one byte, one nibble for each
*/
#define CCBC_VERSION	(CC_VERSION_MAJOR_N*16+CC_VERSION_MINOR_N)

#define CCBC_FORMAT	0	/* this is the official format */


/* load one chunk; from lundump.c */
CCAI_FUNC LClosure* corecodeU_undump (corecode_State* L, ZIO* Z, const char* name,
                                               int fixed);

/* dump one chunk; from ldump.c */
CCAI_FUNC int corecodeU_dump (corecode_State* L, const Proto* f, corecode_Writer w,
                         void* data, int strip);

#endif
