/*
** $Id: corecodeconf.h $
** Configuration file for Lua
** See Copyright Notice in corecode.h
*/


#ifndef corecodeconf_h
#define corecodeconf_h

#include <limits.h>
#include <stddef.h>


/*
** ===================================================================
** General Configuration File for Lua
**
** Some definitions here can be changed externally, through the compiler
** (e.g., with '-D' options): They are commented out or protected
** by '#if !defined' guards. However, several other definitions
** should be changed directly here, either because they affect the
** Lua ABI (by making the changes here, you ensure that all software
** connected to Lua, such as C libraries, will be compiled with the same
** configuration); or because they are seldom changed.
**
** Search for "@@" to find all configurable definitions.
** ===================================================================
*/


/*
** {====================================================================
** System Configuration: macros to adapt (if needed) Lua to some
** particular platform, for instance restricting it to C89.
** =====================================================================
*/

/*
@@ CC_USE_C89 controls the use of non-ISO-C89 features.
** Define it if you want Lua to avoid the use of a few C99 features
** or Windows-specific features on Windows.
*/
/* #define CC_USE_C89 */


/*
** By default, Lua on Windows use (some) specific Windows features
*/
#if !defined(CC_USE_C89) && defined(_WIN32) && !defined(_WIN32_WCE)
#define CC_USE_WINDOWS  /* enable goodies for regular Windows */
#endif


#if defined(CC_USE_WINDOWS)
#define CC_DL_DLL	/* enable support for DLL */
#define CC_USE_C89	/* broadly, Windows is C89 */
#endif


/*
** When POSIX DLL ('CC_USE_DLOPEN') is enabled, the Lua stand-alone
** application will try to dynamically link a 'readline' facility
** for its REPL.  In that case, CC_READLINELIB is the name of the
** library it will look for those facilities.  If lua.c cannot open
** the specified library, it will generate a warning and then run
** without 'readline'.  If that macro is not defined, lua.c will not
** use 'readline'.
*/
#if defined(CC_USE_LINUX)
#define CC_USE_POSIX
#define CC_USE_DLOPEN		/* needs an extra library: -ldl */
#define CC_READLINELIB		"libreadline.so"
#endif


#if defined(CC_USE_MACOSX)
#define CC_USE_POSIX
#define CC_USE_DLOPEN		/* macOS does not need -ldl */
#define CC_READLINELIB		"libedit.dylib"
#endif


#if defined(CC_USE_IOS)
#define CC_USE_POSIX
#define CC_USE_DLOPEN
#endif


#if defined(CC_USE_C89) && defined(CC_USE_POSIX)
#error "POSIX is not compatible with C89"
#endif


/*
@@ LUAI_IS32INT is true iff 'int' has (at least) 32 bits.
*/
#define LUAI_IS32INT	((UINT_MAX >> 30) >= 3)

/* }================================================================== */



/*
** {==================================================================
** Configuration for Number types. These options should not be
** set externally, because any other code connected to Lua must
** use the same configuration.
** ===================================================================
*/

/*
@@ CC_INT_TYPE defines the type for Lua integers.
@@ CC_FLOAT_TYPE defines the type for Lua floats.
** Lua should work fine with any mix of these options supported
** by your C compiler. The usual configurations are 64-bit integers
** and 'double' (the default), 32-bit integers and 'float' (for
** restricted platforms), and 'long'/'double' (for C compilers not
** compliant with C99, which may not have support for 'long long').
*/

/* predefined options for CC_INT_TYPE */
#define CC_INT_INT		1
#define CC_INT_LONG		2
#define CC_INT_LONGLONG	3

/* predefined options for CC_FLOAT_TYPE */
#define CC_FLOAT_FLOAT		1
#define CC_FLOAT_DOUBLE	2
#define CC_FLOAT_LONGDOUBLE	3


/* Default configuration ('long long' and 'double', for 64-bit Lua) */
#define CC_INT_DEFAULT		CC_INT_LONGLONG
#define CC_FLOAT_DEFAULT	CC_FLOAT_DOUBLE


/*
@@ CC_32BITS enables Lua with 32-bit integers and 32-bit floats.
*/
/* #define CC_32BITS */


/*
@@ CC_C89_NUMBERS ensures that Lua uses the largest types available for
** C89 ('long' and 'double'); Windows always has '__int64', so it does
** not need to use this case.
*/
#if defined(CC_USE_C89) && !defined(CC_USE_WINDOWS)
#define CC_C89_NUMBERS		1
#else
#define CC_C89_NUMBERS		0
#endif


