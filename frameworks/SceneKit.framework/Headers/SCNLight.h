/*
 * SCNLight.h: a light of a scene.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <SceneKit/SceneKitTypes.h>
#import <SceneKit/SCNAnimation.h>

/* The types of a light. */
SCN_EXTERN NSString *const SCNLightTypeAmbient;
SCN_EXTERN NSString *const SCNLightTypeOmni;
SCN_EXTERN NSString *const SCNLightTypeDirectional;
SCN_EXTERN NSString *const SCNLightTypeSpot;

/* The keys of the attributes of a light. */
SCN_EXTERN NSString *const SCNLightAttenuationStartKey;
SCN_EXTERN NSString *const SCNLightAttenuationEndKey;
SCN_EXTERN NSString *const SCNLightAttenuationFalloffExponentKey;
SCN_EXTERN NSString *const SCNLightSpotInnerAngleKey;
SCN_EXTERN NSString *const SCNLightSpotOuterAngleKey;
SCN_EXTERN NSString *const SCNLightShadowNearClippingKey;
SCN_EXTERN NSString *const SCNLightShadowFarClippingKey;

/* A light. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNLight : NSObject <SCNAnimatable, NSCopying>

+ (SCNLight *)light;

@property(nonatomic, copy) NSString *type;
@property(nonatomic, retain) id color;
@property(nonatomic, copy) NSString *name;
@property(nonatomic) BOOL castsShadow;
@property(nonatomic, retain) id shadowColor;
@property(nonatomic) CGFloat shadowRadius;

- (id)attributeForKey:(NSString *)key;
- (void)setAttribute:(id)attribute forKey:(NSString *)key;
- (id)gobo;

@end
