/*
 * IOBluetoothObjectPushUIController.h: a window that sends files to a
 * Bluetooth device with OBEX Object Push and shows the progress (10.4
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetoothUI documentation.
 */
#import <AppKit/AppKit.h>
#import <IOBluetooth/Bluetooth.h>

@class IOBluetoothDevice;

/* The object push window. The delegate gets
   -objectPushComplete:(IOBluetoothObjectPushUIController *)inPusher. */
@interface IOBluetoothObjectPushUIController : NSWindowController
- (id)initObjectPushWithBluetoothDevice:(IOBluetoothDevice *)inDevice withFiles:(NSArray *)inFiles
                               delegate:(id)inDelegate;
- (void)runModal;
- (void)runPanel;
- (IOReturn)beginSheetModalForWindow:(NSWindow *)sheetWindow modalDelegate:(id)modalDelegate
                      didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
- (void)stop;
- (void)setTitle:(NSString *)windowTitle;
- (NSString *)getTitle;
- (void)setIconImage:(NSImage *)image;
- (IOBluetoothDevice *)getDevice;
- (BOOL)isTransferInProgress;
@end
