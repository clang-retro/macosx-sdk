/*
 * WebDocument.h: the protocols of the views and representations of the
 * documents of a WebFrame.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <AppKit/AppKit.h>

@class NSError;
@class WebDataSource;

/* A view that shows a document of a frame. */
@protocol WebDocumentView <NSObject>
- (void)setDataSource:(WebDataSource *)dataSource;
- (void)dataSourceUpdated:(WebDataSource *)dataSource;
- (void)setNeedsLayout:(BOOL)flag;
- (void)layout;
- (void)viewWillMoveToHostWindow:(NSWindow *)hostWindow;
- (void)viewDidMoveToHostWindow;
@end

/* A document view that can find text. */
@protocol WebDocumentSearching <NSObject>
- (BOOL)searchFor:(NSString *)string direction:(BOOL)forward caseSensitive:(BOOL)caseFlag wrap:(BOOL)wrapFlag;
@end

/* A document view that gives its text. */
@protocol WebDocumentText <NSObject>
- (BOOL)supportsTextEncoding;
- (NSString *)string;
- (NSAttributedString *)attributedString;
- (NSString *)selectedString;
- (NSAttributedString *)selectedAttributedString;
- (void)selectAll;
- (void)deselectAll;
@end

/* An object that keeps the data of a document while it loads. */
@protocol WebDocumentRepresentation <NSObject>
- (void)setDataSource:(WebDataSource *)dataSource;
- (void)receivedData:(NSData *)data withDataSource:(WebDataSource *)dataSource;
- (void)receivedError:(NSError *)error withDataSource:(WebDataSource *)dataSource;
- (void)finishedLoadingWithDataSource:(WebDataSource *)dataSource;
- (BOOL)canProvideDocumentSource;
- (NSString *)documentSource;
- (NSString *)title;
@end
