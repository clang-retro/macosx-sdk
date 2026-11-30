// Uses AppKit, Foundation, CoreGraphics and OpenGL.
#import <Cocoa/Cocoa.h>
#include <OpenGL/gl.h>

// Make the application object, a rectangle and a string, and call OpenGL.
int main(void) {
  NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
  NSApplication *app = [NSApplication sharedApplication];
  NSRect r = NSMakeRect(0, 0, 640, 480);
  CGRect c = NSRectToCGRect(r);
  NSString *s = [NSString stringWithFormat:@"%ld", (long)NSWidth(r)];
  _Static_assert(sizeof(NSInteger) == 8 && sizeof(CGFloat) == 8, "LP64");
  NSLog(@"%@ %@ %f", app, s, c.size.height);
  glFlush();
  [pool release];
  return 0;
}
