/*
 * GKRandomDistribution.h: random numbers in a range, with a uniform,
 * Gaussian or shuffled distribution.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameplayKit documentation.
 */
#import <GameplayKit/GKRandomSource.h>

/* A uniform distribution from lowestValue to highestValue. */
@interface GKRandomDistribution : NSObject <GKRandom>
@property (nonatomic, assign, readonly) NSInteger lowestValue;
@property (nonatomic, assign, readonly) NSInteger highestValue;
@property (nonatomic, assign, readonly) NSUInteger numberOfPossibleOutcomes;
- (instancetype)initWithRandomSource:(id <GKRandom>)source lowestValue:(NSInteger)lowestInclusive
		highestValue:(NSInteger)highestInclusive;
+ (instancetype)distributionWithLowestValue:(NSInteger)lowestInclusive
		highestValue:(NSInteger)highestInclusive;
+ (instancetype)distributionForDieWithSideCount:(NSInteger)sideCount;
+ (instancetype)d6;
+ (instancetype)d20;
@end

/* A Gaussian distribution, from mean - 3 deviations to mean + 3. */
@interface GKGaussianDistribution : GKRandomDistribution
@property (nonatomic, assign, readonly) float mean;
@property (nonatomic, assign, readonly) float deviation;
- (instancetype)initWithRandomSource:(id <GKRandom>)source mean:(float)mean deviation:(float)deviation;
@end

/* A distribution that does not repeat a value until it gave all the
 * values. */
@interface GKShuffledDistribution : GKRandomDistribution
@end
