/*
** $Id: lzio.h $
** Buffered streams
** See Copyright Notice in corecode.h
*/


#ifndef lzio_h
#define lzio_h

#include "corecode.h"

#include "ccmem.h"


#define EOZ	(-1)			/* end of stream */

typedef struct Zio ZIO;

#define zgetc(z)  (((z)->n--)>0 ?  cast_uchar(*(z)->p++) : corecodeZ_fill(z))


typedef struct Mbuffer {
  char *buffer;
  size_t n;
  size_t buffsize;
} Mbuffer;

#define corecodeZ_initbuffer(L, buff) ((buff)->buffer = NULL, (buff)->buffsize = 0)

#define corecodeZ_buffer(buff)	((buff)->buffer)
#define corecodeZ_sizebuffer(buff)	((buff)->buffsize)
#define corecodeZ_bufflen(buff)	((buff)->n)

#define corecodeZ_buffremove(buff,i)	((buff)->n -= cast_sizet(i))
#define corecodeZ_resetbuffer(buff) ((buff)->n = 0)


#define corecodeZ_resizebuffer(L, buff, size) \
	((buff)->buffer = corecodeM_reallocvchar(L, (buff)->buffer, \
				(buff)->buffsize, size), \
	(buff)->buffsize = size)

#define corecodeZ_freebuffer(L, buff)	corecodeZ_resizebuffer(L, buff, 0)


CCAI_FUNC void corecodeZ_init (corecode_State *L, ZIO *z, corecode_Reader reader,
                                        void *data);
CCAI_FUNC size_t corecodeZ_read (ZIO* z, void *b, size_t n);	/* read next n bytes */

CCAI_FUNC const void *corecodeZ_getaddr (ZIO* z, size_t n);


/* --------- Private Part ------------------ */

struct Zio {
  size_t n;			/* bytes still unread */
  const char *p;		/* current position in buffer */
  corecode_Reader reader;		/* reader function */
  void *data;			/* additional data */
  corecode_State *L;			/* Lua state (for reader) */
};


CCAI_FUNC int corecodeZ_fill (ZIO *z);

#endif
