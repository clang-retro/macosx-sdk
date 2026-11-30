/*
 * IOBluetoothServiceBrowserController.h: a panel in which the user
 * selects a service of a Bluetooth device.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetoothUI documentation.
 */
#import <AppKit/AppKit.h>
#import <IOBluetoothUI/IOBluetoothUIUserLib.h>

@class IOBluetoothSDPServiceRecord, IOBluetoothSDPUUID;

/* The service browser panel. */
@interface IOBluetoothServiceBrowserController : NSWindowController
+ (IOBluetoothServiceBrowserController *)serviceBrowserController:(IOBluetoothServiceBrowserControllerOptions)inOptions;
+ (IOReturn)browseDevices:(IOBluetoothSDPServiceRecord **)outRecord
                  options:(IOBluetoothServiceBrowserControllerOptions)inOptions;
+ (IOBluetoothServiceBrowserController *)withServiceBrowserControllerRef:(IOBluetoothServiceBrowserControllerRef)serviceBrowserControllerRef;
- (IOBluetoothServiceBrowserControllerRef)getServiceBrowserControllerRef;
- (IOReturn)discover:(IOBluetoothSDPServiceRecord **)outRecord;
- (IOReturn)discoverWithDeviceAttributes:(IOBluetoothDeviceSearchAttributes *)deviceAttributes
                             serviceList:(NSArray *)serviceArray
                           serviceRecord:(IOBluetoothSDPServiceRecord **)outRecord;
- (void)setOptions:(IOBluetoothServiceBrowserControllerOptions)inOptions;
- (int)runModal;
- (IOReturn)beginSheetModalForWindow:(NSWindow *)sheetWindow modalDelegate:(id)modalDelegate
                      didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
- (NSArray *)getResults;
- (IOBluetoothServiceBrowserControllerOptions)getOptions;
- (void)setSearchAttributes:(const IOBluetoothDeviceSearchAttributes *)searchAttributes;
- (const IOBluetoothDeviceSearchAttributes *)getSearchAttributes;
- (void)addAllowedUUID:(IOBluetoothSDPUUID *)allowedUUID;
- (void)addAllowedUUIDArray:(NSArray *)allowedUUIDArray;
- (void)clearAllowedUUIDs;
- (void)setTitle:(NSString *)windowTitle;
- (NSString *)getTitle;
- (void)setDescriptionText:(NSString *)descriptionText;
- (NSString *)getDescriptionText;
- (void)setPrompt:(NSString *)prompt;
- (NSString *)getPrompt;
@end
