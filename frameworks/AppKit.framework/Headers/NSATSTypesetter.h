/*
 * NSATSTypesetter.h: the typesetter that uses ATSUI (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSTypesetter.h>

/* The typesetter of the text system, made with ATSUI. */
@interface NSATSTypesetter : NSTypesetter {
@private
	void *_retro_NSATSTypesetter_reserved[22];
}
+ (id)sharedTypesetter;
@end
