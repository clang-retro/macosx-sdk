/*
 * QuickLookUI.h: the umbrella header of Quick Look UI (Mac OS X 10.6
 * and later). Quick Look UI is in the Quartz umbrella framework:
 * include <Quartz/Quartz.h>.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#import <QuickLookUI/QLPreviewItem.h>
#import <QuickLookUI/QLPreviewPanel.h>
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#import <QuickLookUI/QLPreviewView.h>
#endif
