/*
 * QTKit.h: the umbrella header of QTKit for macOS 10.12 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 *
 * From macOS 10.12, the SDK declares only QTMovieModernizer, which
 * converts old QuickTime movies to a modern format. The other classes of
 * QTKit are in the library, but the SDK does not declare them. Use
 * AVFoundation in their place.
 */
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTMovieModernizer.h>
