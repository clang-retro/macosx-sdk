/*
 * MDLMaterial.h: the materials of meshes and their properties.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Model I/O documentation.
 */
#import <ModelIO/MDLTypes.h>
#import <CoreGraphics/CoreGraphics.h>

@class MDLTexture;

/* The use of a material property. */
enum {
	MDLMaterialSemanticBaseColor = 0,
	MDLMaterialSemanticSubsurface,
	MDLMaterialSemanticMetallic,
	MDLMaterialSemanticSpecular,
	MDLMaterialSemanticSpecularExponent,
	MDLMaterialSemanticSpecularTint,
	MDLMaterialSemanticRoughness,
	MDLMaterialSemanticAnisotropic,
	MDLMaterialSemanticAnisotropicRotation,
	MDLMaterialSemanticSheen,
	MDLMaterialSemanticSheenTint,
	MDLMaterialSemanticClearcoat,
	MDLMaterialSemanticClearcoatGloss,
	MDLMaterialSemanticEmission,
	MDLMaterialSemanticBump,
	MDLMaterialSemanticOpacity,
	MDLMaterialSemanticInterfaceIndexOfRefraction,
	MDLMaterialSemanticMaterialIndexOfRefraction,
	MDLMaterialSemanticObjectSpaceNormal,
	MDLMaterialSemanticTangentSpaceNormal,
	MDLMaterialSemanticDisplacement,
	MDLMaterialSemanticDisplacementScale,
	MDLMaterialSemanticAmbientOcclusion,
	MDLMaterialSemanticAmbientOcclusionScale,
	MDLMaterialSemanticNone = 0x8000,
	MDLMaterialSemanticUserDefined = 0x8001
};
typedef NSUInteger MDLMaterialSemantic;

/* The type of the value of a material property. */
enum {
	MDLMaterialPropertyTypeNone = 0,
	MDLMaterialPropertyTypeString,
	MDLMaterialPropertyTypeURL,
	MDLMaterialPropertyTypeTexture,
	MDLMaterialPropertyTypeColor,
	MDLMaterialPropertyTypeFloat,
	MDLMaterialPropertyTypeFloat2,
	MDLMaterialPropertyTypeFloat3,
	MDLMaterialPropertyTypeFloat4,
	MDLMaterialPropertyTypeMatrix44,
	MDLMaterialPropertyTypeBuffer
};
typedef NSUInteger MDLMaterialPropertyType;

/* One property of a material: a value with a name and a semantic. */
@interface MDLMaterialProperty : NSObject <MDLNamed, NSCopying>
- (instancetype)initWithName:(NSString *)name semantic:(MDLMaterialSemantic)semantic;
- (instancetype)initWithName:(NSString *)name semantic:(MDLMaterialSemantic)semantic
		float:(float)value;
- (instancetype)initWithName:(NSString *)name semantic:(MDLMaterialSemantic)semantic
		float3:(vector_float3)value;
- (instancetype)initWithName:(NSString *)name semantic:(MDLMaterialSemantic)semantic
		color:(CGColorRef)color;
- (instancetype)initWithName:(NSString *)name semantic:(MDLMaterialSemantic)semantic
		URL:(NSURL *)URL;
- (instancetype)initWithName:(NSString *)name semantic:(MDLMaterialSemantic)semantic
		string:(NSString *)string;
- (void)setProperties:(MDLMaterialProperty *)property;
@property (nonatomic, assign) MDLMaterialSemantic semantic;
@property (nonatomic, assign) MDLMaterialPropertyType type;
@property (nonatomic, copy) NSString *name;
@property (nonatomic, copy) NSString *stringValue;
@property (nonatomic, copy) NSURL *URLValue;
@property (nonatomic, retain) MDLTexture *textureSamplerValue;
@property (nonatomic) CGColorRef color;
@property (nonatomic, assign) float floatValue;
@property (nonatomic, assign) vector_float2 float2Value;
@property (nonatomic, assign) vector_float3 float3Value;
@property (nonatomic, assign) vector_float4 float4Value;
@property (nonatomic, assign) matrix_float4x4 matrix4x4;
@property (nonatomic, assign) float luminance;
@end

/* The function that tells how light scatters from a surface. */
@interface MDLScatteringFunction : NSObject <MDLNamed>
@property (nonatomic, copy) NSString *name;
@property (nonatomic, readonly, retain) MDLMaterialProperty *baseColor;
@property (nonatomic, readonly, retain) MDLMaterialProperty *emission;
@property (nonatomic, readonly, retain) MDLMaterialProperty *specular;
@property (nonatomic, readonly, retain) MDLMaterialProperty *materialIndexOfRefraction;
@property (nonatomic, readonly, retain) MDLMaterialProperty *interfaceIndexOfRefraction;
@property (nonatomic, readonly, retain) MDLMaterialProperty *normal;
@property (nonatomic, readonly, retain) MDLMaterialProperty *ambientOcclusion;
@property (nonatomic, readonly, retain) MDLMaterialProperty *ambientOcclusionScale;
@end

/* The scattering function of physically based rendering. */
@interface MDLPhysicallyPlausibleScatteringFunction : MDLScatteringFunction
@property (nonatomic, readonly) NSInteger version;
@property (nonatomic, readonly, retain) MDLMaterialProperty *subsurface;
@property (nonatomic, readonly, retain) MDLMaterialProperty *metallic;
@property (nonatomic, readonly, retain) MDLMaterialProperty *specularAmount;
@property (nonatomic, readonly, retain) MDLMaterialProperty *specularTint;
@property (nonatomic, readonly, retain) MDLMaterialProperty *roughness;
@property (nonatomic, readonly, retain) MDLMaterialProperty *anisotropic;
@property (nonatomic, readonly, retain) MDLMaterialProperty *anisotropicRotation;
@property (nonatomic, readonly, retain) MDLMaterialProperty *sheen;
@property (nonatomic, readonly, retain) MDLMaterialProperty *sheenTint;
@property (nonatomic, readonly, retain) MDLMaterialProperty *clearcoat;
@property (nonatomic, readonly, retain) MDLMaterialProperty *clearcoatGloss;
@end

/* A set of material properties and a scattering function. */
@interface MDLMaterial : NSObject <MDLNamed, NSFastEnumeration>
- (instancetype)initWithName:(NSString *)name scatteringFunction:(MDLScatteringFunction *)scatteringFunction;
- (void)setProperty:(MDLMaterialProperty *)property;
- (void)removeProperty:(MDLMaterialProperty *)property;
- (MDLMaterialProperty *)propertyNamed:(NSString *)name;
- (MDLMaterialProperty *)propertyWithSemantic:(MDLMaterialSemantic)semantic;
- (NSArray *)propertiesWithSemantic:(MDLMaterialSemantic)semantic;
- (void)removeAllProperties;
- (MDLMaterialProperty *)objectAtIndexedSubscript:(NSUInteger)idx;
- (MDLMaterialProperty *)objectForKeyedSubscript:(NSString *)name;
@property (nonatomic, readonly, retain) MDLScatteringFunction *scatteringFunction;
@property (nonatomic, copy) NSString *name;
@property (nonatomic, retain) MDLMaterial *baseMaterial;
@property (nonatomic, readonly) NSUInteger count;
@end
