/*
 * QTDataReference.h: QuickTime data references: the place of the data
 * of a movie (a file, a URL, a handle, a resource or memory).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QuickTime/QuickTime.h>
#import <QTKit/QTKitDefines.h>

/* The values of -dataRefType. */
QTKIT_EXTERN NSString *const QTDataReferenceTypeFile;
QTKIT_EXTERN NSString *const QTDataReferenceTypeHandle;
QTKIT_EXTERN NSString *const QTDataReferenceTypePointer;
QTKIT_EXTERN NSString *const QTDataReferenceTypeResource;
QTKIT_EXTERN NSString *const QTDataReferenceTypeURL;

/* A data reference. The size of the instance variables was not
 * measured on a real system: do not make subclasses. */
@interface QTDataReference : NSObject <NSCoding> {
@private
	void *_retro_QTDataReference_reserved[4];
}
+ (id)dataReferenceWithDataRef:(Handle)dataRef type:(NSString *)type;
+ (id)dataReferenceWithDataRefData:(NSData *)dataRefData type:(NSString *)type;
+ (id)dataReferenceWithReferenceToFile:(NSString *)fileName;
+ (id)dataReferenceWithReferenceToURL:(NSURL *)url;
+ (id)dataReferenceWithReferenceToData:(NSData *)data;
+ (id)dataReferenceWithReferenceToData:(NSData *)data name:(NSString *)name MIMEType:(NSString *)MIMEType;
- (id)initWithDataRef:(Handle)dataRef type:(NSString *)type;
- (id)initWithDataRefData:(NSData *)dataRefData type:(NSString *)type;
- (id)initWithReferenceToFile:(NSString *)fileName;
- (id)initWithReferenceToURL:(NSURL *)url;
- (id)initWithReferenceToData:(NSData *)data;
- (id)initWithReferenceToData:(NSData *)data name:(NSString *)name MIMEType:(NSString *)MIMEType;
- (Handle)dataRef;
- (NSString *)dataRefType;
- (NSData *)dataRefData;
- (NSString *)referenceFile;
- (NSURL *)referenceURL;
- (NSData *)referenceData;
- (NSString *)name;
- (NSString *)MIMEType;
- (void)setDataRef:(Handle)dataRef;
- (void)setDataRefType:(NSString *)type;
@end
