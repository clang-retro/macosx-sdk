/* A Cocoa program that uses the AppKit, CoreGraphics, HIServices, CGL,
 * OpenGL, GLU and GLUT headers of this SDK. tests/link-check.sh links it for
 * 10.4 and 10.5. It also checks at compile time that the classes have
 * the instance sizes of Mac OS X 10.4, which subclasses depend on. */
#import <Cocoa/Cocoa.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/CGLContext.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <OpenGL/glu.h>
#include <GLUT/glut.h>

#define SIZE(cls, n) \
  struct cls##_ivars { @defs(cls); }; \
  _Static_assert(sizeof(struct cls##_ivars) == (n), "instance size of " #cls)
SIZE(NSObject, 4);
SIZE(NSResponder, 8);
SIZE(NSView, 80);
SIZE(NSWindow, 132);
SIZE(NSApplication, 76);
SIZE(NSImage, 28);
SIZE(NSImageRep, 28);
SIZE(NSBitmapImageRep, 52);
SIZE(NSCursor, 20);
SIZE(NSEvent, 60);
SIZE(NSMenu, 28);
SIZE(NSMenuItem, 64);
SIZE(NSPasteboard, 48);
SIZE(NSScreen, 32);
SIZE(NSInputManager, 64);
SIZE(NSAutoreleasePool, 20);
SIZE(NSException, 20);
SIZE(NSInvocation, 36);
SIZE(NSMethodSignature, 32);
SIZE(NSNotificationCenter, 56);
SIZE(NSProcessInfo, 24);
SIZE(NSRunLoop, 48);
SIZE(NSFont, 24);
SIZE(NSText, 84);
SIZE(NSParagraphStyle, 48);
SIZE(NSCell, 20);
SIZE(NSActionCell, 36);
SIZE(NSControl, 92);
SIZE(NSButtonCell, 68);
SIZE(NSButton, 92);
SIZE(NSTextFieldCell, 48);
SIZE(NSTextField, 100);
SIZE(NSSliderCell, 104);
SIZE(NSImageView, 104);
SIZE(NSBox, 136);
SIZE(NSScroller, 120);
SIZE(NSClipView, 132);
SIZE(NSScrollView, 120);
SIZE(NSProgressIndicator, 144);
SIZE(NSMenuItemCell, 116);
SIZE(NSPopUpButtonCell, 128);
SIZE(NSMatrix, 176);
SIZE(NSTabView, 148);
SIZE(NSFontManager, 52);
SIZE(NSFontDescriptor, 28);
SIZE(NSNibConnector, 16);
SIZE(NSTextStorage, 28);
SIZE(NSTextContainer, 28);
SIZE(NSGlyphInfo, 8);
SIZE(NSTextAttachment, 16);
SIZE(NSTextAttachmentCell, 24);
SIZE(NSTextList, 20);
SIZE(NSRulerMarker, 32);
SIZE(NSRulerView, 144);
SIZE(NSLayoutManager, 216);
SIZE(NSTypesetter, 12);
SIZE(NSATSTypesetter, 100);
SIZE(NSTextView, 84);
SIZE(NSSpellChecker, 84);
SIZE(NSTableColumn, 40);
SIZE(NSTableHeaderView, 116);
SIZE(NSTableHeaderCell, 48);
SIZE(NSTableView, 228);
SIZE(NSOutlineView, 332);
SIZE(NSBrowserCell, 20);
SIZE(NSBrowser, 160);
SIZE(NSPanel, 132);
SIZE(NSSavePanel, 248);
SIZE(NSOpenPanel, 256);
SIZE(NSAlert, 120);
SIZE(NSColorPanel, 252);
SIZE(NSFontPanel, 612);
SIZE(NSPrinter, 48);
SIZE(NSPrintInfo, 12);
SIZE(NSPrintOperation, 4);
SIZE(NSDrawer, 100);
SIZE(NSPrintPanel, 248);
SIZE(NSPageLayout, 188);
SIZE(NSBezierPath, 88);
SIZE(NSShadow, 40);
SIZE(NSColorList, 36);
SIZE(NSColorSpace, 36);
SIZE(NSSound, 40);
SIZE(NSStatusBar, 20);
SIZE(NSStatusItem, 44);
SIZE(NSHelpManager, 32);
SIZE(NSWorkspace, 20);
SIZE(NSFileWrapper, 28);
SIZE(NSWindowController, 40);
SIZE(NSDocument, 52);
SIZE(NSDocumentController, 24);
SIZE(NSToolbar, 64);
SIZE(NSToolbarItem, 72);
SIZE(NSController, 60);
SIZE(NSObjectController, 92);
SIZE(NSArrayController, 132);
SIZE(NSTreeController, 140);
SIZE(NSUserDefaultsController, 84);
SIZE(NSNib, 32);
SIZE(NSOpenGLPixelFormat, 24);
SIZE(NSOpenGLPixelBuffer, 16);
SIZE(NSOpenGLContext, 12);
SIZE(NSOpenGLView, 100);
SIZE(NSCachedImageRep, 44);
SIZE(NSCustomImageRep, 40);
SIZE(NSEPSImageRep, 44);
SIZE(NSPDFImageRep, 44);
SIZE(NSPICTImageRep, 48);
SIZE(NSCIImageRep, 32);
SIZE(NSAnimation, 76);
SIZE(NSViewAnimation, 120);
SIZE(NSTokenFieldCell, 128);
SIZE(NSTokenField, 120);
SIZE(NSMovie, 24);
SIZE(NSMovieView, 112);
SIZE(NSQuickDrawView, 92);
SIZE(NSInputServer, 12);
SIZE(NSColorPicker, 16);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
SIZE(NSSpeechSynthesizer, 8);
SIZE(NSSpeechRecognizer, 8);
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
SIZE(NSGradient, 32);
SIZE(NSToolbarItemGroup, 84);
SIZE(NSTreeNode, 32);
SIZE(NSDictionaryController, 184);
SIZE(NSViewController, 52);
SIZE(NSDockTile, 60);
SIZE(NSTrackingArea, 40);
SIZE(NSAnimationContext, 32);
SIZE(NSCollectionViewItem, 68);
SIZE(NSCollectionView, 272);
SIZE(NSPathComponentCell, 76);
SIZE(NSPathCell, 104);
SIZE(NSPathControl, 112);
SIZE(NSRuleEditor, 204);
SIZE(NSPredicateEditor, 240);
SIZE(NSPredicateEditorRowTemplate, 36);
#endif

/* A view with an instance variable of its own, after those of NSView. */
@interface TestView : NSView <NSTextInput> {
  int draws;
}
@end

@implementation TestView
/* drawRect: draws a picture of one pixel with Quartz. */
- (void)drawRect:(NSRect)rect {
  static const unsigned int pixel = 0;
  CGContextRef ctx = (CGContextRef)[[NSGraphicsContext currentContext] graphicsPort];
  CGColorSpaceRef rgb = CGColorSpaceCreateDeviceRGB();
  CGDataProviderRef data = CGDataProviderCreateWithData(NULL, &pixel, sizeof pixel, NULL);
  CGImageRef img = CGImageCreate(1, 1, 8, 32, 4, rgb, kCGImageAlphaNoneSkipFirst | kCGBitmapByteOrder32Host, data,
                                 NULL, false, kCGRenderingIntentDefault);
  CGContextSaveGState(ctx);
  CGContextSetInterpolationQuality(ctx, kCGInterpolationNone);
  CGContextSetBlendMode(ctx, kCGBlendModeNormal);
  CGContextDrawImage(ctx, CGRectMake(rect.origin.x, rect.origin.y, 1, 1), img);
  CGContextRestoreGState(ctx);
  CGImageRelease(img);
  CGDataProviderRelease(data);
  CGColorSpaceRelease(rgb);
  NSRectFill(NSMakeRect(0, 0, 1, 1));
  draws++;
}
/* The methods of NSTextInput: this view takes no text. */
- (void)insertText:(id)s { }
- (void)doCommandBySelector:(SEL)s { }
- (void)setMarkedText:(id)s selectedRange:(NSRange)r { }
- (void)unmarkText { }
- (BOOL)hasMarkedText { return NO; }
- (long)conversationIdentifier { return (long)self; }
- (NSAttributedString *)attributedSubstringFromRange:(NSRange)r { return nil; }
- (NSRange)markedRange { return NSMakeRange(NSNotFound, 0); }
- (NSRange)selectedRange { return NSMakeRange(0, 0); }
- (NSRect)firstRectForCharacterRange:(NSRange)r { return NSZeroRect; }
- (unsigned int)characterIndexForPoint:(NSPoint)p { return 0; }
- (NSArray *)validAttributesForMarkedText { return [NSArray array]; }
@end

/* offscreen: draws into memory with CGL and gives 0 when it works. */
static int offscreen(void) {
  static unsigned int pixels[4 * 4];
  CGLPixelFormatAttribute attrs[] = {kCGLPFAOffScreen, kCGLPFAColorSize, (CGLPixelFormatAttribute)32,
                                     (CGLPixelFormatAttribute)0};
  CGLPixelFormatObj pf = NULL;
  CGLContextObj ctx = NULL;
  long count = 0;
  if (CGLChoosePixelFormat(attrs, &pf, &count) != kCGLNoError || !pf) return 1;
  CGLCreateContext(pf, NULL, &ctx);
  CGLDestroyPixelFormat(pf);
  if (!ctx) return 1;
  CGLSetCurrentContext(ctx);
  CGLSetOffScreen(ctx, 4, 4, 16, pixels);
  glClearColor(1, 0, 0, 1);
  glClear(GL_COLOR_BUFFER_BIT);
  gluOrtho2D(0, 4, 0, 4);
  glutSolidTeapot(1.0);
  glutWireTorus(0.25, 1.0, 8, 8);
  glRasterPos2i(0, 0);
  glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, 'A');
  ctx->disp.finish(ctx->rend);
  CGLSetCurrentContext(NULL);
  CGLDestroyContext(ctx);
  return pixels[0] == 0;
}

/* main: makes the application, a window and its view, and draws. */
int main(void) {
  NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
  ProcessSerialNumber psn = {0, kCurrentProcess};
  TransformProcessType(&psn, kProcessTransformToForegroundApplication);
  [NSApplication sharedApplication];
  NSWindow *win = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 64, 64)
                                              styleMask:NSBorderlessWindowMask
                                                backing:NSBackingStoreBuffered
                                                  defer:NO];
  TestView *view = [[TestView alloc] initWithFrame:NSMakeRect(0, 0, 64, 64)];
  [view setAutoresizingMask:NSViewWidthSizable | NSViewHeightSizable];
  [win setContentView:view];
  [win setLevel:NSPopUpMenuWindowLevel];
  [win display];
  NSEvent *e = [NSApp nextEventMatchingMask:NSAnyEventMask untilDate:[NSDate distantPast]
                                     inMode:NSDefaultRunLoopMode dequeue:YES];
  if (e) [NSApp sendEvent:e];
  [[NSPasteboard generalPasteboard] declareTypes:[NSArray arrayWithObject:NSStringPboardType] owner:nil];
  [[NSCursor arrowCursor] set];
  int fails = offscreen();
  {
    /* The controls of AppKit, in a window. */
    NSButton *b = [[NSButton alloc] initWithFrame:NSMakeRect(0, 0, 40, 20)];
    NSTextField *t = [[NSTextField alloc] initWithFrame:NSMakeRect(0, 20, 40, 20)];
    NSScrollView *sv = [[NSScrollView alloc] initWithFrame:NSMakeRect(0, 0, 64, 64)];
    NSPopUpButton *pb = [[NSPopUpButton alloc] initWithFrame:NSMakeRect(0, 40, 40, 20) pullsDown:NO];
    NSMatrix *m = [[NSMatrix alloc] initWithFrame:NSZeroRect mode:NSRadioModeMatrix cellClass:[NSButtonCell class] numberOfRows:2 numberOfColumns:1];
    NSTabView *tv = [[NSTabView alloc] initWithFrame:NSMakeRect(0, 0, 64, 64)];
    NSTabViewItem *item = [[NSTabViewItem alloc] initWithIdentifier:@"a"];
    [b setButtonType:NSSwitchButton];
    [b setTitle:@"b"];
    [b setState:NSOnState];
    [t setStringValue:@"12"];
    [t setFont:[NSFont systemFontOfSize:[NSFont smallSystemFontSize]]];
    [sv setHasVerticalScroller:YES];
    [sv setDocumentView:t];
    [pb addItemsWithTitles:[NSArray arrayWithObjects:@"x", @"y", nil]];
    [pb selectItemAtIndex:1];
    [tv addTabViewItem:item];
    [view addSubview:b];
    [view addSubview:sv];
    [view addSubview:pb];
    if ([b state] != NSOnState || [t intValue] != 12 || [pb indexOfSelectedItem] != 1) fails++;
    if ([m numberOfRows] != 2 || [[[NSParagraphStyle defaultParagraphStyle] tabStops] count] == 0) fails++;
    (void)[[[NSSlider alloc] init] autorelease];
    (void)[[[NSProgressIndicator alloc] init] autorelease];
    (void)[[[NSSegmentedControl alloc] init] autorelease];
    (void)[[[NSSearchField alloc] init] autorelease];
    (void)[[[NSComboBox alloc] init] autorelease];
    (void)[[[NSStepper alloc] init] autorelease];
    (void)[[[NSLevelIndicator alloc] init] autorelease];
    (void)[[[NSDatePicker alloc] init] autorelease];
    (void)[[[NSSplitView alloc] init] autorelease];
    (void)[[[NSColorWell alloc] init] autorelease];
    (void)[[[NSImageView alloc] init] autorelease];
    (void)[[[NSBox alloc] init] autorelease];
    (void)[[[NSForm alloc] init] autorelease];
    (void)[[[NSSecureTextField alloc] init] autorelease];
    {
      /* The text system: storage, layout manager, container and view. */
      NSTextStorage *ts = [[NSTextStorage alloc] initWithString:@"abc"];
      NSLayoutManager *lm = [[NSLayoutManager alloc] init];
      NSTextContainer *tc = [[NSTextContainer alloc] initWithContainerSize:NSMakeSize(64, 64)];
      NSTextView *tx;
      [ts addLayoutManager:lm];
      [lm addTextContainer:tc];
      tx = [[NSTextView alloc] initWithFrame:NSMakeRect(0, 0, 64, 64) textContainer:tc];
      [ts addAttribute:NSForegroundColorAttributeName value:[NSColor redColor] range:NSMakeRange(0, 1)];
      if ([lm numberOfGlyphs] != 3 || [[tx string] length] != 3) fails++;
      (void)[@"x" sizeWithAttributes:[NSDictionary dictionaryWithObject:[NSFont userFontOfSize:12] forKey:NSFontAttributeName]];
      (void)[[NSFontManager sharedFontManager] availableFonts];
      (void)[[NSSpellChecker sharedSpellChecker] language];
      [tx release]; [tc release]; [lm release]; [ts release];
    }
    {
      /* A table with one column, an outline view and a browser. */
      NSTableView *tab = [[NSTableView alloc] initWithFrame:NSMakeRect(0, 0, 64, 64)];
      NSTableColumn *col = [[NSTableColumn alloc] initWithIdentifier:@"c"];
      NSOutlineView *ov = [[NSOutlineView alloc] initWithFrame:NSMakeRect(0, 0, 64, 64)];
      NSBrowser *br = [[NSBrowser alloc] initWithFrame:NSMakeRect(0, 0, 64, 64)];
      [[col headerCell] setStringValue:@"c"];
      [tab addTableColumn:col];
      [tab setGridStyleMask:NSTableViewSolidHorizontalGridLineMask];
      [tab reloadData];
      if ([tab numberOfColumns] != 1 || [tab columnWithIdentifier:@"c"] != 0) fails++;
      [br setMaxVisibleColumns:2];
      (void)[ov outlineTableColumn];
      [br release]; [ov release]; [col release]; [tab release];
    }
    {
      /* The panels and the print objects. They are made but not shown. */
      NSAlert *al = [[NSAlert alloc] init];
      NSPrintInfo *pi = [NSPrintInfo sharedPrintInfo];
      NSMutableData *pdf = [NSMutableData data];
      NSPrintOperation *op = [NSPrintOperation PDFOperationWithView:view insideRect:[view bounds] toData:pdf printInfo:pi];
      NSDrawer *dr = [[NSDrawer alloc] initWithContentSize:NSMakeSize(32, 32) preferredEdge:NSMinXEdge];
      [al setMessageText:@"m"];
      [al addButtonWithTitle:@"OK"];
      [al setAlertStyle:NSInformationalAlertStyle];
      if ([[al buttons] count] != 1 || [pi orientation] > NSLandscapeOrientation) fails++;
      [op setShowsPrintPanel:NO];
      [op runOperation];
      (void)[NSSavePanel savePanel];
      (void)[[NSOpenPanel openPanel] canChooseFiles];
      (void)[[NSColorPanel sharedColorPanel] color];
      (void)[NSFontPanel sharedFontPanelExists];
      (void)[NSPrinter printerNames];
      (void)[NSPageLayout pageLayout];
      (void)[NSPrintPanel printPanel];
      if (NSAppKitVersionNumber < NSAppKitVersionNumber10_0) fails++;
      [dr release]; [al release];
    }
    {
      /* Paths, shadows, colors, sounds, the status bar and the
         workspace. */
      NSBezierPath *bp = [NSBezierPath bezierPathWithOvalInRect:NSMakeRect(0, 0, 8, 8)];
      NSAffineTransform *at = [NSAffineTransform transform];
      NSShadow *sh = [[NSShadow alloc] init];
      NSFileWrapper *fw = [[NSFileWrapper alloc] initRegularFileWithContents:[NSData data]];
      [bp appendBezierPathWithRect:NSMakeRect(0, 0, 4, 4)];
      [bp setLineCapStyle:NSRoundLineCapStyle];
      [at scaleBy:2];
      [bp transformUsingAffineTransform:at];
      if ([bp isEmpty] || [bp bounds].size.width != 16 || ![fw isRegularFile]) fails++;
      [sh setShadowBlurRadius:2];
      (void)[[NSWorkspace sharedWorkspace] iconForFileType:@"txt"];
      (void)[NSColorList availableColorLists];
      (void)[NSColorSpace deviceRGBColorSpace];
      (void)[NSSound soundNamed:@"Ping"];
      (void)[[NSStatusBar systemStatusBar] thickness];
      (void)[NSHelpManager isContextHelpModeActive];
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
      [[[[NSGradient alloc] initWithStartingColor:[NSColor whiteColor] endingColor:[NSColor blackColor]] autorelease] drawInRect:NSMakeRect(0, 0, 8, 8) angle:90];
#endif
      [fw release]; [sh release];
    }
    {
      /* A document with a window controller, and a toolbar. */
      NSDocument *doc = [[NSDocument alloc] init];
      NSWindowController *wc = [[NSWindowController alloc] initWithWindow:win];
      NSToolbar *bar = [[NSToolbar alloc] initWithIdentifier:@"t"];
      NSToolbarItem *ti = [[NSToolbarItem alloc] initWithItemIdentifier:NSToolbarSpaceItemIdentifier];
      [doc addWindowController:wc];
      [doc updateChangeCount:NSChangeDone];
      if ([[doc windowControllers] count] != 1 || ![doc isDocumentEdited]) fails++;
      [doc updateChangeCount:NSChangeCleared];
      [doc removeWindowController:wc];
      [bar setDisplayMode:NSToolbarDisplayModeIconOnly];
      [ti setLabel:@"l"];
      (void)[[NSDocumentController sharedDocumentController] documents];
      [ti release]; [bar release]; [wc release]; [doc release];
    }
    {
      /* The bindings controllers. */
      NSArrayController *ac = [[NSArrayController alloc] initWithContent:[NSMutableArray array]];
      NSObjectController *oc = [[NSObjectController alloc] initWithContent:ac];
      [ac addObject:@"a"];
      if ([[ac arrangedObjects] count] != 1 || [oc content] != ac) fails++;
      [b bind:NSTitleBinding toObject:ac withKeyPath:@"selection.description" options:nil];
      [b unbind:NSTitleBinding];
      (void)[[NSUserDefaultsController sharedUserDefaultsController] values];
      (void)NSIsControllerMarker(NSNoSelectionMarker);
      [oc release]; [ac release];
    }
    {
      /* An OpenGL view, the image representations and an animation. */
      NSOpenGLPixelFormatAttribute attrs[] = {NSOpenGLPFADoubleBuffer, NSOpenGLPFADepthSize, 16, 0};
      NSOpenGLPixelFormat *pf = [[NSOpenGLPixelFormat alloc] initWithAttributes:attrs];
      NSOpenGLView *gv = [[NSOpenGLView alloc] initWithFrame:NSMakeRect(0, 0, 16, 16) pixelFormat:pf];
      NSAnimation *an = [[NSAnimation alloc] initWithDuration:0.1 animationCurve:NSAnimationLinear];
      NSCustomImageRep *cr = [[NSCustomImageRep alloc] initWithDrawSelector:@selector(description) delegate:view];
      GLint major = 0, minor = 0;
      NSOpenGLGetVersion(&major, &minor);
      [an setAnimationBlockingMode:NSAnimationNonblocking];
      if ([an duration] != 0.1 || [cr delegate] != view) fails++;
      (void)[NSPDFImageRep imageRepWithData:[NSData data]];
      (void)NSBitsPerPixelFromDepth(NSBestDepth(NSDeviceRGBColorSpace, 8, 32, NO, NULL));
      NSDisableScreenUpdates();
      NSEnableScreenUpdates();
      [cr release]; [an release]; [gv release]; [pf release];
    }
    {
      /* A token field, and the views and controllers of 10.5. */
      NSTokenField *tf = [[NSTokenField alloc] initWithFrame:NSMakeRect(0, 0, 64, 16)];
      [tf setTokenStyle:NSRoundedTokenStyle];
      [tf setCompletionDelay:0.5];
      if ([tf tokenStyle] != NSRoundedTokenStyle) fails++;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
      {
        NSViewController *vc = [[NSViewController alloc] initWithNibName:nil bundle:nil];
        NSTrackingArea *ta = [[NSTrackingArea alloc] initWithRect:NSMakeRect(0, 0, 8, 8)
            options:NSTrackingMouseEnteredAndExited | NSTrackingActiveAlways owner:view userInfo:nil];
        NSPathControl *pc = [[NSPathControl alloc] initWithFrame:NSMakeRect(0, 0, 64, 16)];
        NSCollectionView *cv = [[NSCollectionView alloc] initWithFrame:NSMakeRect(0, 0, 64, 64)];
        NSPredicateEditor *pe = [[NSPredicateEditor alloc] initWithFrame:NSMakeRect(0, 0, 64, 64)];
        [vc setView:view];
        [view addTrackingArea:ta];
        if ([[view trackingAreas] count] != 1 || [ta options] != (NSTrackingMouseEnteredAndExited | NSTrackingActiveAlways)) fails++;
        [view removeTrackingArea:ta];
        [pc setPathStyle:NSPathStyleStandard];
        [pc setURL:[NSURL fileURLWithPath:@"/tmp"]];
        [cv setMaxNumberOfRows:1];
        [pe setNestingMode:NSRuleEditorNestingModeSimple];
        [[NSAnimationContext currentContext] setDuration:0.1];
        [[NSApp dockTile] setBadgeLabel:nil];
        [pe release]; [cv release]; [pc release]; [ta release]; [vc release];
      }
#endif
      [tf release];
    }
    {
      /* A movie view, a QuickDraw view, and speech. */
      NSMovieView *mv = [[NSMovieView alloc] initWithFrame:NSMakeRect(0, 0, 16, 16)];
      NSQuickDrawView *qv = [[NSQuickDrawView alloc] initWithFrame:NSMakeRect(0, 0, 16, 16)];
      [mv setLoopMode:NSQTMovieLoopingPlayback];
      if ([mv loopMode] != NSQTMovieLoopingPlayback || [mv movie] != nil) fails++;
      (void)[NSMovie movieUnfilteredFileTypes];
      (void)[qv qdPort];
      (void)[NSColorPicker class];
      (void)[NSInputServer class];
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
      {
        NSSpeechSynthesizer *ss = [[NSSpeechSynthesizer alloc] initWithVoice:nil];
        NSSpeechRecognizer *sr = [[NSSpeechRecognizer alloc] init];
        [sr setCommands:[NSArray arrayWithObject:@"stop"]];
        (void)[NSSpeechSynthesizer attributesForVoice:[NSSpeechSynthesizer defaultVoice]];
        if (NSVoiceName == nil || [ss isSpeaking]) fails++;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
        (void)[ss objectForProperty:NSSpeechRateProperty error:NULL];
        [ss stopSpeakingAtBoundary:NSSpeechWordBoundary];
#endif
        [sr release]; [ss release];
      }
#endif
      [qv release]; [mv release];
    }
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1020
    {
      /* Accessibility. */
      id role = [view accessibilityAttributeValue:NSAccessibilityRoleAttribute];
      if (NSAccessibilityUnignoredAncestor(view) == nil && role == nil) fails++;
      (void)NSAccessibilityUnignoredChildren([NSArray array]);
      NSAccessibilityPostNotification(view, NSAccessibilityValueChangedNotification);
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
      (void)NSAccessibilityRoleDescription(NSAccessibilityButtonRole, nil);
      (void)NSAccessibilityActionDescription(NSAccessibilityPressAction);
#endif
    }
#endif
    /* The scripting methods. */
    (void)[NSApp orderedDocuments];
    (void)[win isZoomable];
    (void)[win orderedIndex];
    /* Exceptions, notifications and pasteboard functions. */
    if (NSAbortModalException == nil || NSMenuDidAddItemNotification == nil || NSImageCompressionFactor == nil) fails++;
    if (![NSGetFileType(NSCreateFilenamePboardType(@"txt")) isEqualToString:@"txt"]) fails++;
    (void)NSGraphicsContextPDFFormat;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1020
    (void)NSApplicationLoad();
#endif
    /* The notifications of views and windows, the old print keys, the
       interface style and the old classes. */
    if (NSViewFrameDidChangeNotification == nil || NSWindowDidExposeNotification == nil || NSPrintFormName == nil) fails++;
    (void)NSInterfaceStyleForKey(NSInterfaceStyleDefault, view);
    (void)[NSMenuView menuBarHeight];
    (void)[NSSimpleHorizontalTypesetter class];
    (void)[NSNibControlConnector class];
    (void)[NSPersistentDocument class];
    (void)NSHelpAnchorErrorKey;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
    (void)[NSImage imageNamed:NSImageNameInfo];
    (void)NSAnimationTriggerOrderIn;
    (void)NSGrammarRange;
    (void)NSURLProtectionSpaceHTTP;
    (void)NSFullScreenModeAllScreens;
    (void)NSAllRomanInputSourcesLocaleIdentifier;
#endif
    [item release]; [tv release]; [m release]; [pb release]; [sv release]; [t release]; [b release];
  }
  [win close];
  [view release];
  [pool release];
  return fails;
}
