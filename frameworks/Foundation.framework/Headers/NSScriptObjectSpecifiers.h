/*
 * NSScriptObjectSpecifiers.h: the object specifiers of scripting.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSAppleEventDescriptor, NSArray, NSScriptClassDescription,
	NSScriptWhoseTest, NSString;

/* The error codes of the evaluation of an object specifier. */
enum {
	NSNoSpecifierError = 0,
	NSNoTopLevelContainersSpecifierError,
	NSContainerSpecifierError,
	NSUnknownKeySpecifierError,
	NSInvalidIndexSpecifierError,
	NSInternalSpecifierError,
	NSOperationNotSupportedForKeySpecifierError
};

/* The positions of an insertion. */
typedef enum {
	NSPositionAfter,
	NSPositionBefore,
	NSPositionBeginning,
	NSPositionEnd,
	NSPositionReplace
} NSInsertionPosition;

/* The positions of a relative specifier. */
typedef enum {
	NSRelativeAfter = 0,
	NSRelativeBefore
} NSRelativePosition;

/* The parts of a whose specifier. */
typedef enum {
	NSIndexSubelement = 0,
	NSEverySubelement = 1,
	NSMiddleSubelement = 2,
	NSRandomSubelement = 3,
	NSNoSubelement = 4
} NSWhoseSubelementIdentifier;

/* A reference to one or more objects of a container. */
@interface NSScriptObjectSpecifier : NSObject <NSCoding> {
@private
	void *_retro_NSScriptObjectSpecifier_reserved[7];
}
+ (NSScriptObjectSpecifier *)objectSpecifierWithDescriptor:(NSAppleEventDescriptor *)descriptor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)initWithContainerSpecifier:(NSScriptObjectSpecifier *)container key:(NSString *)property;
- (id)initWithContainerClassDescription:(NSScriptClassDescription *)classDesc containerSpecifier:(NSScriptObjectSpecifier *)container key:(NSString *)property;
- (NSScriptObjectSpecifier *)childSpecifier;
- (void)setChildSpecifier:(NSScriptObjectSpecifier *)child;
- (NSScriptObjectSpecifier *)containerSpecifier;
- (void)setContainerSpecifier:(NSScriptObjectSpecifier *)subRef;
- (BOOL)containerIsObjectBeingTested;
- (void)setContainerIsObjectBeingTested:(BOOL)flag;
- (BOOL)containerIsRangeContainerObject;
- (void)setContainerIsRangeContainerObject:(BOOL)flag;
- (NSString *)key;
- (void)setKey:(NSString *)key;
- (NSScriptClassDescription *)containerClassDescription;
- (void)setContainerClassDescription:(NSScriptClassDescription *)classDesc;
- (NSScriptClassDescription *)keyClassDescription;
- (NSInteger *)indicesOfObjectsByEvaluatingWithContainer:(id)container count:(NSInteger *)numRefs;
- (id)objectsByEvaluatingWithContainers:(id)containers;
- (id)objectsByEvaluatingSpecifier;
- (NSInteger)evaluationErrorNumber;
- (NSScriptObjectSpecifier *)evaluationErrorSpecifier;
- (NSAppleEventDescriptor *)descriptor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)setEvaluationErrorNumber:(NSInteger)error;
#endif
@end

/* The specifier methods of each object. */
@interface NSObject (NSScriptObjectSpecifiers)
- (NSScriptObjectSpecifier *)objectSpecifier;
- (NSArray *)indicesOfObjectsByEvaluatingObjectSpecifier:(NSScriptObjectSpecifier *)specifier;
@end

/* An object at an index. */
@interface NSIndexSpecifier : NSScriptObjectSpecifier {
@private
	NSInteger _retro_index;
}
- (id)initWithContainerClassDescription:(NSScriptClassDescription *)classDesc containerSpecifier:(NSScriptObjectSpecifier *)container key:(NSString *)property index:(NSInteger)index;
- (NSInteger)index;
- (void)setIndex:(NSInteger)index;
@end

/* The middle object. */
@interface NSMiddleSpecifier : NSScriptObjectSpecifier
@end

/* An object of a name. */
@interface NSNameSpecifier : NSScriptObjectSpecifier {
@private
	NSString *_retro_name;
}
- (id)initWithContainerClassDescription:(NSScriptClassDescription *)classDesc containerSpecifier:(NSScriptObjectSpecifier *)container key:(NSString *)property name:(NSString *)name;
- (NSString *)name;
- (void)setName:(NSString *)name;
@end

