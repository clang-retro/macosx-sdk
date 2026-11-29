/*
 * ApplicationServices.h: the umbrella header of the ApplicationServices
 * framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 *
 * ApplicationServices holds these frameworks of this SDK: CoreGraphics
 * (Quartz 2D), ATS (fonts), ColorSync, QD (QuickDraw), AE (Apple
 * events), LaunchServices (open documents and applications, Uniform Type
 * Identifiers), HIServices (the Process Manager, icons and other
 * services of the human interface), PrintCore (the Carbon Printing
 * Manager), SpeechSynthesis, LangAnalysis (the Language Analysis and
 * Dictionary Managers), FindByContent (to 10.4), ImageIO (image sources and destinations,
 * 10.4 and later) and CoreText (text layout, 10.5 and later). It includes Core Services first, as
 * Apple's header does. Include this header, not the headers of a
 * framework in ApplicationServices: clang finds a framework in an
 * umbrella framework only from a header of the umbrella.
 */
#ifndef __APPLICATIONSERVICES__
#define __APPLICATIONSERVICES__

#include <CoreServices/CoreServices.h>
#include <CoreGraphics/CoreGraphics.h>

/* AE and LaunchServices moved to Core Services in Mac OS X 10.5. Then
   CoreServices.h has them. */
#if !defined(__has_include) || __has_include(<AE/AE.h>)
#include <AE/AE.h>
#endif
#if !defined(__has_include) || __has_include(<LaunchServices/LaunchServices.h>)
#include <LaunchServices/LaunchServices.h>
#endif
#include <ATS/ATS.h>
#include <ColorSync/ColorSync.h>
#include <QD/QD.h>
/* Mac OS X 10.0 and 10.1 have no HIServices framework. */
#if !defined(__has_include) || __has_include(<HIServices/HIServices.h>)
#include <HIServices/HIServices.h>
#endif
#include <PrintCore/PrintCore.h>
#include <SpeechSynthesis/SpeechSynthesis.h>
#include <LangAnalysis/LangAnalysis.h>
/* Mac OS X 10.5 has no FindByContent framework. */
#if !defined(__has_include) || __has_include(<FindByContent/FindByContent.h>)
#include <FindByContent/FindByContent.h>
#endif
/* Image I/O is in Mac OS X 10.4 and later. */
#if !defined(__has_include) || __has_include(<ImageIO/ImageIO.h>)
#include <ImageIO/ImageIO.h>
#endif
/* Core Text is public in Mac OS X 10.5 and later. Mac OS X 10.4 has a
   private framework of the same name. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 && \
    (!defined(__has_include) || __has_include(<CoreText/CoreText.h>))
#include <CoreText/CoreText.h>
#endif

#endif
