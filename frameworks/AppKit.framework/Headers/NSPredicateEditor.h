/*
 * NSPredicateEditor.h: a rule editor that edits a predicate (10.5 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSRuleEditor.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSArray;

/* A rule editor whose rows come from row templates. */
@interface NSPredicateEditor : NSRuleEditor {
@private
	void *_retro_NSPredicateEditor_reserved[9];
}
- (void)setRowTemplates:(NSArray *)rowTemplates;
- (NSArray *)rowTemplates;
@end
#endif
