/*
 * PDFView.h: the view that shows a PDF document (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <AppKit/AppKit.h>
#import <PDFKit/PDFPage.h>

@class PDFAction;
@class PDFActionRemoteGoTo;
@class PDFDestination;
@class PDFDocument;
@class PDFSelection;
@class PDFViewPrivateVars;

/* The notifications of a PDF view. */
extern NSString *PDFViewDocumentChangedNotification;
extern NSString *PDFViewChangedHistoryNotification;
extern NSString *PDFViewPageChangedNotification;
extern NSString *PDFViewScaleChangedNotification;
extern NSString *PDFViewAnnotationHitNotification;
extern NSString *PDFViewCopyPermissionNotification;
extern NSString *PDFViewPrintPermissionNotification;
extern NSString *PDFViewAnnotationWillHitNotification;
extern NSString *PDFViewSelectionChangedNotification;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern NSString *PDFViewDisplayModeChangedNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *PDFViewDisplayBoxChangedNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* How the view lays out the pages. */
typedef int PDFDisplayMode;
enum {
	kPDFDisplaySinglePage = 0,
	kPDFDisplaySinglePageContinuous = 1,
	kPDFDisplayTwoUp = 2,
	kPDFDisplayTwoUpContinuous = 3
};

/* The parts of the view under the mouse (bit masks). */
typedef int PDFAreaOfInterest;
enum {
	kPDFNoArea = 0,
	kPDFPageArea = 1,
	kPDFTextArea = 2,
	kPDFAnnotationArea = 4,
	kPDFLinkArea = 8,
	kPDFControlArea = 16,
	kPDFTextFieldArea = 32,
	kPDFIconArea = 64,
	kPDFPopupArea = 128
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* How pages are scaled to the paper when they print (Mac OS X 10.5 and later). */
typedef int PDFPrintScalingMode;
enum {
	kPDFPrintPageScaleNone = 0,
	kPDFPrintPageScaleToFit = 1,
	kPDFPrintPageScaleDownToFit = 2
};
#endif

@interface PDFView : NSView
{
@private
	PDFViewPrivateVars *_pdfPriv;
}
- (PDFDocument *)document;
- (void)setDocument:(PDFDocument *)document;

/* Navigation. */
- (BOOL)canGoToFirstPage;
- (IBAction)goToFirstPage:(id)sender;
- (BOOL)canGoToLastPage;
- (IBAction)goToLastPage:(id)sender;
- (BOOL)canGoToNextPage;
- (IBAction)goToNextPage:(id)sender;
- (BOOL)canGoToPreviousPage;
- (IBAction)goToPreviousPage:(id)sender;
- (BOOL)canGoBack;
- (IBAction)goBack:(id)sender;
- (BOOL)canGoForward;
- (IBAction)goForward:(id)sender;
- (PDFPage *)currentPage;
- (void)goToPage:(PDFPage *)page;
- (PDFDestination *)currentDestination;
- (void)goToDestination:(PDFDestination *)destination;
- (void)goToSelection:(PDFSelection *)selection;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)goToRect:(NSRect)rect onPage:(PDFPage *)page AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* Display. */
- (PDFDisplayMode)displayMode;
- (void)setDisplayMode:(PDFDisplayMode)mode;
- (BOOL)displaysPageBreaks;
- (void)setDisplaysPageBreaks:(BOOL)breaks;
- (PDFDisplayBox)displayBox;
- (void)setDisplayBox:(PDFDisplayBox)box;
- (BOOL)displaysAsBook;
- (void)setDisplaysAsBook:(BOOL)asBook;
- (BOOL)shouldAntiAlias;
- (void)setShouldAntiAlias:(BOOL)aliasing;
- (float)greekingThreshold;
- (void)setGreekingThreshold:(float)threshold;
- (IBAction)takeBackgroundColorFrom:(id)sender;
- (void)setBackgroundColor:(NSColor *)newColor;
- (NSColor *)backgroundColor;
- (BOOL)allowsDragging;
- (void)setAllowsDragging:(BOOL)allow;
- (void)setDelegate:(id)anObject;
- (id)delegate;

/* Scale. */
- (float)scaleFactor;
- (void)setScaleFactor:(float)scale;
- (IBAction)zoomIn:(id)sender;
- (BOOL)canZoomIn;
- (IBAction)zoomOut:(id)sender;
- (BOOL)canZoomOut;
- (BOOL)autoScales;
- (void)setAutoScales:(BOOL)newAuto;

/* Events. */
- (PDFAreaOfInterest)areaOfInterestForMouse:(NSEvent *)theEvent;
- (void)setCursorForAreaOfInterest:(PDFAreaOfInterest)area;
- (void)performAction:(PDFAction *)action;

/* Selection. */
- (PDFSelection *)currentSelection;
- (void)setCurrentSelection:(PDFSelection *)selection;
- (void)clearSelection;
- (IBAction)selectAll:(id)sender;
- (void)scrollSelectionToVisible:(id)sender;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)setCurrentSelection:(PDFSelection *)selection animate:(BOOL)animate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setHighlightedSelections:(NSArray *)selections AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)highlightedSelections AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* Passwords, drawing, copy and print. */
- (void)takePasswordFrom:(id)sender;
- (void)drawPage:(PDFPage *)page;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)drawPagePost:(PDFPage *)page AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
- (void)copy:(id)sender;
- (void)printWithInfo:(NSPrintInfo *)printInfo autoRotate:(BOOL)doRotate;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)printWithInfo:(NSPrintInfo *)printInfo autoRotate:(BOOL)doRotate pageScaling:(PDFPrintScalingMode)scale AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* Coordinates. */
- (PDFPage *)pageForPoint:(NSPoint)point nearest:(BOOL)nearest;
- (NSPoint)convertPoint:(NSPoint)point toPage:(PDFPage *)page;
- (NSRect)convertRect:(NSRect)rect toPage:(PDFPage *)page;
- (NSPoint)convertPoint:(NSPoint)point fromPage:(PDFPage *)page;
- (NSRect)convertRect:(NSRect)rect fromPage:(PDFPage *)page;
- (NSView *)documentView;
- (void)layoutDocumentView;
- (NSSize)rowSizeForPage:(PDFPage *)page;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)annotationsChangedOnPage:(PDFPage *)page AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)acceptsDraggedFiles AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setAcceptsDraggedFiles:(BOOL)accept AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)visiblePages AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

/* The methods of the delegate of a PDF view. All of them are optional. */
@interface NSObject (PDFViewDelegate)
- (float)PDFViewWillChangeScaleFactor:(PDFView *)sender toScale:(float)scaler;
- (void)PDFViewWillClickOnLink:(PDFView *)sender withURL:(NSURL *)url;
- (NSString *)PDFViewPrintJobTitle:(PDFView *)sender;
- (void)PDFViewPerformFind:(PDFView *)sender;
- (void)PDFViewPerformGoToPage:(PDFView *)sender;
- (void)PDFViewPerformPrint:(PDFView *)sender;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)PDFViewOpenPDF:(PDFView *)sender forRemoteGoToAction:(PDFActionRemoteGoTo *)action;
#endif
@end
