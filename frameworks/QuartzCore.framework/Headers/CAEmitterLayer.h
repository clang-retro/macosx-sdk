/*
 * CAEmitterLayer.h: a layer that emits and draws particles (10.6 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@class CAEmitterCell;

/* A particle system. */
@interface CAEmitterLayer : CALayer
/* Get and set the cells (CAEmitterCell) that the layer emits. */
- (NSArray *)emitterCells;
- (void)setEmitterCells:(NSArray *)cells;
/* Get and set the multiplier of the birth rates and of the lifetimes. */
- (float)birthRate;
- (void)setBirthRate:(float)rate;
- (float)lifetime;
- (void)setLifetime:(float)value;
/* Get and set the center of the emitter. */
- (CGPoint)emitterPosition;
- (void)setEmitterPosition:(CGPoint)point;
- (CGFloat)emitterZPosition;
- (void)setEmitterZPosition:(CGFloat)value;
/* Get and set the size of the emitter. */
- (CGSize)emitterSize;
- (void)setEmitterSize:(CGSize)size;
- (CGFloat)emitterDepth;
- (void)setEmitterDepth:(CGFloat)value;
/* Get and set the shape of the emitter and where on it the particles
   start. */
- (NSString *)emitterShape;
- (void)setEmitterShape:(NSString *)shape;
- (NSString *)emitterMode;
- (void)setEmitterMode:(NSString *)mode;
/* Get and set the order in which the particles are drawn. */
- (NSString *)renderMode;
- (void)setRenderMode:(NSString *)mode;
/* Get and set whether the particles keep their depth. */
- (BOOL)preservesDepth;
- (void)setPreservesDepth:(BOOL)flag;
/* Get and set the multipliers of the speed, the scale and the spin. */
- (float)velocity;
- (void)setVelocity:(float)value;
- (float)scale;
- (void)setScale:(float)value;
- (float)spin;
- (void)setSpin:(float)value;
/* Get and set the seed of the random numbers. */
- (unsigned int)seed;
- (void)setSeed:(unsigned int)seed;
@end

/* The values of emitterShape. */
CA_EXTERN NSString *const kCAEmitterLayerPoint AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAEmitterLayerLine AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAEmitterLayerRectangle AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAEmitterLayerCuboid AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAEmitterLayerCircle AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAEmitterLayerSphere AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The values of emitterMode. */
CA_EXTERN NSString *const kCAEmitterLayerPoints AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAEmitterLayerOutline AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAEmitterLayerSurface AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAEmitterLayerVolume AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The values of renderMode. */
CA_EXTERN NSString *const kCAEmitterLayerUnordered AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAEmitterLayerOldestFirst AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAEmitterLayerOldestLast AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAEmitterLayerBackToFront AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAEmitterLayerAdditive AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

#endif
