/*
 * IMAVControl.h: the controls that a program adds to the control bar
 * of an iChat Theater session (Mac OS X 10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Instant Message documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@class IMAVControl;

/* The control bar of the session. Do not make subclasses of the classes
   here on i386. */
@interface IMAVControlBar : NSObject {
	void *_retro_IMAVControlBar_reserved[4];
}
+ (IMAVControlBar *)sharedInstance;
- (void)addControl:(IMAVControl *)control;
- (void)removeControl:(IMAVControl *)control;
- (void)removeAllControls;
- (NSArray *)controls;
@end

/* A control of the control bar. */
@interface IMAVControl : NSObject {
	void *_retro_IMAVControl_reserved[8];
}
- (id)target;
- (void)setTarget:(id)target;
- (SEL)action;
- (void)setAction:(SEL)action;
- (BOOL)isEnabled;
- (void)setEnabled:(BOOL)flag;
- (NSInteger)tag;
- (void)setTag:(NSInteger)tag;
- (double)doubleValue;
- (void)setDoubleValue:(double)value;
- (float)floatValue;
- (void)setFloatValue:(float)value;
- (int)intValue;
- (void)setIntValue:(int)value;
- (NSInteger)integerValue;
- (void)setIntegerValue:(NSInteger)value;
@end

/* A button of the control bar. */
@interface IMAVButton : IMAVControl
- (NSInteger)state;
- (void)setState:(NSInteger)state;
@end

/* A slider of the control bar. */
@interface IMAVSlider : IMAVControl
- (double)minValue;
- (void)setMinValue:(double)value;
- (double)maxValue;
- (void)setMaxValue:(double)value;
@end
#endif
