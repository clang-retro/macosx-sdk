/*
 * AUPannerView.h: a Cocoa view for the panner audio units of
 * Mac OS X 10.5 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Audio Kit documentation. The class
 * has the instance size of the class on Mac OS X (measured).
 */
#import <Cocoa/Cocoa.h>
#include <AudioUnit/AudioUnit.h>
#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@interface AUPannerView : NSView
+ (AUPannerView *)AUPannerViewWithAudioUnit:(AudioUnit)au;
- (AudioUnit)audioUnit;
@end
#endif
