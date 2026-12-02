/*
 * NSPrintInfo.h: the settings of a print job.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSDictionary, NSMutableDictionary, NSPrinter, NSString;

/* The orientation of the paper. */
typedef enum {
	NSPortraitOrientation = 0,
	NSLandscapeOrientation = 1
} NSPrintingOrientation;

/* How the page is fitted to the image. */
typedef enum {
	NSAutoPagination = 0,
	NSFitPagination = 1,
	NSClipPagination = 2
} NSPrintingPaginationMode;

/* The keys of the dictionary of a print info. */
APPKIT_EXTERN NSString *NSPrintPaperName;
APPKIT_EXTERN NSString *NSPrintPaperSize;
APPKIT_EXTERN NSString *NSPrintOrientation;
APPKIT_EXTERN NSString *NSPrintScalingFactor;
APPKIT_EXTERN NSString *NSPrintLeftMargin;
APPKIT_EXTERN NSString *NSPrintRightMargin;
APPKIT_EXTERN NSString *NSPrintTopMargin;
APPKIT_EXTERN NSString *NSPrintBottomMargin;
APPKIT_EXTERN NSString *NSPrintHorizontallyCentered;
APPKIT_EXTERN NSString *NSPrintVerticallyCentered;
APPKIT_EXTERN NSString *NSPrintHorizontalPagination;
APPKIT_EXTERN NSString *NSPrintVerticalPagination;
APPKIT_EXTERN NSString *NSPrintPrinter;
APPKIT_EXTERN NSString *NSPrintCopies;
APPKIT_EXTERN NSString *NSPrintAllPages;
APPKIT_EXTERN NSString *NSPrintFirstPage;
APPKIT_EXTERN NSString *NSPrintLastPage;
APPKIT_EXTERN NSString *NSPrintMustCollate;
APPKIT_EXTERN NSString *NSPrintReversePageOrder;
APPKIT_EXTERN NSString *NSPrintJobDisposition;
APPKIT_EXTERN NSString *NSPrintSavePath;
APPKIT_EXTERN NSString *NSPrintPagesAcross AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSPrintPagesDown AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSPrintTime AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSPrintDetailedErrorReporting AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSPrintFaxNumber AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSPrintPrinterName AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSPrintHeaderAndFooter AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Old keys of the dictionary of a print info (deprecated). */
APPKIT_EXTERN NSString *NSPrintFormName;
APPKIT_EXTERN NSString *NSPrintJobFeatures;
APPKIT_EXTERN NSString *NSPrintManualFeed;
APPKIT_EXTERN NSString *NSPrintPagesPerSheet;
APPKIT_EXTERN NSString *NSPrintPaperFeed;
APPKIT_EXTERN NSString *NSPrintFaxReceiverNames;
APPKIT_EXTERN NSString *NSPrintFaxReceiverNumbers;
APPKIT_EXTERN NSString *NSPrintFaxSendTime;
APPKIT_EXTERN NSString *NSPrintFaxUseCoverSheet;
APPKIT_EXTERN NSString *NSPrintFaxCoverSheetName;
APPKIT_EXTERN NSString *NSPrintFaxReturnReceipt;
APPKIT_EXTERN NSString *NSPrintFaxHighResolution;
APPKIT_EXTERN NSString *NSPrintFaxTrimPageEnds;
APPKIT_EXTERN NSString *NSPrintFaxModem;

/* The values of NSPrintJobDisposition. */
APPKIT_EXTERN NSString *NSPrintSpoolJob;
APPKIT_EXTERN NSString *NSPrintPreviewJob;
APPKIT_EXTERN NSString *NSPrintSaveJob;
APPKIT_EXTERN NSString *NSPrintCancelJob;
APPKIT_EXTERN NSString *NSPrintFaxJob;

/* The paper, the margins, the printer and the other settings of a
   print job. */
@interface NSPrintInfo : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSPrintInfo_reserved[2];
}
+ (void)setSharedPrintInfo:(NSPrintInfo *)printInfo;
+ (NSPrintInfo *)sharedPrintInfo;
+ (NSPrinter *)defaultPrinter;
- (id)initWithDictionary:(NSDictionary *)attributes;
- (NSMutableDictionary *)dictionary;
- (void)setPaperName:(NSString *)name;
- (NSString *)paperName;
- (void)setPaperSize:(NSSize)size;
- (NSSize)paperSize;
- (void)setOrientation:(NSPrintingOrientation)orientation;
- (NSPrintingOrientation)orientation;
- (void)setLeftMargin:(float)margin;
- (void)setRightMargin:(float)margin;
- (void)setTopMargin:(float)margin;
- (void)setBottomMargin:(float)margin;
- (float)leftMargin;
- (float)rightMargin;
- (float)topMargin;
- (float)bottomMargin;
- (void)setHorizontallyCentered:(BOOL)flag;
- (BOOL)isHorizontallyCentered;
- (void)setVerticallyCentered:(BOOL)flag;
- (BOOL)isVerticallyCentered;
- (void)setHorizontalPagination:(NSPrintingPaginationMode)mode;
- (NSPrintingPaginationMode)horizontalPagination;
- (void)setVerticalPagination:(NSPrintingPaginationMode)mode;
- (NSPrintingPaginationMode)verticalPagination;
- (void)setJobDisposition:(NSString *)disposition;
- (NSString *)jobDisposition;
- (void)setPrinter:(NSPrinter *)printer;
- (NSPrinter *)printer;
- (void)setUpPrintOperationDefaultValues;
- (NSRect)imageablePageBounds AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (NSString *)localizedPaperName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSSize)sizeForPaperName:(NSString *)name DEPRECATED_IN_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void *)PMPrintSession AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void *)PMPageFormat AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void *)PMPrintSettings AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)updateFromPMPageFormat AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)updateFromPMPrintSettings AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The print settings keys of 10.6. */
APPKIT_EXTERN NSString *const NSPrintSelectionOnly AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPrintJobSavingURL AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPrintJobSavingFileNameExtensionHidden AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif
