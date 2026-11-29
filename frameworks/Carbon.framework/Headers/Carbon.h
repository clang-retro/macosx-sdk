/*
 * Carbon.h: the umbrella header of the Carbon framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 *
 * Carbon holds these frameworks of this SDK: HIToolbox (windows, menus,
 * controls, dialogs, events and the other parts of the human interface
 * toolbox) and NavigationServices (the open and save dialogs). It
 * includes Core Services and ApplicationServices first, as Apple's
 * header does. Include this header, not the headers of a framework in
 * Carbon: clang finds a framework in an umbrella framework only from a
 * header of the umbrella.
 */
#ifndef __CARBON__
#define __CARBON__

#include <CoreServices/CoreServices.h>
#include <ApplicationServices/ApplicationServices.h>

#include <HIToolbox/HIToolbox.h>
#include <NavigationServices/NavigationServices.h>

#endif /* __CARBON__ */
