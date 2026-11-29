/*
 * NSPrintOperation.h: an operation that prints a view or writes it as
 * PDF or EPS data.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <Foundation/NSRange.h>
#import <AppKit/AppKitDefines.h>
#import <AppKit/NSPrintInfo.h>

@class NSGraphicsContext, NSMutableData, NSPrintPanel, NSString, NSView,
	NSWindow;

/* The order of the pages. */
typedef enum {
	NSDescendingPageOrder = -1,
	NSSpecialPageOrder = 0,
	NSAscendingPageOrder = 1,
	NSUnknownPageOrder = 2
} NSPrintingPageOrder;

/* The exception of a print operation that fails. */
APPKIT_EXTERN NSString *NSPrintOperationExistsException;

/* The operation that prints a view. */
@interface NSPrintOperation : NSObject {
@private
	void *_retro_NSPrintOperation_reserved[4];
}
+ (NSPrintOperation *)printOperationWithView:(NSView *)aView printInfo:(NSPrintInfo *)aPrintInfo;
+ (NSPrintOperation *)PDFOperationWithView:(NSView *)aView insideRect:(NSRect)rect toData:(NSMutableData *)data printInfo:(NSPrintInfo *)aPrintInfo;
+ (NSPrintOperation *)PDFOperationWithView:(NSView *)aView insideRect:(NSRect)rect toPath:(NSString *)path printInfo:(NSPrintInfo *)aPrintInfo;
+ (NSPrintOperation *)EPSOperationWithView:(NSView *)aView insideRect:(NSRect)rect toData:(NSMutableData *)data printInfo:(NSPrintInfo *)aPrintInfo;
+ (NSPrintOperation *)EPSOperationWithView:(NSView *)aView insideRect:(NSRect)rect toPath:(NSString *)path printInfo:(NSPrintInfo *)aPrintInfo;
+ (NSPrintOperation *)printOperationWithView:(NSView *)aView;
+ (NSPrintOperation *)PDFOperationWithView:(NSView *)aView insideRect:(NSRect)rect toData:(NSMutableData *)data;
+ (NSPrintOperation *)EPSOperationWithView:(NSView *)aView insideRect:(NSRect)rect toData:(NSMutableData *)data;
+ (NSPrintOperation *)currentOperation;
+ (void)setCurrentOperation:(NSPrintOperation *)operation;
- (BOOL)isCopyingOperation;
- (BOOL)runOperation;
- (void)runOperationModalForWindow:(NSWindow *)docWindow delegate:(id)delegate didRunSelector:(SEL)didRunSelector contextInfo:(void *)contextInfo;
- (void)setCanSpawnSeparateThread:(BOOL)canSpawnSeparateThread AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (BOOL)canSpawnSeparateThread AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void)setShowPanels:(BOOL)flag DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)showPanels DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setShowsPrintPanel:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)showsPrintPanel AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setShowsProgressPanel:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)showsProgressPanel AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setJobTitle:(NSString *)jobTitle AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)jobTitle AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setAccessoryView:(NSView *)aView;
- (NSView *)accessoryView;
- (void)setJobStyleHint:(NSString *)hint AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (NSString *)jobStyleHint AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void)setPrintPanel:(NSPrintPanel *)panel;
- (NSPrintPanel *)printPanel;
- (void)setPrintInfo:(NSPrintInfo *)aPrintInfo;
- (NSPrintInfo *)printInfo;
- (NSView *)view;
- (int)currentPage;
- (void)setPageOrder:(NSPrintingPageOrder)order;
- (NSPrintingPageOrder)pageOrder;
- (NSGraphicsContext *)createContext;
- (void)destroyContext;
- (NSGraphicsContext *)context;
- (BOOL)deliverResult;
- (void)cleanUpOperation;
@end
