/*
 * NSArchiver.h: sequential archives of objects.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSCoder.h>

@class NSString, NSData, NSMutableData, NSMutableDictionary, NSMutableArray;

/* Writes a graph of objects to an archive in sequence. */
@interface NSArchiver : NSCoder {
@private
	void *_retro_reserved[7];
}
- (id)initForWritingWithMutableData:(NSMutableData *)mdata;
- (NSMutableData *)archiverData;
- (void)encodeRootObject:(id)rootObject;
- (void)encodeConditionalObject:(id)object;
+ (NSData *)archivedDataWithRootObject:(id)rootObject;
+ (BOOL)archiveRootObject:(id)rootObject toFile:(NSString *)path;
- (void)encodeClassName:(NSString *)trueName intoClassName:(NSString *)inArchiveName;
- (NSString *)classNameEncodedForTrueClassName:(NSString *)trueName;
- (void)replaceObject:(id)object withObject:(id)newObject;
@end

/* Reads a graph of objects from an archive that NSArchiver wrote. */
@interface NSUnarchiver : NSCoder {
@private
	void *_retro_reserved[12];
}
- (id)initForReadingWithData:(NSData *)data;
- (void)setObjectZone:(NSZone *)zone;
- (NSZone *)objectZone;
- (BOOL)isAtEnd;
- (unsigned)systemVersion;
+ (id)unarchiveObjectWithData:(NSData *)data;
+ (id)unarchiveObjectWithFile:(NSString *)path;
+ (void)decodeClassName:(NSString *)inArchiveName asClassName:(NSString *)trueName;
- (void)decodeClassName:(NSString *)inArchiveName asClassName:(NSString *)trueName;
+ (NSString *)classNameDecodedForArchiveClassName:(NSString *)inArchiveName;
- (NSString *)classNameDecodedForArchiveClassName:(NSString *)inArchiveName;
- (void)replaceObject:(id)object withObject:(id)newObject;
@end

@interface NSObject (NSArchiverCallback)
- (Class)classForArchiver;
- (id)replacementObjectForArchiver:(NSArchiver *)archiver;
@end

FOUNDATION_EXPORT NSString * const NSInconsistentArchiveException;
