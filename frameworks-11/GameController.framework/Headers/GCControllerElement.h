/*
 * GCControllerElement.h: the base class of all controller inputs.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameController documentation.
 */
#import <Foundation/Foundation.h>
#import <GameController/GCExtern.h>

@interface GCControllerElement : NSObject
/* The element that contains this element, or nil. */
@property (nonatomic, readonly, weak) GCControllerElement *collection;
/* YES if the value is analog, NO if it is digital. */
@property (nonatomic, readonly, getter=isAnalog) BOOL analog;
@end
