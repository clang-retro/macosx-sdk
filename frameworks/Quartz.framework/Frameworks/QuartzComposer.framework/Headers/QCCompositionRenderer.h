/*
 * QCCompositionRenderer.h: the keys of compositions and ports, and the protocol of the objects that render compositions.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quartz Composer documentation.
 */
#import <Foundation/Foundation.h>

/* The keys of the attributes of a composition. */
extern NSString * const QCCompositionAttributeNameKey;
extern NSString * const QCCompositionAttributeDescriptionKey;
extern NSString * const QCCompositionAttributeCopyrightKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern NSString * const QCCompositionAttributeBuiltInKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionAttributeIsTimeDependentKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionAttributeHasConsumersKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCCompositionAttributeCategoryKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The keys of the attributes of a port. */
extern NSString * const QCPortAttributeTypeKey;
extern NSString * const QCPortAttributeNameKey;
extern NSString * const QCPortAttributeMinimumValueKey;
extern NSString * const QCPortAttributeMaximumValueKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern NSString * const QCPortAttributeDefaultValueKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCPortAttributeMenuItemsKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The types of ports. */
extern NSString * const QCPortTypeBoolean;
extern NSString * const QCPortTypeIndex;
extern NSString * const QCPortTypeNumber;
extern NSString * const QCPortTypeString;
extern NSString * const QCPortTypeColor;
extern NSString * const QCPortTypeImage;
extern NSString * const QCPortTypeStructure;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The methods of QCRenderer, QCView and the other renderers (Mac OS X
   10.5 and later). */
@protocol QCCompositionRenderer
- (NSDictionary *)attributes;
- (NSArray *)inputKeys;
- (NSArray *)outputKeys;
- (BOOL)setValue:(id)value forInputKey:(NSString *)key;
- (id)valueForInputKey:(NSString *)key;
- (id)valueForOutputKey:(NSString *)key;
- (id)valueForOutputKey:(NSString *)key ofType:(NSString *)type;
- (id)propertyListFromInputValues;
- (void)setInputValuesWithPropertyList:(id)plist;
- (NSMutableDictionary *)userInfo;
@end
#endif
