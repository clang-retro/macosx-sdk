/*
 * CoreDataDefines.h: the version numbers of Core Data (Mac OS X 10.4
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>

#ifndef COREDATA_EXTERN
#ifdef __cplusplus
#define COREDATA_EXTERN extern "C"
#else
#define COREDATA_EXTERN extern
#endif
#endif

/* The version of the Core Data framework that the program runs with. */
COREDATA_EXTERN double NSCoreDataVersionNumber;

#define NSCoreDataVersionNumber10_4 46.0
#define NSCoreDataVersionNumber10_4_3 77.0
#define NSCoreDataVersionNumber10_5 185.0
#define NSCoreDataVersionNumber10_5_3 186.0
