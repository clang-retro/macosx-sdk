/*
 * Quartz.h: the umbrella header of the Quartz framework (Mac OS X 10.4
 * and later). It includes Quartz Composer and PDF Kit, and Image Kit
 * and Quartz Filters on Mac OS X 10.5 and later, and Quick Look UI
 * on 10.6 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <AvailabilityMacros.h>
#import <QuartzComposer/QuartzComposer.h>
#import <PDFKit/PDFKit.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#import <ImageKit/ImageKit.h>
#import <QuartzFilters/QuartzFilters.h>
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#import <QuickLookUI/QuickLookUI.h>
#endif
