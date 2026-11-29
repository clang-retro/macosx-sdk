/*
 * NSSpellProtocol.h: the protocols that the spelling panel uses.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>

/* An object that can replace a misspelled word with a correction. */
@protocol NSChangeSpelling
- (void)changeSpelling:(id)sender;
@end

/* An object that can ignore a misspelled word. */
@protocol NSIgnoreMisspelledWords
- (void)ignoreSpelling:(id)sender;
@end
