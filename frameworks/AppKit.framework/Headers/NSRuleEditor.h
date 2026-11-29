/*
 * NSRuleEditor.h: a view that edits a list of rules, such as the
 * criteria of a search (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSControl.h>
#import <ApplicationServices/ApplicationServices.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSArray, NSDictionary, NSIndexSet, NSPredicate, NSString;

/* The nesting modes of the rows. */
enum {
	NSRuleEditorNestingModeSingle,
	NSRuleEditorNestingModeList,
	NSRuleEditorNestingModeCompound,
	NSRuleEditorNestingModeSimple
};
typedef NSUInteger NSRuleEditorNestingMode;

/* The kinds of the rows. */
enum {
	NSRuleEditorRowTypeSimple,
	NSRuleEditorRowTypeCompound
};
typedef NSUInteger NSRuleEditorRowType;

/* The keys of the predicate parts of a criterion. */
APPKIT_EXTERN NSString * const NSRuleEditorPredicateLeftExpression;
APPKIT_EXTERN NSString * const NSRuleEditorPredicateRightExpression;
APPKIT_EXTERN NSString * const NSRuleEditorPredicateComparisonModifier;
APPKIT_EXTERN NSString * const NSRuleEditorPredicateOptions;
APPKIT_EXTERN NSString * const NSRuleEditorPredicateOperatorType;
APPKIT_EXTERN NSString * const NSRuleEditorPredicateCustomSelector;
APPKIT_EXTERN NSString * const NSRuleEditorPredicateCompoundType;

/* Posted when the rows change. */
APPKIT_EXTERN NSString * const NSRuleEditorRowsDidChangeNotification;

/* A list of rows. Each row is a list of criteria from the delegate. */
@interface NSRuleEditor : NSControl {
@private
	void *_retro_NSRuleEditor_reserved[28];
}
- (void)setDelegate:(id)delegate;
- (id)delegate;
- (void)setFormattingStringsFilename:(NSString *)stringsFilename;
- (NSString *)formattingStringsFilename;
- (void)setFormattingDictionary:(NSDictionary *)dictionary;
- (NSDictionary *)formattingDictionary;
- (void)reloadCriteria;
- (void)setNestingMode:(NSRuleEditorNestingMode)mode;
- (NSRuleEditorNestingMode)nestingMode;
- (void)setRowHeight:(CGFloat)height;
- (CGFloat)rowHeight;
- (void)setEditable:(BOOL)editable;
- (BOOL)isEditable;
- (void)setCanRemoveAllRows:(BOOL)val;
- (BOOL)canRemoveAllRows;
- (NSPredicate *)predicate;
- (void)reloadPredicate;
- (NSPredicate *)predicateForRow:(NSInteger)row;
- (NSInteger)numberOfRows;
- (NSIndexSet *)subrowIndexesForRow:(NSInteger)rowIndex;
- (NSArray *)criteriaForRow:(NSInteger)row;
- (NSArray *)displayValuesForRow:(NSInteger)row;
- (NSInteger)rowForDisplayValue:(id)displayValue;
- (NSRuleEditorRowType)rowTypeForRow:(NSInteger)rowIndex;
- (NSInteger)parentRowForRow:(NSInteger)rowIndex;
- (void)addRow:(id)sender;
- (void)insertRowAtIndex:(NSInteger)rowIndex withType:(NSRuleEditorRowType)rowType asSubrowOfRow:(NSInteger)parentRow animate:(BOOL)shouldAnimate;
- (void)setCriteria:(NSArray *)criteria andDisplayValues:(NSArray *)values forRowAtIndex:(NSInteger)rowIndex;
- (void)removeRowAtIndex:(NSInteger)rowIndex;
- (void)removeRowsAtIndexes:(NSIndexSet *)rowIndexes includeSubrows:(BOOL)includeSubrows;
- (NSIndexSet *)selectedRowIndexes;
- (void)selectRowIndexes:(NSIndexSet *)indexes byExtendingSelection:(BOOL)extend;
- (void)setRowClass:(Class)rowClass;
- (Class)rowClass;
- (void)setRowTypeKeyPath:(NSString *)keyPath;
- (NSString *)rowTypeKeyPath;
- (void)setSubrowsKeyPath:(NSString *)keyPath;
- (NSString *)subrowsKeyPath;
- (void)setCriteriaKeyPath:(NSString *)keyPath;
- (NSString *)criteriaKeyPath;
- (void)setDisplayValuesKeyPath:(NSString *)keyPath;
- (NSString *)displayValuesKeyPath;
@end

/* The methods of the delegate of a rule editor. */
@interface NSObject (NSRuleEditorDelegateMethods)
- (NSInteger)ruleEditor:(NSRuleEditor *)editor numberOfChildrenForCriterion:(id)criterion withRowType:(NSRuleEditorRowType)rowType;
- (id)ruleEditor:(NSRuleEditor *)editor child:(NSInteger)index forCriterion:(id)criterion withRowType:(NSRuleEditorRowType)rowType;
- (id)ruleEditor:(NSRuleEditor *)editor displayValueForCriterion:(id)criterion inRow:(NSInteger)row;
- (NSDictionary *)ruleEditor:(NSRuleEditor *)editor predicatePartsForCriterion:(id)criterion withDisplayValue:(id)value inRow:(NSInteger)row;
- (void)ruleEditorRowsDidChange:(NSNotification *)notification;
@end
#endif
