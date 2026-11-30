/*
 * QTCompressionOptions.h: the compression settings of a capture file output (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The size of the instance variables of the classes here was not
 * measured on a real system: do not make subclasses. */
@interface QTCompressionOptions : NSObject <NSCoding, NSCopying> {
@private
	void *_retro_QTCompressionOptions_reserved[1];
}
+ (NSArray *)compressionOptionsIdentifiersForMediaType:(NSString *)mediaType;
+ (id)compressionOptionsWithIdentifier:(NSString *)identifier;
- (NSString *)mediaType;
- (NSString *)localizedDisplayName;
- (NSString *)localizedCompressionOptionsSummary;
- (BOOL)isEqualToCompressionOptions:(QTCompressionOptions *)compressionOptions;
@end

#endif
