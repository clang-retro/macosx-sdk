/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/fp*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __FP__
#define __FP__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct decimal decimal;
typedef struct decform decform;

#define SIGDIGLEN 36

#define DECSTROUTLEN 80

enum {
    FLOATDECIMAL = 0,
    FIXEDDECIMAL = 1,
};

struct decimal {
    char sgn;
    char unused;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[SIGDIGLEN];
        unsigned char unused;
    } sig;
};

struct decform {
    char style;
    char unused;
    short digits;
};

typedef short relop;

enum {
    GREATERTHAN = 0,
    LESSTHAN = 1,
    EQUALTO = 2,
    UNORDERED = 3,
};

extern const double pi AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern double compound(double rate, double periods) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern double annuity(double rate, double periods) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern double randomx(double *x) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern relop relation(double x, double y) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void num2dec(const decform *f, double x, decimal *d) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern double dec2num(const decimal *d) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void dec2str(const decform *f, const decimal *d, char *s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void str2dec(const char *s, short *ix, decimal *d, short *vp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern float dec2f(const decimal *d) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short dec2s(const decimal *d) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long dec2l(const decimal *d) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern double x80tod(const extended80 *x80) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void dtox80(const double *x, extended80 *x80) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ldtox80(const long double *x, extended80 *x80) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void x80told(const extended80 *x80, long double *x) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1020
extern double nextafterd(double x, double y) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __FP__ */
