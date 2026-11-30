/*
 * QTCompressionOptions.h: the compression settings of a capture file output (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The reserved words of the classes here give the instance sizes of
 * the classes on Mac OS X 10.5 (measured). */
@interface QTCompressionOptions : NSObject <NSCoding, NSCopying> {
@private
	void *_retro_QTCompressionOptions_reserved[2];
}
+ (NSArray *)compressionOptionsIdentifiersForMediaType:(NSString *)mediaType;
+ (id)compressionOptionsWithIdentifier:(NSString *)identifier;
- (NSString *)mediaType;
- (NSString *)localizedDisplayName;
- (NSString *)localizedCompressionOptionsSummary;
- (BOOL)isEqualToCompressionOptions:(QTCompressionOptions *)compressionOptions;
@end

#endif
