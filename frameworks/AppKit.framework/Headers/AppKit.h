/*
 * AppKit.h: includes all Application Kit headers of this SDK.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 *
 * These headers are written from the published Application Kit
 * programming interface. They hold a subset of the classes and
 * functions of AppKit for Mac OS X 10.0 to 10.5: the application, its
 * windows, views, events, menus, cursors, images, colors, the
 * pasteboard, drag and drop and input methods.
 */
#import <Foundation/Foundation.h>
#import <ApplicationServices/ApplicationServices.h>

#import <AppKit/AppKitDefines.h>
#import <AppKit/NSGraphics.h>
#import <AppKit/NSResponder.h>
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
