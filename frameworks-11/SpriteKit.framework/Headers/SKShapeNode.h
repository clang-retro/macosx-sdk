/*
 * SKShapeNode.h: a node that draws a path, with a fill and a stroke.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SKNode.h>

@class SKTexture;

@interface SKShapeNode : SKNode
+ (instancetype)shapeNodeWithPath:(CGPathRef)path;
+ (instancetype)shapeNodeWithPath:(CGPathRef)path centered:(BOOL)centered;
+ (instancetype)shapeNodeWithRect:(CGRect)rect;
+ (instancetype)shapeNodeWithRectOfSize:(CGSize)size;
+ (instancetype)shapeNodeWithRect:(CGRect)rect cornerRadius:(CGFloat)cornerRadius;
+ (instancetype)shapeNodeWithCircleOfRadius:(CGFloat)radius;
+ (instancetype)shapeNodeWithEllipseInRect:(CGRect)rect;
+ (instancetype)shapeNodeWithEllipseOfSize:(CGSize)size;
+ (instancetype)shapeNodeWithPoints:(CGPoint *)points count:(size_t)numPoints;
+ (instancetype)shapeNodeWithSplinePoints:(CGPoint *)points count:(size_t)numPoints;
@property (nonatomic) CGPathRef path;
@property (nonatomic, retain) SKColor *strokeColor;
@property (nonatomic, retain) SKColor *fillColor;
@property (nonatomic) SKBlendMode blendMode;
@property (nonatomic, getter=isAntialiased) BOOL antialiased;
@property (nonatomic) CGFloat lineWidth;
@property (nonatomic) CGFloat glowWidth;
@property (nonatomic) CGLineCap lineCap;
@property (nonatomic) CGLineJoin lineJoin;
@property (nonatomic) CGFloat miterLimit;
@property (nonatomic, readonly) CGFloat lineLength;
@property (nonatomic, retain) SKTexture *fillTexture;
@property (nonatomic, retain) SKTexture *strokeTexture;
@end
