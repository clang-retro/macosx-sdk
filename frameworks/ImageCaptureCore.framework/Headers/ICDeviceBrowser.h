/*
 * ICDeviceBrowser.h: the object that finds cameras and scanners.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture Core documentation.
 */
#ifndef _IMAGECAPTURECORE_ICDEVICEBROWSER_H
#define _IMAGECAPTURECORE_ICDEVICEBROWSER_H

#import <ImageCaptureCore/ICDevice.h>

@class ICDeviceBrowser;

/* The messages that the delegate of a device browser gets. */
@protocol ICDeviceBrowserDelegate <NSObject>
@required
/* The browser found DEVICE. MORECOMING tells if more devices follow. */
- (void)deviceBrowser:(ICDeviceBrowser *)browser didAddDevice:(ICDevice *)device moreComing:(BOOL)moreComing;
/* DEVICE went away. MOREGOING tells if more devices go away. */
- (void)deviceBrowser:(ICDeviceBrowser *)browser didRemoveDevice:(ICDevice *)device moreGoing:(BOOL)moreGoing;
@optional
/* The name or the sharing state of DEVICE changed. */
- (void)deviceBrowser:(ICDeviceBrowser *)browser deviceDidChangeName:(ICDevice *)device;
- (void)deviceBrowser:(ICDeviceBrowser *)browser deviceDidChangeSharingState:(ICDevice *)device;
/* A device asks the application to select it. */
- (void)deviceBrowser:(ICDeviceBrowser *)browser requestsSelectDevice:(ICDevice *)device;
/* The browser found all the local devices. */
- (void)deviceBrowserDidEnumerateLocalDevices:(ICDeviceBrowser *)browser;
@end

/* A device browser. */
@interface ICDeviceBrowser : NSObject {
@private
	id _retro_ICDeviceBrowser_reserved[1];
}
/* The delegate, which gets the messages of ICDeviceBrowserDelegate. */
@property(assign) id<ICDeviceBrowserDelegate> delegate;
/* Tell if the browser is browsing. */
@property(readonly, getter=isBrowsing) BOOL browsing;
/* The types and the locations of the devices to find (a mask of
 * ICDeviceTypeMask and ICDeviceLocationTypeMask values). */
@property(assign) ICDeviceTypeMask browsedDeviceTypeMask;
/* The devices that the browser found. */
@property(readonly) NSArray *devices;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Give the device that the user selected, or nil. */
- (ICDevice *)preferredDevice;
#endif
/* Make a device browser. */
- (id)init;
/* Start and stop browsing. */
- (void)start;
- (void)stop;
@end

#endif /* _IMAGECAPTURECORE_ICDEVICEBROWSER_H */
