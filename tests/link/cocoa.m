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
  [win close];
  [view release];
  [pool release];
  return fails;
}
