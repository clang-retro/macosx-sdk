/*
 * SKLabelNode.h: a node that draws a line of text.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SKNode.h>

/* The vertical position of the text relative to the position of the
 * node. */
enum {
	SKLabelVerticalAlignmentModeBaseline = 0,
	SKLabelVerticalAlignmentModeCenter = 1,
	SKLabelVerticalAlignmentModeTop = 2,
	SKLabelVerticalAlignmentModeBottom = 3
};
typedef NSInteger SKLabelVerticalAlignmentMode;

/* The horizontal position of the text relative to the position of the
 * node. */
enum {
	SKLabelHorizontalAlignmentModeCenter = 0,
	SKLabelHorizontalAlignmentModeLeft = 1,
	SKLabelHorizontalAlignmentModeRight = 2
};
typedef NSInteger SKLabelHorizontalAlignmentMode;

@interface SKLabelNode : SKNode
+ (instancetype)labelNodeWithText:(NSString *)text;
+ (instancetype)labelNodeWithAttributedText:(NSAttributedString *)attributedText;
+ (instancetype)labelNodeWithFontNamed:(NSString *)fontName;
- (instancetype)initWithFontNamed:(NSString *)fontName;
@property (nonatomic) SKLabelVerticalAlignmentMode verticalAlignmentMode;
@property (nonatomic) SKLabelHorizontalAlignmentMode horizontalAlignmentMode;
@property (nonatomic) NSInteger numberOfLines;
@property (nonatomic) NSLineBreakMode lineBreakMode;
@property (nonatomic) CGFloat preferredMaxLayoutWidth;
@property (nonatomic, copy) NSString *fontName;
@property (nonatomic, copy) NSString *text;
@property (nonatomic, copy) NSAttributedString *attributedText;
@property (nonatomic) CGFloat fontSize;
@property (nonatomic, retain) SKColor *fontColor;
@property (nonatomic) CGFloat colorBlendFactor;
@property (nonatomic, retain) SKColor *color;
@property (nonatomic) SKBlendMode blendMode;
@end
