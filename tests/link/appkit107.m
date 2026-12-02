/*
 * appkit107.m: use the AppKit interfaces of Mac OS X 10.6 and 10.7 (the
 * running applications, the pasteboard items and the new constants, and
 * on 10.7 the popovers, Auto Layout and the text finder), so that the
 * program links against the stubs of AppKit.
 */
#import <Cocoa/Cocoa.h>

/* Use the new classes and read the new constants. */
int main(void)
{
	NSRunningApplication *app = [NSRunningApplication currentApplication];
	NSPasteboardItem *item = [[NSPasteboardItem alloc] init];
	NSString *names[] = {
		NSPasteboardTypeString, NSImageNameFolder, NSAccessibilityCellRole,
		NSWorkspaceApplicationKey, NSWindowWillStartLiveResizeNotification,
		NSTextCheckingOrthographyKey, NSWritingDirectionAttributeName,
		NSTextInputContextKeyboardSelectionDidChangeNotification
	};

	[item setString:@"text" forType:NSPasteboardTypeString];
	[[NSPasteboard generalPasteboard] clearContents];
	(void)app;
	(void)names;
	(void)[NSTextInputContext currentInputContext];
	(void)[NSTouch class];
	(void)[NSOpenGLLayer class];
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	{
		NSPopover *popover = [[NSPopover alloc] init];
		NSLayoutConstraint *constraint;
		NSTextFinder *finder = [[NSTextFinder alloc] init];
		NSString *names107[] = {
			NSPopoverWillShowNotification, NSWindowDidEnterFullScreenNotification,
			NSDraggingImageComponentIconKey, NSTextFinderCaseInsensitiveKey,
			NSPreferredScrollerStyleDidChangeNotification, NSTableViewRowViewKey
		};
		CGFloat none = NSViewNoInstrinsicMetric;
		NSEdgeInsets insets = NSEdgeInsetsMake(1, 2, 3, 4);

		[popover setBehavior:NSPopoverBehaviorTransient];
		constraint = [NSLayoutConstraint constraintWithItem:nil attribute:NSLayoutAttributeWidth
		                                          relatedBy:NSLayoutRelationEqual toItem:nil
		                                          attribute:NSLayoutAttributeNotAnAttribute
		                                         multiplier:1 constant:100];
		[finder performAction:NSTextFinderActionShowFindInterface];
		(void)constraint;
		(void)names107;
		(void)none;
		(void)insets;
		(void)[NSDraggingItem class];
		(void)[NSDraggingSession class];
		(void)[NSTableRowView class];
		(void)[NSTableCellView class];
	}
#endif
	return 0;
}
