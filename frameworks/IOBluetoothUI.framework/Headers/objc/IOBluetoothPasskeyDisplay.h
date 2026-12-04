/*
 * IOBluetoothPasskeyDisplay.h: a view that shows the passkey that the
 * user types on a Bluetooth device during pairing (Mac OS X 10.7 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetoothUI documentation.
 */
#import <AppKit/AppKit.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class IOBluetoothDevice;

/* The passkey view. Do not make subclasses of the classes here on i386. */
@interface IOBluetoothPasskeyDisplay : NSView {
	void *_retro_IOBluetoothPasskeyDisplay_reserved[16];
}
+ (IOBluetoothPasskeyDisplay *)sharedDisplayView;
- (void)setPasskey:(NSString *)inString forDevice:(IOBluetoothDevice *)device usingSSP:(BOOL)isSSP;
- (void)advancePasskeyIndicator;
- (void)retreatPasskeyIndicator;
- (void)resetPasskeyIndicator;
@end

/* The cells of the passkey view that accessibility clients ignore. */
@interface IOBluetoothAccessibilityIgnoredTextFieldCell : NSTextFieldCell
@end

@interface IOBluetoothAccessibilityIgnoredImageCell : NSImageCell
@end
#endif
