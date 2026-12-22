/*
 * Carbon.h: the umbrella header of the Carbon framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 *
 * Carbon holds these frameworks of this SDK: HIToolbox (windows, menus,
 * controls, dialogs, events and the other parts of the human interface
 * toolbox), CarbonSound (the Sound Manager), OpenScripting (the Open
 * Scripting Architecture and AppleScript), Print (the print dialogs),
 * NavigationServices (the open and save dialogs), CommonPanels (the
 * color picker, the font panel and the NSL dialog), HTMLRendering,
 * SpeechRecognition, SecurityHI (the keychain and certificate dialogs
 * and URL Access), Help (Apple Help), ImageCapture (cameras and
 * scanners) and Ink (handwriting, 10.3 and later). It includes Core
 * Services and ApplicationServices first, as Apple's
 * header does. Include this header, not the headers of a framework in
 * Carbon: clang finds a framework in an umbrella framework only from a
 * header of the umbrella.
 */
#ifndef __CARBON__
#define __CARBON__

#include <CoreServices/CoreServices.h>
#include <ApplicationServices/ApplicationServices.h>

#include <HIToolbox/HIToolbox.h>
/* From macOS 10.14, some frameworks of Carbon have no x86_64 library, and
 * the SDK has no headers for them. */
#if __has_include(<CarbonSound/CarbonSound.h>)
#include <CarbonSound/CarbonSound.h>
#endif
#if __has_include(<OpenScripting/OpenScripting.h>)
#include <OpenScripting/OpenScripting.h>
#endif
#if __has_include(<Print/Print.h>)
#include <Print/Print.h>
#endif
#if __has_include(<NavigationServices/NavigationServices.h>)
#include <NavigationServices/NavigationServices.h>
#endif
#if __has_include(<CommonPanels/CommonPanels.h>)
#include <CommonPanels/CommonPanels.h>
#endif
#if __has_include(<HTMLRendering/HTMLRendering.h>)
#include <HTMLRendering/HTMLRendering.h>
#endif
#if __has_include(<SpeechRecognition/SpeechRecognition.h>)
#include <SpeechRecognition/SpeechRecognition.h>
#endif
#if __has_include(<SecurityHI/SecurityHI.h>)
#include <SecurityHI/SecurityHI.h>
#endif
#if __has_include(<Help/Help.h>)
#include <Help/Help.h>
#endif
#if __has_include(<ImageCapture/ImageCapture.h>)
#include <ImageCapture/ImageCapture.h>
#endif
/* Ink is in Mac OS X 10.3 and later. */
#if __has_include(<Ink/Ink.h>)
#include <Ink/Ink.h>
#endif

#endif /* __CARBON__ */
