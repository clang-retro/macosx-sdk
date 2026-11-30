/*
 * AUGenericView.h: a Cocoa view that shows the parameters of an audio
 * unit with standard controls.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Audio Kit documentation. The class
 * has the instance size of the class on Mac OS X (measured).
 */
#import <Cocoa/Cocoa.h>
#include <AudioUnit/AudioUnit.h>

enum {
    AUViewTitleDisplayFlag      = 1 << 0,
    AUViewPropertiesDisplayFlag = 1 << 1,
    AUViewParametersDisplayFlag = 1 << 2
};

@interface AUGenericView : NSView {
	void *_retro_AUGenericView_reserved[32];
}
- (AUGenericView *)initWithAudioUnit:(AudioUnit)inAudioUnit;
- (AUGenericView *)initWithAudioUnit:(AudioUnit)inAudioUnit
                        displayFlags:(UInt32)inFlags;
- (AudioUnit)audioUnit;
- (BOOL)showsExpertParameters;
- (void)setShowsExpertParameters:(BOOL)inShowsExpertParameters;
@end
