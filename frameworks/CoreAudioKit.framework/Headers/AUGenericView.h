/*
 * AUGenericView.h: a Cocoa view that shows the parameters of an audio
 * unit with standard controls.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Audio Kit documentation. The instance
 * variables are not in this header, so do not make subclasses of it.
 */
#import <Cocoa/Cocoa.h>
#include <AudioUnit/AudioUnit.h>

enum {
    AUViewTitleDisplayFlag      = 1 << 0,
    AUViewPropertiesDisplayFlag = 1 << 1,
    AUViewParametersDisplayFlag = 1 << 2
};

@interface AUGenericView : NSView
- (AUGenericView *)initWithAudioUnit:(AudioUnit)inAudioUnit;
- (AUGenericView *)initWithAudioUnit:(AudioUnit)inAudioUnit
                        displayFlags:(UInt32)inFlags;
- (AudioUnit)audioUnit;
- (BOOL)showsExpertParameters;
- (void)setShowsExpertParameters:(BOOL)inShowsExpertParameters;
@end
