/*
 * IOBluetoothDeviceSelectorController.h: a panel in which the user
 * selects one or more Bluetooth devices.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetoothUI documentation.
 *
 * The instance variables of the IOBluetoothUI classes are not given. Do
 * not make subclasses of them.
 */
#import <AppKit/AppKit.h>
#import <IOBluetoothUI/IOBluetoothUIUserLib.h>

@class IOBluetoothSDPUUID;

/* The device selector panel. */
@interface IOBluetoothDeviceSelectorController : NSWindowController
+ (IOBluetoothDeviceSelectorController *)deviceSelector;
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
- (void)setHeader:(NSString *)headerText;
- (NSString *)getHeader;
- (void)setDescriptionText:(NSString *)descriptionText;
- (NSString *)getDescriptionText;
- (void)setPrompt:(NSString *)prompt;
- (NSString *)getPrompt;
- (void)setCancel:(NSString *)prompt;
- (NSString *)getCancel;
@end
