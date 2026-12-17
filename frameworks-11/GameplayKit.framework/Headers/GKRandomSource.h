/*
 * GKRandomSource.h: sources of random numbers with a known algorithm
 * and seed.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameplayKit documentation.
 */
#import <GameplayKit/GameplayKitBase.h>

/* An object that gives random numbers. */
@protocol GKRandom
- (NSInteger)nextInt;
- (NSUInteger)nextIntWithUpperBound:(NSUInteger)upperBound;
- (float)nextUniform;
- (BOOL)nextBool;
@end

/* The base class of the random sources. */
@interface GKRandomSource : NSObject <GKRandom, NSSecureCoding, NSCopying>
- (instancetype)init;
- (instancetype)initWithCoder:(NSCoder *)aDecoder;
+ (GKRandomSource *)sharedRandom;
- (NSArray *)arrayByShufflingObjectsInArray:(NSArray *)array;
@end

/* A source that uses the ARC4 algorithm. */
@interface GKARC4RandomSource : GKRandomSource
@property (nonatomic, copy) NSData *seed;
- (instancetype)init;
- (instancetype)initWithSeed:(NSData *)seed;
- (void)dropValuesWithCount:(NSUInteger)count;
@end

/* A fast source that uses a linear congruential generator. */
@interface GKLinearCongruentialRandomSource : GKRandomSource
@property (nonatomic, assign) uint64_t seed;
- (instancetype)init;
- (instancetype)initWithSeed:(uint64_t)seed;
@end

/* A source that uses the Mersenne Twister algorithm. */
@interface GKMersenneTwisterRandomSource : GKRandomSource
@property (nonatomic, assign) uint64_t seed;
- (instancetype)init;
- (instancetype)initWithSeed:(uint64_t)seed;
@end
