/*
 * tkMacOSX.h: the Mac OS X (Aqua) interface of Tk 8.4: the types of the
 * embedding callbacks and the platform functions of tkPlatDecls.h.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Tk interface (Tk_MacOSXSetEmbedHandler and
 * the MAC_OSX_TK part of the platform stubs table).
 */
#ifndef _TKMAC
#define _TKMAC

#ifndef MAC_OSX_TK
#define MAC_OSX_TK 1
#endif

#include <Carbon/Carbon.h>
#include "tk.h"

/*
 * The internal window record of Tk. tkInt.h defines it; the platform
 * functions only take a pointer to it.
 */
#ifndef _TKINT
typedef struct TkWindow TkWindow;
#endif

/*
 * The callbacks of an application that embeds Tk windows in its own
 * windows (Tk_MacOSXSetEmbedHandler).
 */
typedef int (Tk_MacOSXEmbedRegisterWinProc) (int winID, Tk_Window window);
typedef GWorldPtr (Tk_MacOSXEmbedGetGrafPortProc) (Tk_Window window);
typedef int (Tk_MacOSXEmbedMakeContainerExistProc) (Tk_Window window);
typedef void (Tk_MacOSXEmbedGetClipProc) (Tk_Window window, RgnHandle rgn);
typedef void (Tk_MacOSXEmbedGetOffsetInParentProc) (Tk_Window window,
                                                    Point *ulCorner);

#include "tkPlatDecls.h"

#endif /* _TKMAC */
