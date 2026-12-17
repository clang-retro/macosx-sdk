/*
 * SKTextureAtlas.h: a set of textures that share one image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#import <SpriteKit/SKTexture.h>

@interface SKTextureAtlas : NSObject <NSSecureCoding>
+ (instancetype)atlasNamed:(NSString *)name;
+ (instancetype)atlasWithDictionary:(NSDictionary *)properties;
- (SKTexture *)textureNamed:(NSString *)name;
+ (void)preloadTextureAtlases:(NSArray *)textureAtlases withCompletionHandler:(void (^)(void))completionHandler;
- (void)preloadWithCompletionHandler:(void (^)(void))completionHandler;
@property (nonatomic, readonly) NSArray *textureNames;
@end
