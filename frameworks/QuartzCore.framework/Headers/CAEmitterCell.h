/*
 * CAEmitterCell.h: one kind of particle of an emitter layer (10.6 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

/* A particle source of a CAEmitterLayer. A cell can hold cells that
   its particles emit. */
@interface CAEmitterCell : NSObject <NSCoding, CAMediaTiming> {
@private
	void *_retro_CAEmitterCell_reserved[4];
}
/* Make a cell. */
+ (id)emitterCell;
/* Return the default value of the property KEY. */
+ (id)defaultValueForKey:(NSString *)key;
/* Return YES when the property KEY must be archived. */
- (BOOL)shouldArchiveValueForKey:(NSString *)key;
/* Get and set the name. */
- (NSString *)name;
- (void)setName:(NSString *)name;
/* Get and set whether the cell emits particles. */
- (BOOL)isEnabled;
- (void)setEnabled:(BOOL)flag;
/* Get and set the number of particles each second. */
- (float)birthRate;
- (void)setBirthRate:(float)rate;
/* Get and set the life of a particle, in seconds, and its range. */
- (float)lifetime;
- (void)setLifetime:(float)value;
- (float)lifetimeRange;
- (void)setLifetimeRange:(float)value;
/* Get and set the direction of emission and its ranges, in radians. */
- (CGFloat)emissionLatitude;
- (void)setEmissionLatitude:(CGFloat)value;
- (CGFloat)emissionLongitude;
- (void)setEmissionLongitude:(CGFloat)value;
- (CGFloat)emissionRange;
- (void)setEmissionRange:(CGFloat)value;
/* Get and set the speed of a particle and its range. */
- (CGFloat)velocity;
- (void)setVelocity:(CGFloat)value;
- (CGFloat)velocityRange;
- (void)setVelocityRange:(CGFloat)value;
/* Get and set the acceleration of a particle. */
- (CGFloat)xAcceleration;
- (void)setXAcceleration:(CGFloat)value;
- (CGFloat)yAcceleration;
- (void)setYAcceleration:(CGFloat)value;
- (CGFloat)zAcceleration;
- (void)setZAcceleration:(CGFloat)value;
/* Get and set the scale of a particle, its range and its speed. */
- (CGFloat)scale;
- (void)setScale:(CGFloat)value;
- (CGFloat)scaleRange;
- (void)setScaleRange:(CGFloat)value;
- (CGFloat)scaleSpeed;
- (void)setScaleSpeed:(CGFloat)value;
/* Get and set the rotation speed of a particle and its range. */
- (CGFloat)spin;
- (void)setSpin:(CGFloat)value;
- (CGFloat)spinRange;
- (void)setSpinRange:(CGFloat)value;
/* Get and set the color of a particle, its ranges and its speeds. */
- (CGColorRef)color;
- (void)setColor:(CGColorRef)color;
- (float)redRange;
- (void)setRedRange:(float)value;
- (float)greenRange;
- (void)setGreenRange:(float)value;
- (float)blueRange;
- (void)setBlueRange:(float)value;
- (float)alphaRange;
- (void)setAlphaRange:(float)value;
- (float)redSpeed;
- (void)setRedSpeed:(float)value;
- (float)greenSpeed;
- (void)setGreenSpeed:(float)value;
- (float)blueSpeed;
- (void)setBlueSpeed:(float)value;
- (float)alphaSpeed;
- (void)setAlphaSpeed:(float)value;
/* Get and set the contents of a particle and the part of it to draw. */
- (id)contents;
- (void)setContents:(id)contents;
- (CGRect)contentsRect;
- (void)setContentsRect:(CGRect)rect;
/* Get and set the filters for the particle image. */
- (NSString *)minificationFilter;
- (void)setMinificationFilter:(NSString *)filter;
- (NSString *)magnificationFilter;
- (void)setMagnificationFilter:(NSString *)filter;
- (float)minificationFilterBias;
- (void)setMinificationFilterBias:(float)bias;
/* Get and set the cells that the particles emit. */
- (NSArray *)emitterCells;
- (void)setEmitterCells:(NSArray *)cells;
/* Get and set the style dictionary. */
- (NSDictionary *)style;
- (void)setStyle:(NSDictionary *)style;
@end

#endif
