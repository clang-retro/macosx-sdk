/*
 * ICScannerDevice.h: a scanner, its delegate protocol and its status
 * keys.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture Core documentation.
 */
#ifndef _IMAGECAPTURECORE_ICSCANNERDEVICE_H
#define _IMAGECAPTURECORE_ICSCANNERDEVICE_H

#import <ImageCaptureCore/ICDevice.h>
#import <ImageCaptureCore/ICScannerFunctionalUnits.h>

@class ICScannerDevice;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class ICScannerBandData;
#endif

/* The ways that a scanner sends the scanned data. */
enum {
	ICScannerTransferModeFileBased   = 0,
	ICScannerTransferModeMemoryBased = 1
};
typedef NSUInteger ICScannerTransferMode;

/* The status values of a scanner. */
extern NSString *const ICScannerStatusWarmingUp;
extern NSString *const ICScannerStatusWarmUpDone;
extern NSString *const ICScannerStatusRequestsOverviewScan;

/* The messages that the delegate of a scanner gets. */
@protocol ICScannerDeviceDelegate <ICDeviceDelegate>
@optional
/* The scanner is available for use. */
- (void)scannerDeviceDidBecomeAvailable:(ICScannerDevice *)scanner;
/* The functional unit FUNCTIONALUNIT was selected. */
- (void)scannerDevice:(ICScannerDevice *)scanner didSelectFunctionalUnit:(ICScannerFunctionalUnit *)functionalUnit
                error:(NSError *)error;
/* The scanner saved a scan to URL. */
- (void)scannerDevice:(ICScannerDevice *)scanner didScanToURL:(NSURL *)url data:(NSData *)data;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The scanner saved a scan to URL. */
- (void)scannerDevice:(ICScannerDevice *)scanner didScanToURL:(NSURL *)url;
/* The scanner sent a band of a scan in memory. */
- (void)scannerDevice:(ICScannerDevice *)scanner didScanToBandData:(ICScannerBandData *)data;
#endif
/* The overview scan or the scan is complete. */
- (void)scannerDevice:(ICScannerDevice *)scanner didCompleteOverviewScanWithError:(NSError *)error;
- (void)scannerDevice:(ICScannerDevice *)scanner didCompleteScanWithError:(NSError *)error;
@end

/* A scanner. */
@interface ICScannerDevice : ICDevice {
@private
	id _retro_ICScannerDevice_reserved[1];
}
/* The types of the functional units of the scanner (NSNumber values). */
@property(readonly) NSArray *availableFunctionalUnitTypes;
/* The selected functional unit. */
@property(readonly) ICScannerFunctionalUnit *selectedFunctionalUnit;
/* How the scanner sends the scanned data. */
@property(assign) ICScannerTransferMode transferMode;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The largest size of a band in memory. */
@property(assign) UInt32 maxMemoryBandSize;
#endif
/* The folder, the name and the type of the scanned documents. */
@property(retain) NSURL *downloadsDirectory;
@property(copy) NSString *documentName;
@property(copy) NSString *documentUTI;
/* Select the functional unit of the type TYPE. */
- (void)requestSelectFunctionalUnit:(ICScannerFunctionalUnitType)type;
/* Do an overview scan or a scan, or stop the scan. */
- (void)requestOverviewScan;
- (void)requestScan;
- (void)cancelScan;
@end

#endif /* _IMAGECAPTURECORE_ICSCANNERDEVICE_H */