/* An insertion position relative to an object. */
@interface NSPositionalSpecifier : NSObject {
@private
	void *_retro_NSPositionalSpecifier_reserved[5];
}
- (id)initWithPosition:(NSInsertionPosition)position objectSpecifier:(NSScriptObjectSpecifier *)specifier;
- (NSInsertionPosition)position AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSScriptObjectSpecifier *)objectSpecifier AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setInsertionClassDescription:(NSScriptClassDescription *)classDescription;
- (void)evaluate;
- (id)insertionContainer;
- (NSString *)insertionKey;
- (NSInteger)insertionIndex;
- (BOOL)insertionReplaces;
@end

/* A property of an object. */
@interface NSPropertySpecifier : NSScriptObjectSpecifier
@end

/* An object at a random position. */
@interface NSRandomSpecifier : NSScriptObjectSpecifier
@end

/* A range of objects. */
@interface NSRangeSpecifier : NSScriptObjectSpecifier {
@private
	NSScriptObjectSpecifier *_retro_startSpec;
	NSScriptObjectSpecifier *_retro_endSpec;
}
- (id)initWithContainerClassDescription:(NSScriptClassDescription *)classDesc containerSpecifier:(NSScriptObjectSpecifier *)container key:(NSString *)property startSpecifier:(NSScriptObjectSpecifier *)startSpec endSpecifier:(NSScriptObjectSpecifier *)endSpec;
- (NSScriptObjectSpecifier *)startSpecifier;
- (void)setStartSpecifier:(NSScriptObjectSpecifier *)startSpec;
- (NSScriptObjectSpecifier *)endSpecifier;
- (void)setEndSpecifier:(NSScriptObjectSpecifier *)endSpec;
@end

/* An object before or after another object. */
@interface NSRelativeSpecifier : NSScriptObjectSpecifier {
@private
	NSRelativePosition _retro_relativePosition;
	NSScriptObjectSpecifier *_retro_baseSpecifier;
}
- (id)initWithContainerClassDescription:(NSScriptClassDescription *)classDesc containerSpecifier:(NSScriptObjectSpecifier *)container key:(NSString *)property relativePosition:(NSRelativePosition)relPos baseSpecifier:(NSScriptObjectSpecifier *)baseSpecifier;
- (NSRelativePosition)relativePosition;
- (void)setRelativePosition:(NSRelativePosition)relPos;
- (NSScriptObjectSpecifier *)baseSpecifier;
- (void)setBaseSpecifier:(NSScriptObjectSpecifier *)baseSpecifier;
@end

/* An object of a unique identifier. */
@interface NSUniqueIDSpecifier : NSScriptObjectSpecifier {
@private
	id _retro_uniqueID;
}
- (id)initWithContainerClassDescription:(NSScriptClassDescription *)classDesc containerSpecifier:(NSScriptObjectSpecifier *)container key:(NSString *)property uniqueID:(id)uniqueID;
- (id)uniqueID;
- (void)setUniqueID:(id)uniqueID;
@end

/* The objects that pass a test. */
@interface NSWhoseSpecifier : NSScriptObjectSpecifier {
@private
	NSScriptWhoseTest *_retro_test;
	NSWhoseSubelementIdentifier _retro_startSubelementIdentifier;
	NSInteger _retro_startSubelementIndex;
	NSWhoseSubelementIdentifier _retro_endSubelementIdentifier;
	NSInteger _retro_endSubelementIndex;
}
- (id)initWithContainerClassDescription:(NSScriptClassDescription *)classDesc containerSpecifier:(NSScriptObjectSpecifier *)container key:(NSString *)property test:(NSScriptWhoseTest *)test;
- (NSScriptWhoseTest *)test;
- (void)setTest:(NSScriptWhoseTest *)test;
- (NSWhoseSubelementIdentifier)startSubelementIdentifier;
- (void)setStartSubelementIdentifier:(NSWhoseSubelementIdentifier)subelement;
- (NSInteger)startSubelementIndex;
- (void)setStartSubelementIndex:(NSInteger)index;
- (NSWhoseSubelementIdentifier)endSubelementIdentifier;
- (void)setEndSubelementIdentifier:(NSWhoseSubelementIdentifier)subelement;
- (NSInteger)endSubelementIndex;
- (void)setEndSubelementIndex:(NSInteger)index;
@end
