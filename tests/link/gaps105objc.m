/*
 * gaps105objc.m: use the Objective-C classes and functions that the
 * headers of Mac OS X 10.5 to 10.7 declare to close the gaps of the
 * parity measurement (RubyCocoa, and the passkey view of IOBluetoothUI
 * of 10.7), so that the program links against the stubs of these
 * frameworks.
 */
#import <RubyCocoa/RubyCocoa.h>
#import <IOBluetoothUI/IOBluetoothUI.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];

	if (RBIsRubyThreadingSupported())
		RBRubyCocoaInit();
	(void)[RBObject class];
	(void)[RubyCocoa class];
	(void)RBApplicationMain;
	(void)RBBundleInit;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1070
	(void)[IOBluetoothPasskeyDisplay sharedDisplayView];
	(void)[IOBluetoothAccessibilityIgnoredImageCell class];
	(void)IOBluetoothValidateHardwareWithDescription(CFSTR("Cancel"), CFSTR("Bluetooth"));
#endif
	[pool release];
	return 0;
}
