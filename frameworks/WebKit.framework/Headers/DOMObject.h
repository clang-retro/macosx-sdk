/*
 * DOMObject.h: the base class of the objects of the Document Object
 * Model (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <WebKit/WebScriptObject.h>

@class DOMStyleSheet;

/* Use DOMObject only as a superclass in declarations. A program does not
   make DOM objects with alloc and init. */
@interface DOMObject : WebScriptObject <NSCopying>
{
@private
	void *_internal;
}
@end

/* The style sheet of a link or style element. */
@interface DOMObject (DOMLinkStyle)
- (DOMStyleSheet *)sheet;
@end
