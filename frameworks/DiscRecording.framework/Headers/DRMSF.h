/*
 * DRMSF.h: a time or a length on a CD in minutes, seconds and frames
 * (75 frames are one second).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#import <Foundation/Foundation.h>

/* An MSF value. It is a kind of NSNumber with the number of frames. */
@interface DRMSF : NSNumber {
	void *_retro_DRMSF_reserved[1];
}
+ (DRMSF *)msf;
+ (DRMSF *)msfWithFrames:(UInt32)frames;
+ (DRMSF *)msfWithString:(NSString *)string;
- (id)initWithFrames:(UInt32)frames;
- (id)initWithString:(NSString *)string;
- (UInt32)minutes;
- (UInt32)seconds;
- (UInt32)frames;
- (UInt32)sectors;
- (DRMSF *)msfByAddingMSF:(DRMSF *)msf;
- (DRMSF *)msfBySubtractingMSF:(DRMSF *)msf;
- (NSString *)descriptionWithFormat:(NSString *)format;
- (BOOL)isEqualToMSF:(DRMSF *)otherDRMSF;
@end
