/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/TextEdit*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __TEXTEDIT__
#define __TEXTEDIT__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct TERec TERec;
typedef struct StyleRun StyleRun;
typedef struct STElement STElement;
typedef struct LHElement LHElement;
typedef struct TextStyle TextStyle;
typedef struct ScrpSTElement ScrpSTElement;
typedef struct StScrpRec StScrpRec;
typedef struct NullSTRec NullSTRec;
typedef struct TEStyleRec TEStyleRec;

typedef TERec *TEPtr;

typedef Boolean (*TEClickLoopProcPtr)(TEPtr pTE);
typedef TEClickLoopProcPtr TEClickLoopUPP;
extern TEClickLoopUPP NewTEClickLoopUPP(TEClickLoopProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTEClickLoopUPP(TEClickLoopUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeTEClickLoopUPP(TEPtr pTE, TEClickLoopUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef short (*TEDoTextProcPtr)(TEPtr pTE, unsigned short firstChar, unsigned short lastChar, short selector);
typedef TEDoTextProcPtr TEDoTextUPP;
extern TEDoTextUPP NewTEDoTextUPP(TEDoTextProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTEDoTextUPP(TEDoTextUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern short InvokeTEDoTextUPP(TEPtr pTE, unsigned short firstChar, unsigned short lastChar, short selector, TEDoTextUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*TERecalcProcPtr)(TEPtr pTE, unsigned short changeLength, unsigned short *lineStart, unsigned short *firstChar, unsigned short *lastChar);
typedef TERecalcProcPtr TERecalcUPP;
extern TERecalcUPP NewTERecalcUPP(TERecalcProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTERecalcUPP(TERecalcUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeTERecalcUPP(TEPtr pTE, unsigned short changeLength, unsigned short *lineStart, unsigned short *firstChar, unsigned short *lastChar, TERecalcUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*TEFindWordProcPtr)(TEPtr pTE, unsigned short currentPos, short caller, unsigned short *wordStart, unsigned short *wordEnd);
typedef TEFindWordProcPtr TEFindWordUPP;
extern TEFindWordUPP NewTEFindWordUPP(TEFindWordProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTEFindWordUPP(TEFindWordUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeTEFindWordUPP(TEPtr pTE, unsigned short currentPos, short caller, unsigned short *wordStart, unsigned short *wordEnd, TEFindWordUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*HighHookProcPtr)(const Rect *r, TEPtr pTE);
typedef HighHookProcPtr HighHookUPP;
extern HighHookUPP NewHighHookUPP(HighHookProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeHighHookUPP(HighHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeHighHookUPP(const Rect *r, TEPtr pTE, HighHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*EOLHookProcPtr)(char theChar, TEPtr pTE);
typedef EOLHookProcPtr EOLHookUPP;
extern EOLHookUPP NewEOLHookUPP(EOLHookProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeEOLHookUPP(EOLHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeEOLHookUPP(char theChar, TEPtr pTE, EOLHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*CaretHookProcPtr)(const Rect *r, TEPtr pTE);
typedef CaretHookProcPtr CaretHookUPP;
extern CaretHookUPP NewCaretHookUPP(CaretHookProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCaretHookUPP(CaretHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeCaretHookUPP(const Rect *r, TEPtr pTE, CaretHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef unsigned short (*WidthHookProcPtr)(unsigned short textLen, unsigned short textOffset, void *textBufferPtr, TEPtr pTE);
typedef WidthHookProcPtr WidthHookUPP;
extern WidthHookUPP NewWidthHookUPP(WidthHookProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeWidthHookUPP(WidthHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern unsigned short InvokeWidthHookUPP(unsigned short textLen, unsigned short textOffset, void *textBufferPtr, TEPtr pTE, WidthHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef unsigned short (*TextWidthHookProcPtr)(unsigned short textLen, unsigned short textOffset, void *textBufferPtr, TEPtr pTE);
typedef TextWidthHookProcPtr TextWidthHookUPP;
extern TextWidthHookUPP NewTextWidthHookUPP(TextWidthHookProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTextWidthHookUPP(TextWidthHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern unsigned short InvokeTextWidthHookUPP(unsigned short textLen, unsigned short textOffset, void *textBufferPtr, TEPtr pTE, TextWidthHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef unsigned short (*NWidthHookProcPtr)(unsigned short styleRunLen, unsigned short styleRunOffset, short slop, short direction, void *textBufferPtr, short *lineStart, TEPtr pTE);
typedef NWidthHookProcPtr NWidthHookUPP;
extern NWidthHookUPP NewNWidthHookUPP(NWidthHookProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeNWidthHookUPP(NWidthHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern unsigned short InvokeNWidthHookUPP(unsigned short styleRunLen, unsigned short styleRunOffset, short slop, short direction, void *textBufferPtr, short *lineStart, TEPtr pTE, NWidthHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef TEPtr *TEHandle;

typedef void (*DrawHookProcPtr)(unsigned short textOffset, unsigned short drawLen, void *textBufferPtr, TEPtr pTE, TEHandle hTE);
typedef DrawHookProcPtr DrawHookUPP;
extern DrawHookUPP NewDrawHookUPP(DrawHookProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDrawHookUPP(DrawHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDrawHookUPP(unsigned short textOffset, unsigned short drawLen, void *textBufferPtr, TEPtr pTE, TEHandle hTE, DrawHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*HitTestHookProcPtr)(unsigned short styleRunLen, unsigned short styleRunOffset, unsigned short slop, void *textBufferPtr, TEPtr pTE, TEHandle hTE, unsigned short *pixelWidth, unsigned short *charOffset, Boolean *pixelInChar);
typedef HitTestHookProcPtr HitTestHookUPP;
extern HitTestHookUPP NewHitTestHookUPP(HitTestHookProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeHitTestHookUPP(HitTestHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeHitTestHookUPP(unsigned short styleRunLen, unsigned short styleRunOffset, unsigned short slop, void *textBufferPtr, TEPtr pTE, TEHandle hTE, unsigned short *pixelWidth, unsigned short *charOffset, Boolean *pixelInChar, HitTestHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle TEGetScrapHandle(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TESetScrapHandle(Handle value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr TEGetHiliteRgn(RgnHandle region, TEHandle hTE) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TEDoTextUPP TEGetDoTextHook(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TESetDoTextHook(TEDoTextUPP value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TERecalcUPP TEGetRecalcHook(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TESetRecalcHook(TERecalcUPP value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TEFindWordUPP TEGetFindWordHook(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TESetFindWordHook(TEFindWordUPP value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    teFlushDefault = 0,
    teCenter = 1,
    teFlushRight = -1,
    teFlushLeft = -2,
};

enum {
    teJustLeft = 0,
    teJustCenter = 1,
    teJustRight = -1,
    teForceLeft = -2,
};

enum {
    doFont = 1,
    doFace = 2,
    doSize = 4,
    doColor = 8,
    doAll = 15,
    addSize = 16,
    doToggle = 32,
};

enum {
    teFind = 0,
    teHilite = 1,
    teDraw = -1,
    teCaret = -2,
};

enum {
    caret_vis = -1,
    caret_invis = 255,
    hilite_vis = 0,
};

enum {
    teFAutoScroll = 0,
    teFTextBuffering = 1,
    teFOutlineHilite = 2,
    teFInlineInput = 3,
    teFUseTextServices = 4,
};

enum {
    teBitClear = 0,
    teBitSet = 1,
    teBitTest = -1,
};

struct TERec {
    Rect destRect;
    Rect viewRect;
    Rect selRect;
    SInt16 lineHeight;
    SInt16 fontAscent;
    Point selPoint;
    SInt16 selStart;
    SInt16 selEnd;
    SInt16 active;
    ProcPtr wordBreak;
    ProcPtr clikLoop;
#if __LP64__
    long clickTime;
#else
    SInt32 clickTime;
#endif
    SInt16 clickLoc;
#if __LP64__
    long caretTime;
#else
    SInt32 caretTime;
#endif
    SInt16 caretState;
    SInt16 just;
    SInt16 teLength;
    Handle hText;
#if __LP64__
    int recalBack;
#else
    SInt16 recalBack;
#endif
#if __LP64__
    int recalLines;
#else
    SInt16 recalLines;
#endif
    SInt16 clikStuff;
    SInt16 crOnly;
    SInt16 txFont;
    Style txFace;
    Byte filler;
    SInt16 txMode;
    SInt16 txSize;
    GrafPtr inPort;
    ProcPtr highHook;
    ProcPtr caretHook;
    SInt16 nLines;
    SInt16 lineStarts[16001];
};

struct StyleRun {
    SInt16 startChar;
    SInt16 styleIndex;
};

struct STElement {
    SInt16 stCount;
    SInt16 stHeight;
    SInt16 stAscent;
    SInt16 stFont;
    Style stFace;
    Byte filler;
    SInt16 stSize;
    RGBColor stColor;
};

typedef STElement TEStyleTable[1];

typedef STElement *STPtr;

typedef STPtr *STHandle;

struct LHElement {
    SInt16 lhHeight;
    SInt16 lhAscent;
};

typedef LHElement LHTable[1];

typedef LHElement *LHPtr;

typedef LHPtr *LHHandle;

struct TextStyle {
    SInt16 tsFont;
    Style tsFace;
    Byte filler;
    SInt16 tsSize;
    RGBColor tsColor;
};

struct ScrpSTElement {
    SInt32 scrpStartChar;
    SInt16 scrpHeight;
    SInt16 scrpAscent;
    SInt16 scrpFont;
    Style scrpFace;
    Byte filler;
    SInt16 scrpSize;
    RGBColor scrpColor;
};

typedef ScrpSTElement ScrpSTTable[1601];

struct StScrpRec {
    SInt16 scrpNStyles;
    ScrpSTTable scrpStyleTab;
};

typedef StScrpRec *StScrpPtr;

typedef StScrpPtr *StScrpHandle;

#if !__LP64__
struct NullSTRec {
    SInt32 TEReserved;
    StScrpHandle nullScrap;
};
#endif

typedef NullSTRec *NullSTPtr;

typedef NullSTPtr *NullSTHandle;

struct TEStyleRec {
    SInt16 nRuns;
    SInt16 nStyles;
    STHandle styleTab;
    LHHandle lhTab;
#if __LP64__
    long teRefCon;
#else
    SInt32 teRefCon;
#endif
    NullSTHandle nullStyle;
    StyleRun runs[8001];
};

typedef TEStyleRec *TEStylePtr;

typedef TEStylePtr *TEStyleHandle;

typedef Byte Chars[1];

typedef Byte *CharsPtr;

typedef Byte **CharsHandle;

extern void TESetText(Ptr p, SInt32 ln, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CharsHandle TEGetText(TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TESetAlignment(SInt16 j, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEUpdate(const Rect *r, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TETextBox(Ptr p, SInt32 ln, const Rect *r, SInt16 j) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEScroll(SInt16 dh, SInt16 dv, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEKey(CharParameter thec, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TECopy(TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TECut(TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEPaste(TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEDelete(TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEInsert(Ptr p, SInt32 ln, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEPinScroll(SInt16 dh, SInt16 dv, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TESelView(TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEAutoView(Boolean autoflag, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TEHandle TEStyleNew(const Rect *dst, const Rect *view) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TESetStyleHandle(TEStyleHandle theHandle, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TEStyleHandle TEGetStyleHandle(TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern StScrpHandle TEGetStyleScrapHandle(TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEStyleInsert(Ptr text, SInt32 length, StScrpHandle hST, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 TEGetOffset(Point pt, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 TEGetPoint(SInt16 offset, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 TEGetHeight(SInt32 endLine, SInt32 startLine, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEGetStyle(SInt16 offset, TextStyle *theStyle, SInt16 *lineHeight, SInt16 *fontAscent, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEStylePaste(TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TESetStyle(SInt16 mode, TextStyle *newStyle, Boolean redraw, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEReplaceStyle(SInt16 mode, TextStyle *oldStyle, TextStyle *newStyle, Boolean redraw, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean TEContinuousStyle(SInt16 *modep, TextStyle *thestyle, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEUseStyleScrap(SInt32 start, SInt32 stop, StScrpHandle newstyles, Boolean redraw, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TECustomHook(SInt16 sel, ProcPtr *addr, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 TENumStyles(SInt32 start, SInt32 stop, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TEHandle TENew(const Rect *dst, const Rect *view) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEDispose(TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEIdle(TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEClick(Point p, Boolean ext, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TESetSelect(SInt32 start, SInt32 stop, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEActivate(TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TEDeactivate(TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TESetClickLoop(ProcPtr cp, TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TECalText(TEHandle teh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr TEFromScrap(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr TEToScrap(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle TEScrapHandle(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 TEGetScrapLength(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TESetScrapLength(SInt32 ln) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 TEFeatureFlag(SInt16 feature, SInt16 action, TEHandle te) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __TEXTEDIT__ */
