# Makefile for building CoreCode
# Based on Lua 5.5.0

PLAT= guess

CC= gcc -std=gnu99
CFLAGS= -O2 -Wall -Wextra $(SYSCFLAGS) $(MYCFLAGS)
LDFLAGS= $(SYSLDFLAGS) $(MYLDFLAGS)
LIBS= -lm $(SYSLIBS) $(MYLIBS)

AR= ar rcu
RANLIB= ranlib
RM= rm -f
UNAME= uname

SYSCFLAGS=
SYSLDFLAGS=
SYSLIBS=

MYCFLAGS=
MYLDFLAGS=
MYLIBS=
MYOBJS=

CMCFLAGS=

PLATS= guess aix bsd c89 freebsd generic ios linux macosx mingw posix solaris

CC_A=	libcorecode.a
CORE_O=	ccapi.o cccode.o ccctype.o ccdebug.o ccdo.o ccdump.o ccfunc.o \
        ccgc.o cclex.o ccmem.o ccobject.o ccopcodes.o ccparser.o \
        ccstate.o ccstring.o cctable.o cctm.o ccundump.o ccvm.o cczio.o
LIB_O=	corecodeauxlib.o ccbaselib.o cccorolib.o ccdblib.o cciolib.o \
        ccmathlib.o ccloadlib.o ccoslib.o ccstrlib.o cctablib.o ccutf8lib.o ccinit.o
BASE_O= $(CORE_O) $(LIB_O) $(MYOBJS)

CC_T=	ccode
CC_O=	corecode.o

CC_COMPILER=	ccodec
CC_COMPILER_O=	corecodec.o

ALL_O= $(BASE_O) $(CC_O) $(CC_COMPILER_O)
ALL_T= $(CC_A) $(CC_T) $(CC_COMPILER)
ALL_A= $(CC_A)

default: $(PLAT)

all:	$(ALL_T)

o:	$(ALL_O)

a:	$(ALL_A)

$(CC_A): $(BASE_O)
	$(AR) $@ $(BASE_O)
	$(RANLIB) $@

$(CC_T): $(CC_O) $(CC_A)
	$(CC) -o $@ $(LDFLAGS) $(CC_O) $(CC_A) $(LIBS)

$(CC_COMPILER): $(CC_COMPILER_O) $(CC_A)
	$(CC) -o $@ $(LDFLAGS) $(CC_COMPILER_O) $(CC_A) $(LIBS)

test:
	./$(CC_T) -v

clean:
	$(RM) $(ALL_T) $(ALL_O)

echo:
	@echo "PLAT= $(PLAT)"
	@echo "CC= $(CC)"
	@echo "CFLAGS= $(CFLAGS)"
	@echo "LDFLAGS= $(LDFLAGS)"
	@echo "LIBS= $(LIBS)"

ALL= all

help:
	@echo "Do 'make PLATFORM' where PLATFORM is one of these:"
	@echo "   $(PLATS)"

guess:
	@echo Guessing `$(UNAME)`
	@$(MAKE) `$(UNAME)`

AIX aix:
	$(MAKE) $(ALL) CC="xlc" CFLAGS="-O2 -DCC_USE_POSIX -DCC_USE_DLOPEN" SYSLIBS="-ldl" SYSLDFLAGS="-brtl -bexpall"

bsd:
	$(MAKE) $(ALL) SYSCFLAGS="-DCC_USE_POSIX -DCC_USE_DLOPEN" SYSLIBS="-Wl,-E"

c89:
	$(MAKE) $(ALL) SYSCFLAGS="-DCC_USE_C89" CC="gcc -std=c89"

FreeBSD NetBSD OpenBSD freebsd:
	$(MAKE) $(ALL) SYSCFLAGS="-DCC_USE_LINUX -DCC_USE_READLINE -I/usr/include/edit" SYSLIBS="-Wl,-E -ledit" CC="cc"

generic: $(ALL)

ios:
	$(MAKE) $(ALL) SYSCFLAGS="-DCC_USE_IOS"

Linux linux:
	$(MAKE) $(ALL) SYSCFLAGS="-DCC_USE_LINUX" SYSLIBS="-Wl,-E -ldl"

Darwin macos macosx:
	$(MAKE) $(ALL) SYSCFLAGS="-DCC_USE_MACOSX -DCC_USE_READLINE" SYSLIBS="-lreadline"

mingw:
	$(MAKE) "CC_A=corecode55.dll" "CC_T=ccode.exe" \
	"AR=$(CC) -shared -o" "RANLIB=strip --strip-unneeded" \
	"SYSCFLAGS=-DCC_BUILD_AS_DLL" "SYSLIBS=" "SYSLDFLAGS=-s" ccode.exe
	$(MAKE) "CC_COMPILER=ccodec.exe" ccodec.exe

posix:
	$(MAKE) $(ALL) SYSCFLAGS="-DCC_USE_POSIX"

SunOS solaris:
	$(MAKE) $(ALL) SYSCFLAGS="-DCC_USE_POSIX -DCC_USE_DLOPEN -D_REENTRANT" SYSLIBS="-ldl"

.PHONY: all $(PLATS) help test clean default o a depend echo

cclex.o:
	$(CC) $(CFLAGS) $(CMCFLAGS) -c cclex.c

ccparser.o:
	$(CC) $(CFLAGS) $(CMCFLAGS) -c ccparser.c

cccode.o:
	$(CC) $(CFLAGS) $(CMCFLAGS) -c cccode.c
