/*
 * clang-retro macosx-sdk changed this file on 2026-12-22: the kernel-only, private, other-platform and DriverKit blocks were removed with unifdef, as the xnu build does for the user headers of macOS 11 and later, and the header was changed as the SDK has it (see copy11).
 * The original file is xnu-12377.121.6/bsd/arm/profile.h of the Darwin sources.
 */
/*
 * Copyright (c) 2000-2007 Apple Inc. All rights reserved.
 */
/*
 * Copyright (c) 1997, Apple Computer, Inc. All rights reserved.
 *
 */

#ifndef _BSD_ARM_PROFILE_H_
#define _BSD_ARM_PROFILE_H_

#if defined (__arm__) || defined (__arm64__)

#include <sys/appleapiopts.h>


#endif /* defined (__arm__) || defined (__arm64__) */

#endif /* _BSD_ARM_PROFILE_H_ */
