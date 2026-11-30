/*
 * DRMSFFormatter.h: a formatter that shows DRMSF values as text.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#import <Foundation/Foundation.h>

/* An MSF formatter. The format has the same codes as -[DRMSF descriptionWithFormat:]. */
@interface DRMSFFormatter : NSFormatter {
	void *_retro_DRMSFFormatter_reserved[1];
}
- (id)initWithFormat:(NSString *)format;
- (NSString *)format;
- (void)setFormat:(NSString *)format;
@end