#if defined(CC_32BITS)	/* { */
/*
** 32-bit integers and 'float'
*/
#if LUAI_IS32INT  /* use 'int' if big enough */
#define CC_INT_TYPE	CC_INT_INT
#else  /* otherwise use 'long' */
#define CC_INT_TYPE	CC_INT_LONG
#endif
#define CC_FLOAT_TYPE	CC_FLOAT_FLOAT

#elif CC_C89_NUMBERS	/* }{ */
/*
** largest types available for C89 ('long' and 'double')
*/
#define CC_INT_TYPE	CC_INT_LONG
#define CC_FLOAT_TYPE	CC_FLOAT_DOUBLE

#else		/* }{ */
/* use defaults */

#define CC_INT_TYPE	CC_INT_DEFAULT
#define CC_FLOAT_TYPE	CC_FLOAT_DEFAULT

#endif				/* } */


/* }================================================================== */



/*
** {==================================================================
** Configuration for Paths.
** ===================================================================
*/

/*
** CC_PATH_SEP is the character that separates templates in a path.
** CC_PATH_MARK is the string that marks the substitution points in a
** template.
** CC_EXEC_DIR in a Windows path is replaced by the executable's
** directory.
*/
#define CC_PATH_SEP            ";"
#define CC_PATH_MARK           "?"
#define CC_EXEC_DIR            "!"


/*
@@ CC_PATH_DEFAULT is the default path that Lua uses to look for
** Lua libraries.
@@ CC_CPATH_DEFAULT is the default path that Lua uses to look for
** C libraries.
** CHANGE them if your machine has a non-conventional directory
** hierarchy or if you want to install your libraries in
** non-conventional directories.
*/

#define CC_VDIR	CC_VERSION_MAJOR "." CC_VERSION_MINOR
#if defined(_WIN32)	/* { */
/*
** In Windows, any exclamation mark ('!') in the path is replaced by the
** path of the directory of the executable file of the current process.
*/
#define CC_LDIR	"!\\lua\\"
#define CC_CDIR	"!\\"
#define CC_SHRDIR	"!\\..\\share\\lua\\" CC_VDIR "\\"

#if !defined(CC_PATH_DEFAULT)
#define CC_PATH_DEFAULT  \
		CC_LDIR"?.lua;"  CC_LDIR"?\\init.lua;" \
		CC_CDIR"?.lua;"  CC_CDIR"?\\init.lua;" \
		CC_SHRDIR"?.lua;" CC_SHRDIR"?\\init.lua;" \
		".\\?.lua;" ".\\?\\init.lua"
#endif

#if !defined(CC_CPATH_DEFAULT)
#define CC_CPATH_DEFAULT \
		CC_CDIR"?.dll;" \
		CC_CDIR"..\\lib\\lua\\" CC_VDIR "\\?.dll;" \
		CC_CDIR"loadall.dll;" ".\\?.dll"
#endif

#else			/* }{ */

#define CC_ROOT	"/usr/local/"
#define CC_LDIR	CC_ROOT "share/lua/" CC_VDIR "/"
#define CC_CDIR	CC_ROOT "lib/lua/" CC_VDIR "/"

#if !defined(CC_PATH_DEFAULT)
#define CC_PATH_DEFAULT  \
		CC_LDIR"?.lua;"  CC_LDIR"?/init.lua;" \
		CC_CDIR"?.lua;"  CC_CDIR"?/init.lua;" \
		"./?.lua;" "./?/init.lua"
#endif

#if !defined(CC_CPATH_DEFAULT)
#define CC_CPATH_DEFAULT \
		CC_CDIR"?.so;" CC_CDIR"loadall.so;" "./?.so"
#endif

#endif			/* } */


/*
@@ CC_DIRSEP is the directory separator (for submodules).
** CHANGE it if your machine does not use "/" as the directory separator
** and is not Windows. (On Windows Lua automatically uses "\".)
*/
#if !defined(CC_DIRSEP)

#if defined(_WIN32)
#define CC_DIRSEP	"\\"
#else
#define CC_DIRSEP	"/"
#endif

#endif


/*
** CC_IGMARK is a mark to ignore all after it when building the
** module name (e.g., used to build the ccopen_ function name).
** Typically, the suffix after the mark is the module version,
** as in "mod-v1.2.so".
*/
#define CC_IGMARK		"-"

/* }================================================================== */


/*
** {==================================================================
** Marks for exported symbols in the C code
** ===================================================================
*/

