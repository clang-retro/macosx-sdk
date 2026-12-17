/*
 * AppKit.h: includes all Application Kit headers of this SDK.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 *
 * These headers are written from the published Application Kit
 * programming interface. They hold a subset of the classes and
 * functions of AppKit for Mac OS X 10.0 to 10.5: the application, its
 * windows, views, events, menus, cursors, images, colors, the
 * pasteboard, drag and drop, input methods, fonts, the controls and
 * their cells, the text system, the table, outline and browser views,
 * the standard panels, printing, paths and shadows, the workspace,
 * sounds, the status bar, documents, toolbars, the Cocoa bindings,
 * OpenGL views, the image representations, animations, token fields,
 * and the view controllers, tracking areas, collection views, path
 * controls and rule and predicate editors of 10.5, movies, QuickDraw
 * views, input servers, color pickers, speech, accessibility and the
 * scripting methods.
 */
#import <Foundation/Foundation.h>
#import <ApplicationServices/ApplicationServices.h>

#import <AppKit/AppKitDefines.h>
#import <AppKit/NSGraphics.h>
#import <AppKit/NSResponder.h>
#import <AppKit/NSInterfaceStyle.h>
#import <AppKit/NSEvent.h>
#import <AppKit/NSApplication.h>
#import <AppKit/NSView.h>
#import <AppKit/NSWindow.h>
#import <AppKit/NSScreen.h>
#import <AppKit/NSCursor.h>
#import <AppKit/NSImage.h>
#import <AppKit/NSImageRep.h>
#import <AppKit/NSBitmapImageRep.h>
#import <AppKit/NSColor.h>
#import <AppKit/NSGraphicsContext.h>
#import <AppKit/NSPasteboard.h>
#import <AppKit/NSDragging.h>
#import <AppKit/NSMenu.h>
#import <AppKit/NSMenuItem.h>
#import <AppKit/NSInputManager.h>
#import <AppKit/NSTextInputClient.h>
#import <AppKit/NSFont.h>
#import <AppKit/NSSpellProtocol.h>
#import <AppKit/NSText.h>
#import <AppKit/NSParagraphStyle.h>
#import <AppKit/NSCell.h>
#import <AppKit/NSActionCell.h>
#import <AppKit/NSControl.h>
#import <AppKit/NSButtonCell.h>
#import <AppKit/NSButton.h>
#import <AppKit/NSTextFieldCell.h>
#import <AppKit/NSTextField.h>
#import <AppKit/NSSecureTextField.h>
#import <AppKit/NSSliderCell.h>
#import <AppKit/NSSlider.h>
#import <AppKit/NSImageCell.h>
#import <AppKit/NSImageView.h>
#import <AppKit/NSBox.h>
#import <AppKit/NSScroller.h>
#import <AppKit/NSClipView.h>
#import <AppKit/NSScrollView.h>
#import <AppKit/NSProgressIndicator.h>
#import <AppKit/NSMenuItemCell.h>
#import <AppKit/NSMenuView.h>
#import <AppKit/NSPopUpButtonCell.h>
#import <AppKit/NSPopUpButton.h>
#import <AppKit/NSStepperCell.h>
#import <AppKit/NSStepper.h>
#import <AppKit/NSMatrix.h>
#import <AppKit/NSFormCell.h>
#import <AppKit/NSForm.h>
#import <AppKit/NSSegmentedCell.h>
#import <AppKit/NSSegmentedControl.h>
#import <AppKit/NSComboBoxCell.h>
#import <AppKit/NSComboBox.h>
#import <AppKit/NSSearchFieldCell.h>
#import <AppKit/NSSearchField.h>
#import <AppKit/NSColorWell.h>
#import <AppKit/NSLevelIndicatorCell.h>
#import <AppKit/NSLevelIndicator.h>
#import <AppKit/NSDatePickerCell.h>
#import <AppKit/NSDatePicker.h>
#import <AppKit/NSSplitView.h>
#import <AppKit/NSTabViewItem.h>
#import <AppKit/NSTabView.h>
#import <AppKit/NSUserInterfaceValidation.h>
#import <AppKit/NSAttributedString.h>
#import <AppKit/NSStringDrawing.h>
#import <AppKit/NSFontManager.h>
#import <AppKit/NSFontDescriptor.h>
#import <AppKit/NSTextStorage.h>
#import <AppKit/NSTextContainer.h>
#import <AppKit/NSGlyphGenerator.h>
#import <AppKit/NSGlyphInfo.h>
#import <AppKit/NSTextAttachment.h>
#import <AppKit/NSTextList.h>
#import <AppKit/NSTextTable.h>
#import <AppKit/NSRulerMarker.h>
#import <AppKit/NSRulerView.h>
#import <AppKit/NSLayoutManager.h>
#import <AppKit/NSTypesetter.h>
#import <AppKit/NSSimpleHorizontalTypesetter.h>
#import <AppKit/NSATSTypesetter.h>
#import <AppKit/NSTextView.h>
#import <AppKit/NSSpellChecker.h>
#import <AppKit/NSTableHeaderCell.h>
#import <AppKit/NSTableColumn.h>
#import <AppKit/NSTableHeaderView.h>
#import <AppKit/NSTableView.h>
#import <AppKit/NSOutlineView.h>
#import <AppKit/NSBrowserCell.h>
#import <AppKit/NSBrowser.h>
#import <AppKit/NSNibDeclarations.h>
#import <AppKit/NSNibLoading.h>
#import <AppKit/NSNibConnector.h>
#import <AppKit/NSNibControlConnector.h>
#import <AppKit/NSNibOutletConnector.h>
#import <AppKit/NSPanel.h>
#import <AppKit/NSSavePanel.h>
#import <AppKit/NSOpenPanel.h>
#import <AppKit/NSAlert.h>
#import <AppKit/NSColorPanel.h>
#import <AppKit/NSFontPanel.h>
#import <AppKit/NSPrinter.h>
#import <AppKit/NSPrintInfo.h>
#import <AppKit/NSPrintOperation.h>
#import <AppKit/NSPrintPanel.h>
#import <AppKit/NSPageLayout.h>
#import <AppKit/NSDrawer.h>
#import <AppKit/NSBezierPath.h>
#import <AppKit/NSAffineTransform.h>
#import <AppKit/NSShadow.h>
#import <AppKit/NSColorList.h>
#import <AppKit/NSColorSpace.h>
#import <AppKit/NSGradient.h>
#import <AppKit/NSSound.h>
#import <AppKit/NSStatusBar.h>
#import <AppKit/NSStatusItem.h>
#import <AppKit/NSHelpManager.h>
#import <AppKit/NSWorkspace.h>
#import <AppKit/NSFileWrapper.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#import <AppKit/NSFileWrapperExtensions.h>
#endif
#import <AppKit/NSWindowController.h>
#import <AppKit/NSDocument.h>
#import <AppKit/NSPersistentDocument.h>
#import <AppKit/NSDocumentController.h>
#import <AppKit/NSToolbar.h>
#import <AppKit/NSToolbarItem.h>
#import <AppKit/NSToolbarItemGroup.h>
#import <AppKit/NSKeyValueBinding.h>
#import <AppKit/NSController.h>
#import <AppKit/NSObjectController.h>
#import <AppKit/NSArrayController.h>
#import <AppKit/NSTreeController.h>
#import <AppKit/NSTreeNode.h>
#import <AppKit/NSUserDefaultsController.h>
#import <AppKit/NSDictionaryController.h>
#import <AppKit/NSNib.h>
#import <AppKit/NSOpenGL.h>
#import <AppKit/NSOpenGLView.h>
#import <AppKit/NSCachedImageRep.h>
#import <AppKit/NSCustomImageRep.h>
#import <AppKit/NSEPSImageRep.h>
#import <AppKit/NSPDFImageRep.h>
#import <AppKit/NSPICTImageRep.h>
#import <AppKit/NSCIImageRep.h>
#import <AppKit/NSAnimation.h>
#import <AppKit/NSTokenFieldCell.h>
#import <AppKit/NSTokenField.h>
#import <AppKit/NSViewController.h>
#import <AppKit/NSDockTile.h>
#import <AppKit/NSTrackingArea.h>
#import <AppKit/NSAnimationContext.h>
#import <AppKit/NSCollectionView.h>
#import <AppKit/NSPathComponentCell.h>
#import <AppKit/NSPathCell.h>
#import <AppKit/NSPathControl.h>
#import <AppKit/NSRuleEditor.h>
#import <AppKit/NSPredicateEditor.h>
#import <AppKit/NSPredicateEditorRowTemplate.h>
#import <AppKit/NSMovie.h>
#import <AppKit/NSMovieView.h>
#import <AppKit/NSQuickDrawView.h>
#import <AppKit/NSInputServer.h>
#import <AppKit/NSColorPicking.h>
#import <AppKit/NSColorPicker.h>
#import <AppKit/NSSpeechSynthesizer.h>
#import <AppKit/NSSpeechRecognizer.h>
#import <AppKit/NSAccessibility.h>
#import <AppKit/NSApplicationScripting.h>
#import <AppKit/NSDocumentScripting.h>
#import <AppKit/NSWindowScripting.h>
#import <AppKit/NSTextStorageScripting.h>
#import <AppKit/NSErrors.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#import <AppKit/NSRunningApplication.h>
#import <AppKit/NSPasteboardItem.h>
#import <AppKit/NSTextInputContext.h>
#import <AppKit/NSTouch.h>
#import <AppKit/NSOpenGLLayer.h>
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#import <AppKit/NSPopover.h>
#import <AppKit/NSPageController.h>
#import <AppKit/NSSharingService.h>
#import <AppKit/NSTextAlternatives.h>
#import <AppKit/NSLayoutConstraint.h>
#import <AppKit/NSDraggingItem.h>
#import <AppKit/NSDraggingSession.h>
#import <AppKit/NSTableRowView.h>
#import <AppKit/NSTableCellView.h>
#import <AppKit/NSTextFinder.h>
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
#import <AppKit/NSUserInterfaceLayout.h>
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090
#import <AppKit/NSAppearance.h>
#import <AppKit/NSStackView.h>
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
#import <AppKit/NSGestureRecognizer.h>
#import <AppKit/NSVisualEffectView.h>
#endif
