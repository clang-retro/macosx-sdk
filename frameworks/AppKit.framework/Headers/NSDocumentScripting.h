/*
 * NSDocumentScripting.h: the scripting methods of NSDocument.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSDocument.h>

@class NSCloseCommand, NSScriptCommand, NSScriptObjectSpecifier, NSString;

/* The name and the save, close and print commands of a document. */
@interface NSDocument (NSScripting)
- (NSString *)lastComponentOfFileName;
- (void)setLastComponentOfFileName:(NSString *)str;
- (id)handleSaveScriptCommand:(NSScriptCommand *)command;
- (id)handleCloseScriptCommand:(NSCloseCommand *)command;
- (id)handlePrintScriptCommand:(NSScriptCommand *)command;
- (NSScriptObjectSpecifier *)objectSpecifier;
@end
