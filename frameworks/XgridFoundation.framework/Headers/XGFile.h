/*
 * XGFile.h: a file or an output stream of a task, and its download (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Xgrid Foundation documentation.
 */
#import <Foundation/Foundation.h>

@class XGGrid;

/* The paths of the standard output and standard error streams. */
extern NSString * const XGFileStandardOutputPath;
extern NSString * const XGFileStandardErrorPath;

/* The kinds of files. */
typedef enum {
	XGFileTypeNone = 0,
	XGFileTypeRegular,
	XGFileTypeStream
} XGFileType;

@interface XGFile : NSObject
{
@private
	id _fileInternal;
}
- (XGGrid *)grid;
- (NSString *)jobIdentifier;
- (NSString *)taskIdentifier;
- (NSString *)path;
- (XGFileType)type;
@end

@interface XGFileDownload : NSObject
{
@private
	id _fileDownloadInternal;
}
- (id)initWithFile:(XGFile *)file delegate:(id)delegate;
- (XGFile *)file;
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (void)cancel;
- (void)setDestination:(NSString *)path allowOverwrite:(BOOL)allowOverwrite;
@end

/* The methods of the delegate of a file download. */
@interface NSObject (XGFileDownloadDelegate)
- (void)fileDownloadDidBegin:(XGFileDownload *)fileDownload;
- (void)fileDownload:(XGFileDownload *)fileDownload didReceiveAttributes:(NSDictionary *)attributes;
- (void)fileDownload:(XGFileDownload *)fileDownload didReceiveData:(NSData *)data;
- (void)fileDownload:(XGFileDownload *)fileDownload decideDestinationWithSuggestedPath:(NSString *)path;
- (void)fileDownload:(XGFileDownload *)fileDownload didCreateDestination:(NSString *)path;
- (void)fileDownloadDidFinish:(XGFileDownload *)fileDownload;
- (void)fileDownload:(XGFileDownload *)fileDownload didFailWithError:(NSError *)error;
@end
