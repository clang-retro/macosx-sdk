/*
 * NSCell.h: the cells that draw the contents of controls.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/NSText.h>
#import <AppKit/NSParagraphStyle.h>

@class NSAttributedString, NSEvent, NSFont, NSFormatter, NSImage, NSMenu, NSText, NSView;

/* The kinds of cell. */
typedef enum _NSCellType {
	NSNullCellType = 0,
	NSTextCellType = 1,
	NSImageCellType = 2
} NSCellType;

/* The attributes of a cell, for -setCellAttribute:to:. */
typedef enum _NSCellAttribute {
	NSCellDisabled = 0,
	NSCellState = 1,
	NSPushInCell = 2,
	NSCellEditable = 3,
	NSChangeGrayCell = 4,
	NSCellHighlighted = 5,
	NSCellLightsByContents = 6,
	NSCellLightsByGray = 7,
	NSChangeBackgroundCell = 8,
	NSCellLightsByBackground = 9,
	NSCellIsBordered = 10,
	NSCellHasOverlappingImage = 11,
	NSCellHasImageHorizontal = 12,
	NSCellHasImageOnLeftOrBottom = 13,
	NSCellChangesContents = 14,
	NSCellIsInsetButton = 15,
	NSCellAllowsMixedState = 16
} NSCellAttribute;

/* Where the image of a cell is, relative to its title. */
typedef enum _NSCellImagePosition {
	NSNoImage = 0,
	NSImageOnly = 1,
	NSImageLeft = 2,
	NSImageRight = 3,
	NSImageBelow = 4,
	NSImageAbove = 5,
	NSImageOverlaps = 6
} NSCellImagePosition;

/* The states of a cell. */
enum {
	NSMixedState = -1,
	NSOffState = 0,
	NSOnState = 1
};

/* How a cell shows that it is pushed or on. */
enum {
	NSNoCellMask = 0,
	NSContentsCellMask = 1,
	NSPushInCellMask = 2,
	NSChangeGrayCellMask = 4,
	NSChangeBackgroundCellMask = 8
};

/* The tints of the controls. */
typedef enum _NSControlTint {
	NSDefaultControlTint = 0,
	NSBlueControlTint = 1,
	NSGraphiteControlTint = 6,
	NSClearControlTint = 7
} NSControlTint;

/* The sizes of the controls. */
typedef enum {
	NSRegularControlSize,
	NSSmallControlSize,
	NSMiniControlSize
} NSControlSize;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The style of the background behind a cell or a view (10.5). */
enum {
	NSBackgroundStyleLight = 0,
	NSBackgroundStyleDark,
	NSBackgroundStyleRaised,
	NSBackgroundStyleLowered
};
typedef NSInteger NSBackgroundStyle;
#endif

