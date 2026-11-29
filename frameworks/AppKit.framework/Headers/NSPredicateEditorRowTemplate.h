/*
 * NSPredicateEditorRowTemplate.h: a template of the rows of a predicate
 * editor (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSComparisonPredicate.h>
#import <AppKit/AppKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSArray, NSEntityDescription, NSPredicate;

/* A template that makes the views and the predicate of a row. */
@interface NSPredicateEditorRowTemplate : NSObject <NSCoding, NSCopying> {
@private
	void *_retro_NSPredicateEditorRowTemplate_reserved[8];
}
- (double)matchForPredicate:(NSPredicate *)predicate;
- (NSArray *)templateViews;
- (void)setPredicate:(NSPredicate *)predicate;
- (NSPredicate *)predicateWithSubpredicates:(NSArray *)subpredicates;
- (NSArray *)displayableSubpredicatesOfPredicate:(NSPredicate *)predicate;
- (id)initWithLeftExpressions:(NSArray *)leftExpressions rightExpressions:(NSArray *)rightExpressions modifier:(NSComparisonPredicateModifier)modifier operators:(NSArray *)operators options:(NSUInteger)options;
- (id)initWithLeftExpressions:(NSArray *)leftExpressions rightExpressionAttributeType:(NSUInteger)attributeType modifier:(NSComparisonPredicateModifier)modifier operators:(NSArray *)operators options:(NSUInteger)options;
- (id)initWithCompoundTypes:(NSArray *)compoundTypes;
- (NSArray *)leftExpressions;
- (NSArray *)rightExpressions;
- (NSUInteger)rightExpressionAttributeType;
- (NSComparisonPredicateModifier)modifier;
- (NSArray *)operators;
- (NSUInteger)options;
- (NSArray *)compoundTypes;
+ (NSArray *)templatesWithAttributeKeyPaths:(NSArray *)keyPaths inEntityDescription:(NSEntityDescription *)entityDescription;
@end
#endif