/*
@@ CC_API is a mark for all core API functions.
@@ LUALIB_API is a mark for all auxiliary library functions.
@@ LUAMOD_API is a mark for all standard library opening functions.
** CHANGE them if you need to define those functions in some special way.
** For instance, if you want to create one Windows DLL with the core and
** the libraries, you may want to use the following definition (define
** CC_BUILD_AS_DLL to get it).
*/
#if defined(CC_BUILD_AS_DLL)	/* { */

#if defined(CC_CORE) || defined(CC_LIB)	/* { */
#define CC_API __declspec(dllexport)
#else						/* }{ */
#define CC_API __declspec(dllimport)
#endif						/* } */

#else				/* }{ */

#define CC_API		extern

#endif				/* } */


/*
** More often than not the libs go together with the core.
*/
#define LUALIB_API	CC_API

#if defined(__cplusplus)
/* Lua uses the "C name" when calling open functions */
#define LUAMOD_API	extern "C"
#else
#define LUAMOD_API	CC_API
#endif

/* }================================================================== */


/*
** {==================================================================
** Compatibility with previous versions
** ===================================================================
*/

/*
@@ CC_COMPAT_GLOBAL avoids 'global' being a reserved word
*/
#define CC_COMPAT_GLOBAL


/*
@@ CC_COMPAT_MATHLIB controls the presence of several deprecated
** functions in the mathematical library.
** (These functions were already officially removed in 5.3;
** nevertheless they are still available here.)
*/
/* #define CC_COMPAT_MATHLIB */


/*
@@ The following macros supply trivial compatibility for some
** changes in the API. The macros themselves document how to
** change your code to avoid using them.
** (Once more, these macros were officially removed in 5.3, but they are
** still available here.)
*/
#define lua_strlen(L,i)		lua_rawlen(L, (i))

#define lua_objlen(L,i)		lua_rawlen(L, (i))

#define lua_equal(L,idx1,idx2)		lua_compare(L,(idx1),(idx2),CC_OPEQ)
#define lua_lessthan(L,idx1,idx2)	lua_compare(L,(idx1),(idx2),CC_OPLT)

/* }================================================================== */



/*
** {==================================================================
** Configuration for Numbers (low-level part).
** Change these definitions if no predefined CC_FLOAT_* / CC_INT_*
** satisfy your needs.
** ===================================================================
*/

/*
@@ CCAI_UACNUMBER is the result of a 'default argument promotion'
@@ over a floating number.
@@ l_floatatt(x) corrects float attribute 'x' to the proper float type
** by prefixing it with one of FLT/DBL/LDBL.
@@ CC_NUMBER_FRMLEN is the length modifier for writing floats.
@@ CC_NUMBER_FMT is the format for writing floats with the maximum
** number of digits that respects tostring(tonumber(numeral)) == numeral.
** (That would be floor(log10(2^n)), where n is the number of bits in
** the float mantissa.)
@@ CC_NUMBER_FMT_N is the format for writing floats with the minimum
** number of digits that ensures tonumber(tostring(number)) == number.
** (That would be CC_NUMBER_FMT+2.)
@@ l_mathop allows the addition of an 'l' or 'f' to all math operations.
@@ l_floor takes the floor of a float.
@@ lua_str2number converts a decimal numeral to a number.
*/


/* The following definition is good for most cases here */

#define l_floor(x)		(l_mathop(floor)(x))


/* now the variable definitions */

#if CC_FLOAT_TYPE == CC_FLOAT_FLOAT		/* { single float */

#define CC_NUMBER	float

#define l_floatatt(n)		(FLT_##n)

#define CCAI_UACNUMBER	double

#define CC_NUMBER_FRMLEN	""
#define CC_NUMBER_FMT		"%.7g"
#define CC_NUMBER_FMT_N	"%.9g"

#define l_mathop(op)		op##f

#define lua_str2number(s,p)	strtof((s), (p))


#elif CC_FLOAT_TYPE == CC_FLOAT_LONGDOUBLE	/* }{ long double */

#define CC_NUMBER	long double

#define l_floatatt(n)		(LDBL_##n)

#define CCAI_UACNUMBER	long double

#define CC_NUMBER_FRMLEN	"L"
#define CC_NUMBER_FMT		"%.19Lg"
#define CC_NUMBER_FMT_N	"%.21Lg"

#define l_mathop(op)		op##l

#define lua_str2number(s,p)	strtold((s), (p))

#elif CC_FLOAT_TYPE == CC_FLOAT_DOUBLE	/* }{ double */

#define CC_NUMBER	double

