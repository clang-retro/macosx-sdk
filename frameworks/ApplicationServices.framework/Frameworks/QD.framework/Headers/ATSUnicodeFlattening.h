/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QD/ATSUnicodeFlattening*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __ATSUNICODEFLATTENING__
#define __ATSUNICODEFLATTENING__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <QD/ATSUnicodeTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern OSStatus ATSUFlattenStyleRunsToStream(ATSUFlattenedDataStreamFormat iStreamFormat, ATSUFlattenStyleRunOptions iFlattenOptions, ItemCount iNumberOfRunInfo, const ATSUStyleRunInfo iRunInfoArray[], ItemCount iNumberOfStyleObjects, const ATSUStyle iStyleArray[], ByteCount iStreamBufferSize, void *oStreamBuffer, ByteCount *oActualStreamBufferSize) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus ATSUUnflattenStyleRunsFromStream(ATSUFlattenedDataStreamFormat iStreamFormat, ATSUUnFlattenStyleRunOptions iUnflattenOptions, ByteCount iStreamBufferSize, const void *iStreamBuffer, ItemCount iNumberOfRunInfo, ItemCount iNumberOfStyleObjects, ATSUStyleRunInfo oRunInfoArray[], ATSUStyle oStyleArray[], ItemCount *oActualNumberOfRunInfo, ItemCount *oActualNumberOfStyleObjects) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ATSUNICODEFLATTENING__ */