/* An object that draws one value of a control: text or an image. */
@interface NSCell : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSCell_reserved[4];
}
+ (BOOL)prefersTrackingUntilMouseUp;
- (id)initTextCell:(NSString *)aString;
- (id)initImageCell:(NSImage *)image;
- (NSView *)controlView;
- (void)setControlView:(NSView *)view AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSCellType)type;
- (void)setType:(NSCellType)aType;
- (int)state;
- (void)setState:(int)value;
- (id)target;
- (void)setTarget:(id)anObject;
- (SEL)action;
- (void)setAction:(SEL)aSelector;
- (int)tag;
- (void)setTag:(int)anInt;
- (NSString *)title;
- (void)setTitle:(NSString *)aString;
- (BOOL)isOpaque;
- (BOOL)isEnabled;
- (void)setEnabled:(BOOL)flag;
- (int)sendActionOn:(int)mask;
- (BOOL)isContinuous;
- (void)setContinuous:(BOOL)flag;
- (BOOL)isEditable;
- (void)setEditable:(BOOL)flag;
- (BOOL)isSelectable;
- (void)setSelectable:(BOOL)flag;
- (BOOL)isBordered;
- (void)setBordered:(BOOL)flag;
- (BOOL)isBezeled;
- (void)setBezeled:(BOOL)flag;
- (BOOL)isScrollable;
- (void)setScrollable:(BOOL)flag;
- (BOOL)isHighlighted;
- (void)setHighlighted:(BOOL)flag;
- (NSTextAlignment)alignment;
- (void)setAlignment:(NSTextAlignment)mode;
- (BOOL)wraps;
- (void)setWraps:(BOOL)flag;
- (NSFont *)font;
- (void)setFont:(NSFont *)fontObj;
- (int)entryType;
- (void)setEntryType:(int)aType;
- (BOOL)isEntryAcceptable:(NSString *)aString;
- (NSString *)keyEquivalent;
- (void)setFormatter:(NSFormatter *)newFormatter;
- (id)formatter;
- (id)objectValue;
- (void)setObjectValue:(id)obj;
- (BOOL)hasValidObjectValue;
- (NSString *)stringValue;
- (void)setStringValue:(NSString *)aString;
- (NSComparisonResult)compare:(id)otherCell;
- (int)intValue;
- (void)setIntValue:(int)anInt;
- (float)floatValue;
- (void)setFloatValue:(float)aFloat;
- (double)doubleValue;
- (void)setDoubleValue:(double)aDouble;
- (void)takeIntValueFrom:(id)sender;
- (void)takeStringValueFrom:(id)sender;
- (void)takeObjectValueFrom:(id)sender;
- (void)takeFloatValueFrom:(id)sender;
- (void)takeDoubleValueFrom:(id)sender;
- (NSImage *)image;
- (void)setImage:(NSImage *)image;
- (void)setControlTint:(NSControlTint)controlTint;
- (NSControlTint)controlTint;
- (void)setControlSize:(NSControlSize)size;
- (NSControlSize)controlSize;
- (id)representedObject;
- (void)setRepresentedObject:(id)anObject;
- (int)cellAttribute:(NSCellAttribute)aParameter;
- (void)setCellAttribute:(NSCellAttribute)aParameter to:(int)value;
- (NSRect)imageRectForBounds:(NSRect)theRect;
- (NSRect)titleRectForBounds:(NSRect)theRect;
- (NSRect)drawingRectForBounds:(NSRect)theRect;
- (NSSize)cellSize;
- (NSSize)cellSizeForBounds:(NSRect)aRect;
- (NSColor *)highlightColorWithFrame:(NSRect)cellFrame inView:(NSView *)controlView;
- (void)calcDrawInfo:(NSRect)aRect;
- (NSText *)setUpFieldEditorAttributes:(NSText *)textObj;
- (void)drawInteriorWithFrame:(NSRect)cellFrame inView:(NSView *)controlView;
- (void)drawWithFrame:(NSRect)cellFrame inView:(NSView *)controlView;
- (void)highlight:(BOOL)flag withFrame:(NSRect)cellFrame inView:(NSView *)controlView;
- (int)mouseDownFlags;
- (void)getPeriodicDelay:(float *)delay interval:(float *)interval;
- (BOOL)startTrackingAt:(NSPoint)startPoint inView:(NSView *)controlView;
- (BOOL)continueTracking:(NSPoint)lastPoint at:(NSPoint)currentPoint inView:(NSView *)controlView;
- (void)stopTracking:(NSPoint)lastPoint at:(NSPoint)stopPoint inView:(NSView *)controlView mouseIsUp:(BOOL)flag;
- (BOOL)trackMouse:(NSEvent *)theEvent inRect:(NSRect)cellFrame ofView:(NSView *)controlView untilMouseUp:(BOOL)flag;
- (void)editWithFrame:(NSRect)aRect inView:(NSView *)controlView editor:(NSText *)textObj delegate:(id)anObject event:(NSEvent *)theEvent;
- (void)selectWithFrame:(NSRect)aRect inView:(NSView *)controlView editor:(NSText *)textObj delegate:(id)anObject start:(int)selStart length:(int)selLength;
- (void)endEditing:(NSText *)textObj;
- (void)resetCursorRect:(NSRect)cellFrame inView:(NSView *)controlView;
- (void)setMenu:(NSMenu *)aMenu;
- (NSMenu *)menu;
- (NSMenu *)menuForEvent:(NSEvent *)event inRect:(NSRect)cellFrame ofView:(NSView *)view;
+ (NSMenu *)defaultMenu;
- (void)setSendsActionOnEndEditing:(BOOL)flag;
- (BOOL)sendsActionOnEndEditing;
- (NSWritingDirection)baseWritingDirection AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void)setBaseWritingDirection:(NSWritingDirection)writingDirection AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void)setLineBreakMode:(NSLineBreakMode)mode AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSLineBreakMode)lineBreakMode AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setAllowsUndo:(BOOL)allowsUndo AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)allowsUndo AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSAttributedString *)attributedStringValue;
- (void)setAttributedStringValue:(NSAttributedString *)obj;
- (BOOL)allowsEditingTextAttributes;
- (void)setAllowsEditingTextAttributes:(BOOL)flag;
- (BOOL)importsGraphics;
- (void)setImportsGraphics:(BOOL)flag;
- (void)setAllowsMixedState:(BOOL)flag;
- (BOOL)allowsMixedState;
- (int)nextState;
- (void)setNextState;
- (void)setMnemonicLocation:(unsigned)location;
- (unsigned)mnemonicLocation;
- (NSString *)mnemonic;
- (void)setTitleWithMnemonic:(NSString *)stringWithAmpersand;
- (void)setRefusesFirstResponder:(BOOL)flag;
- (BOOL)refusesFirstResponder;
- (BOOL)acceptsFirstResponder;
- (void)setShowsFirstResponder:(BOOL)showFR;
- (BOOL)showsFirstResponder;
- (void)performClick:(id)sender;
- (void)setFocusRingType:(int)focusRingType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (int)focusRingType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (int)defaultFocusRingType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
@end

/* Draw a cell from three images: the left, the middle and the right
   part (10.5 and later). */
APPKIT_EXTERN void NSDrawThreePartImage(NSRect frame, NSImage *startCap, NSImage *centerFill, NSImage *endCap, BOOL vertical, NSCompositingOperation op, float alphaFraction, BOOL flipped) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
/* Draw a cell from nine images (10.5 and later). */
APPKIT_EXTERN void NSDrawNinePartImage(NSRect frame, NSImage *topLeftCorner, NSImage *topEdgeFill, NSImage *topRightCorner, NSImage *leftEdgeFill, NSImage *centerFill, NSImage *rightEdgeFill, NSImage *bottomLeftCorner, NSImage *bottomEdgeFill, NSImage *bottomRightCorner, NSCompositingOperation op, float alphaFraction, BOOL flipped) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

APPKIT_EXTERN NSString *NSControlTintDidChangeNotification;
