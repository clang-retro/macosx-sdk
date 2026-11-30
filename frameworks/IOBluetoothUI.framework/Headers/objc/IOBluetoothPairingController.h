/*
 * IOBluetoothPairingController.h: a panel in which the user pairs the
 * computer with a Bluetooth device.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetoothUI documentation.
 */
#import <AppKit/AppKit.h>
#import <IOBluetoothUI/IOBluetoothUIUserLib.h>

@class IOBluetoothSDPUUID;

/* The pairing panel. */
@interface IOBluetoothPairingController : NSWindowController
+ (IOBluetoothPairingController *)pairingController;
- (int)runModal;
- (IOReturn)beginSheetModalForWindow:(NSWindow *)sheetWindow modalDelegate:(id)modalDelegate
                      didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
- (NSArray *)getResults;
- (void)setOptions:(IOBluetoothServiceBrowserControllerOptions)options;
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
