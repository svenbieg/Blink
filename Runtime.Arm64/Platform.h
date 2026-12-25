//============
// Platform.h
//============

#pragma once


//======================
// Forward-Declarations
//======================

#ifndef __addr_t
#define __addr_t unsigned long int
#endif

#ifndef __bool_t
#define __bool_t bool
#endif

#define __force_inline __attribute__((always_inline)) inline

#ifndef __isense_t
#define __isense_t unsigned long int
#endif

#ifndef __long
#define __long
#endif

#ifndef __long_long
#define __long_long long
#endif

#define COPY_MAX 2

typedef __uint128_t SIMD128;