#define l_floatatt(n)		(DBL_##n)

#define CCAI_UACNUMBER	double

#define CC_NUMBER_FRMLEN	""
#define CC_NUMBER_FMT		"%.15g"
#define CC_NUMBER_FMT_N	"%.17g"

#define l_mathop(op)		op

#define lua_str2number(s,p)	strtod((s), (p))

#else						/* }{ */

#error "numeric float type not defined"

#endif					/* } */



/*
@@ CC_UNSIGNED is the unsigned version of CC_INTEGER.
@@ CCAI_UACINT is the result of a 'default argument promotion'
@@ over a CC_INTEGER.
@@ CC_INTEGER_FRMLEN is the length modifier for reading/writing integers.
@@ CC_INTEGER_FMT is the format for writing integers.
@@ CC_MAXINTEGER is the maximum value for a CC_INTEGER.
@@ CC_MININTEGER is the minimum value for a CC_INTEGER.
@@ CC_MAXUNSIGNED is the maximum value for a CC_UNSIGNED.
@@ lua_integer2str converts an integer to a string.
*/


/* The following definitions are good for most cases here */

#define CC_INTEGER_FMT		"%" CC_INTEGER_FRMLEN "d"

#define CCAI_UACINT		CC_INTEGER

#define lua_integer2str(s,sz,n)  \
	l_sprintf((s), sz, CC_INTEGER_FMT, (CCAI_UACINT)(n))

/*
** use CCAI_UACINT here to avoid problems with promotions (which
** can turn a comparison between unsigneds into a signed comparison)
*/
#define CC_UNSIGNED		unsigned CCAI_UACINT


/* now the variable definitions */

#if CC_INT_TYPE == CC_INT_INT		/* { int */

#define CC_INTEGER		int
#define CC_INTEGER_FRMLEN	""

#define CC_MAXINTEGER		INT_MAX
#define CC_MININTEGER		INT_MIN

#define CC_MAXUNSIGNED		UINT_MAX

#elif CC_INT_TYPE == CC_INT_LONG	/* }{ long */

#define CC_INTEGER		long
#define CC_INTEGER_FRMLEN	"l"

#define CC_MAXINTEGER		LONG_MAX
#define CC_MININTEGER		LONG_MIN

#define CC_MAXUNSIGNED		ULONG_MAX

#elif CC_INT_TYPE == CC_INT_LONGLONG	/* }{ long long */

/* use presence of macro LLONG_MAX as proxy for C99 compliance */
#if defined(LLONG_MAX)		/* { */
/* use ISO C99 stuff */

#define CC_INTEGER		long long
#define CC_INTEGER_FRMLEN	"ll"

#define CC_MAXINTEGER		LLONG_MAX
#define CC_MININTEGER		LLONG_MIN

#define CC_MAXUNSIGNED		ULLONG_MAX

#elif defined(CC_USE_WINDOWS) /* }{ */
/* in Windows, can use specific Windows types */

#define CC_INTEGER		__int64
#define CC_INTEGER_FRMLEN	"I64"

#define CC_MAXINTEGER		_I64_MAX
#define CC_MININTEGER		_I64_MIN

#define CC_MAXUNSIGNED		_UI64_MAX

#else				/* }{ */

#error "Compiler does not support 'long long'. Use option '-DCC_32BITS' \
  or '-DCC_C89_NUMBERS' (see file 'luaconf.h' for details)"

#endif				/* } */

#else				/* }{ */

#error "numeric integer type not defined"

#endif				/* } */

/* }================================================================== */


/*
** {==================================================================
** Dependencies with C99 and other C details
** ===================================================================
*/

/*
@@ l_sprintf is equivalent to 'snprintf' or 'sprintf' in C89.
** (All uses in Lua have only one format item.)
*/
#if !defined(CC_USE_C89)
#define l_sprintf(s,sz,f,i)	snprintf(s,sz,f,i)
#else
#define l_sprintf(s,sz,f,i)	((void)(sz), sprintf(s,f,i))
#endif


/*
@@ lua_strx2number converts a hexadecimal numeral to a number.
** In C99, 'strtod' does that conversion. Otherwise, you can
** leave 'lua_strx2number' undefined and Lua will provide its own
** implementation.
*/
#if !defined(CC_USE_C89)
#define lua_strx2number(s,p)		lua_str2number(s,p)
#endif


/*
@@ lua_pointer2str converts a pointer to a readable string in a
** non-specified way.
*/
#define lua_pointer2str(buff,sz,p)	l_sprintf(buff,sz,"%p",p)


