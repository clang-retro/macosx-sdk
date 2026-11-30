/*
 * NSAttributeDescription.h: the description of an attribute of an
 * entity (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreData/NSPropertyDescription.h>

/* The types of attribute values. */
typedef enum {
	NSUndefinedAttributeType = 0,
	NSInteger16AttributeType = 100,
	NSInteger32AttributeType = 200,
	NSInteger64AttributeType = 300,
	NSDecimalAttributeType = 400,
	NSDoubleAttributeType = 500,
	NSFloatAttributeType = 600,
	NSStringAttributeType = 700,
	NSBooleanAttributeType = 800,
	NSDateAttributeType = 900,
	NSBinaryDataAttributeType = 1000,
	NSTransformableAttributeType = 1800	/* Mac OS X 10.5 and later. */
} NSAttributeType;

@interface NSAttributeDescription : NSPropertyDescription
{
@private
	void *_retro_NSAttributeDescription_reserved[6];
}
- (NSAttributeType)attributeType;
- (void)setAttributeType:(NSAttributeType)type;
- (NSString *)attributeValueClassName;
- (id)defaultValue;
- (void)setDefaultValue:(id)value;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSString *)valueTransformerName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setValueTransformerName:(NSString *)string AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
