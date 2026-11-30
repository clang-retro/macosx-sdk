/*
 * CATiledLayer.h: a layer that draws its contents in tiles, at more
 * than one level of detail (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* A tiled layer. The delegate draws each tile in -drawLayer:inContext:. */
@interface CATiledLayer : CALayer
+ (CFTimeInterval)fadeDuration;
- (size_t)levelsOfDetail;
- (void)setLevelsOfDetail:(size_t)n;
- (size_t)levelsOfDetailBias;
- (void)setLevelsOfDetailBias:(size_t)n;
- (CGSize)tileSize;
- (void)setTileSize:(CGSize)s;
@end

#endif
