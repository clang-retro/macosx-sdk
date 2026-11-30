/*
 * QCCompositionPickerView.h: the views and panels that show compositions and their parameters (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quartz Composer documentation.
 */
#import <AppKit/AppKit.h>
#import <QuartzComposer/QCComposition.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The notifications of the composition picker view and panel. */
extern NSString * const QCCompositionPickerViewDidSelectCompositionNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionPickerPanelDidSelectCompositionNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* A view that shows compositions to select from. */
@interface QCCompositionPickerView : NSView
{
	void *_retro_QCCompositionPickerView_reserved[1];
}
- (void)setCompositionsFromRepositoryWithProtocol:(NSString *)protocol andAttributes:(NSDictionary *)attributes;
- (NSArray *)compositions;
- (void)setDelegate:(id)delegate;
- (id)delegate;
- (void)setShowsCompositionNames:(BOOL)flag;
- (BOOL)showsCompositionNames;
- (void)setAllowsEmptySelection:(BOOL)flag;
- (BOOL)allowsEmptySelection;
- (void)setCompositionAspectRatio:(NSSize)ratio;
- (NSSize)compositionAspectRatio;
- (void)setDefaultValue:(id)value forInputKey:(NSString *)key;
- (void)resetDefaultInputValues;
- (void)setSelectedComposition:(QCComposition *)composition;
- (QCComposition *)selectedComposition;
- (void)startAnimation:(id)sender;
- (void)stopAnimation:(id)sender;
- (BOOL)isAnimating;
- (void)setMaxAnimationFrameRate:(float)maxFPS;
- (float)maxAnimationFrameRate;
- (void)setBackgroundColor:(NSColor *)color;
- (NSColor *)backgroundColor;
- (void)setDrawsBackground:(BOOL)flag;
- (BOOL)drawsBackground;
- (NSUInteger)numberOfColumns;
- (void)setNumberOfColumns:(NSUInteger)columns;
- (NSUInteger)numberOfRows;
- (void)setNumberOfRows:(NSUInteger)rows;
@end

@interface NSObject (QCCompositionPickerViewDelegate)
- (void)compositionPickerView:(QCCompositionPickerView *)pickerView didSelectComposition:(QCComposition *)composition;
- (void)compositionPickerViewDidStartAnimating:(QCCompositionPickerView *)pickerView;
- (void)compositionPickerViewWillStopAnimating:(QCCompositionPickerView *)pickerView;
@end

/* A panel with a composition picker view. */
@interface QCCompositionPickerPanel : NSPanel
{
	void *_retro_QCCompositionPickerPanel_reserved[1];
}
+ (QCCompositionPickerPanel *)sharedCompositionPickerPanel;
- (QCComposition *)selectedComposition;
- (QCCompositionPickerView *)compositionPickerView;
@end

/* A view that shows the inputs of a composition renderer. */
@interface QCCompositionParameterView : NSView
{
	void *_retro_QCCompositionParameterView_reserved[1];
}
- (void)setCompositionRenderer:(id <QCCompositionRenderer>)renderer;
- (id <QCCompositionRenderer>)compositionRenderer;
- (BOOL)hasParameters;
- (void)setBackgroundColor:(NSColor *)color;
- (NSColor *)backgroundColor;
- (void)setDrawsBackground:(BOOL)flag;
- (BOOL)drawsBackground;
- (void)setDelegate:(id)delegate;
- (id)delegate;
@end

@interface NSObject (QCCompositionParameterViewDelegate)
- (BOOL)compositionParameterView:(QCCompositionParameterView *)parameterView shouldDisplayParameterWithKey:(NSString *)portKey attributes:(NSDictionary *)portAttributes;
- (void)compositionParameterView:(QCCompositionParameterView *)parameterView didChangeParameterWithKey:(NSString *)portKey;
@end
#endif
