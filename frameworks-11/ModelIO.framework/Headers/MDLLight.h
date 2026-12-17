/*
 * MDLLight.h: the lights of a scene.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Model I/O documentation.
 */
#import <ModelIO/MDLObject.h>
#import <CoreGraphics/CoreGraphics.h>

/* The kind of a light. */
enum {
	MDLLightTypeUnknown = 0,
	MDLLightTypeAmbient,
	MDLLightTypeDirectional,
	MDLLightTypeSpot,
	MDLLightTypePoint,
	MDLLightTypeLinear,
	MDLLightTypeDiscArea,
	MDLLightTypeRectangularArea,
	MDLLightTypeSuperElliptical,
	MDLLightTypePhotometric,
	MDLLightTypeProbe,
	MDLLightTypeEnvironment
};
typedef NSUInteger MDLLightType;

@interface MDLLight : MDLObject
- (vector_float3)irradianceAtPoint:(vector_float3)point;
@property (nonatomic) MDLLightType lightType;
@property (nonatomic, copy) NSString *colorSpace;
@end

/* A light with physical values: color, lumens and the cone of a spot. */
@interface MDLPhysicallyPlausibleLight : MDLLight
- (void)setColorByTemperature:(float)temperature;
@property (nonatomic) CGColorRef color;
@property (nonatomic) float lumens;
@property (nonatomic) float innerConeAngle;
@property (nonatomic) float outerConeAngle;
@property (nonatomic) float attenuationStartDistance;
@property (nonatomic) float attenuationEndDistance;
@end

/* A light with an area. */
@interface MDLAreaLight : MDLPhysicallyPlausibleLight
@property (nonatomic) float areaRadius;
@property (nonatomic) vector_float2 superEllipticPower;
@property (nonatomic) float aspect;
@end