/*
@@ lua_number2strx converts a float to a hexadecimal numeral.
** In C99, 'sprintf' (with format specifiers '%a'/'%A') does that.
** Otherwise, you can leave 'lua_number2strx' undefined and Lua will
** provide its own implementation.
*/
#if !defined(CC_USE_C89)
#define lua_number2strx(L,b,sz,f,n)  \
	((void)L, l_sprintf(b,sz,f,(CCAI_UACNUMBER)(n)))
#endif


/*
** 'strtof' and 'opf' variants for math functions are not valid in
** C89. Otherwise, the macro 'HUGE_VALF' is a good proxy for testing the
** availability of these variants. ('math.h' is already included in
** all files that use these macros.)
*/
#if defined(CC_USE_C89) || (defined(HUGE_VAL) && !defined(HUGE_VALF))
#undef l_mathop  /* variants not available */
#undef lua_str2number
#define l_mathop(op)		(corecode_Number)op  /* no variant */
#define lua_str2number(s,p)	((corecode_Number)strtod((s), (p)))
#endif


/*
@@ CC_KCONTEXT is the type of the context ('ctx') for continuation
** functions.  It must be a numerical type; Lua will use 'intptr_t' if
** available, otherwise it will use 'ptrdiff_t' (the nearest thing to
** 'intptr_t' in C89)
*/
#define CC_KCONTEXT	ptrdiff_t

#if !defined(CC_USE_C89) && defined(__STDC_VERSION__) && \
    __STDC_VERSION__ >= 199901L
#include <stdint.h>
#if defined(INTPTR_MAX)  /* even in C99 this type is optional */
#undef CC_KCONTEXT
#define CC_KCONTEXT	intptr_t
#endif
#endif


/*
@@ lua_getlocaledecpoint gets the locale "radix character" (decimal point).
** Change that if you do not want to use C locales. (Code using this
** macro must include the header 'locale.h'.)
*/
#if !defined(lua_getlocaledecpoint)
#define lua_getlocaledecpoint()		(localeconv()->decimal_point[0])
#endif


/*
** macros to improve jump prediction, used mostly for error handling
** and debug facilities. (Some macros in the Lua API use these macros.
** Define CC_NOBUILTIN if you do not want '__builtin_expect' in your
** code.)
*/
#if !defined(luai_likely)

#if defined(__GNUC__) && !defined(CC_NOBUILTIN)
#define luai_likely(x)		(__builtin_expect(((x) != 0), 1))
#define luai_unlikely(x)	(__builtin_expect(((x) != 0), 0))
#else
#define luai_likely(x)		(x)
#define luai_unlikely(x)	(x)
#endif

#endif



/* }================================================================== */


/*
** {==================================================================
** Language Variations
** =====================================================================
*/

/*
@@ CC_NOCVTN2S/CC_NOCVTS2N control how Lua performs some
** coercions. Define CC_NOCVTN2S to turn off automatic coercion from
** numbers to strings. Define CC_NOCVTS2N to turn off automatic
** coercion from strings to numbers.
*/
/* #define CC_NOCVTN2S */
/* #define CC_NOCVTS2N */


/*
@@ CC_USE_APICHECK turns on several consistency checks on the C API.
** Define it as a help when debugging C code.
*/
/* #define CC_USE_APICHECK */

/* }================================================================== */


/*
** {==================================================================
** Macros that affect the API and must be stable (that is, must be the
** same when you compile Lua and when you compile code that links to
** Lua).
** =====================================================================
*/

/*
@@ CC_EXTRASPACE defines the size of a raw memory area associated with
** a Lua state with very fast access.
** CHANGE it if you need a different size.
*/
#define CC_EXTRASPACE		(sizeof(void *))


/*
@@ CC_IDSIZE gives the maximum size for the description of the source
** of a function in debug information.
** CHANGE it if you want a different size.
*/
#define CC_IDSIZE	60


/*
@@ LUAL_BUFFERSIZE is the initial buffer size used by the lauxlib
** buffer system.
*/
#define LUAL_BUFFERSIZE   ((int)(16 * sizeof(void*) * sizeof(corecode_Number)))


/*
@@ LUAI_MAXALIGN defines fields that, when used in a union, ensure
** maximum alignment for the other items in that union.
*/
#define LUAI_MAXALIGN  corecode_Number n; double u; void *s; corecode_Integer i; long l

/* }================================================================== */





/* =================================================================== */

/*
** Local configuration. You can use this space to add your redefinitions
** without modifying the main part of the file.
*/



#endif

