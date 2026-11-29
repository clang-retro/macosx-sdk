/*
 * CarbonCore/MacTypes.h: CoreFoundation's CFBase.h includes this file.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 *
 * The file includes MacTypes.h of the CarbonCore framework (in the
 * CoreServices umbrella framework). Clang finds a framework in an
 * umbrella framework only from a header of that umbrella, so CFBase.h
 * cannot include <CarbonCore/MacTypes.h> directly.
 */
#include <CoreServices/../Frameworks/CarbonCore.framework/Headers/MacTypes.h>
