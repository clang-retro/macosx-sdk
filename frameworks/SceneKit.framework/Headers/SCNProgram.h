/*
 * SCNProgram.h: a program of OpenGL shaders for a material.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <SceneKit/SceneKitTypes.h>

@protocol SCNProgramDelegate;

/* The key of the mapping channel of a texture coordinate source. */
SCN_EXTERN NSString *const SCNProgramMappingChannelKey;

/* A pair of GLSL shaders that replace the drawing of a material. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNProgram : NSObject <NSCopying>

+ (id)program;

@property(nonatomic, copy) NSString *vertexShader;
@property(nonatomic, copy) NSString *fragmentShader;
@property(nonatomic, assign) id <SCNProgramDelegate> delegate;

- (void)setSemantic:(NSString *)semantic forSymbol:(NSString *)symbol options:(NSDictionary *)options;
- (NSString *)semanticForSymbol:(NSString *)symbol;

@end

/* The delegate of a program. */
@protocol SCNProgramDelegate <NSObject>
@optional
- (BOOL)program:(SCNProgram *)program bindValueForSymbol:(NSString *)symbol atLocation:(unsigned int)location programID:(unsigned int)programID renderer:(id)renderer;
- (void)program:(SCNProgram *)program unbindValueForSymbol:(NSString *)symbol atLocation:(unsigned int)location programID:(unsigned int)programID renderer:(id)renderer;
- (void)program:(SCNProgram *)program handleError:(NSError *)error;
- (BOOL)programIsOpaque:(SCNProgram *)program;
@end
