/*
 * DrawSprocket.h: DrawSprocket, the full-screen display contexts of
 * games: finding and reserving a display mode, page flipping, gamma
 * fades and color tables.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published DrawSprocket documentation. The error codes
 * (kDSpNotInitializedErr and the others) are in MacErrors.h.
 */
#ifndef __DRAWSPROCKET__
#define __DRAWSPROCKET__

#include <AvailabilityMacros.h>
#include <Carbon/Carbon.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma pack(push, 2)

/* The bit depths of a display or a back buffer. */
enum {
  kDSpDepthMask_1               = 1 << 0,
  kDSpDepthMask_2               = 1 << 1,
  kDSpDepthMask_4               = 1 << 2,
  kDSpDepthMask_8               = 1 << 3,
  kDSpDepthMask_16              = 1 << 4,
  kDSpDepthMask_32              = 1 << 5,
  kDSpDepthMask_All             = -1L
};
typedef OptionBits DSpDepthMask;

/* How much a context needs color. */
enum {
  kDSpColorNeeds_DontCare       = 0L,
  kDSpColorNeeds_Request        = 1L,
  kDSpColorNeeds_Require        = 2L
};
typedef UInt32 DSpColorNeeds;

/* The states of a context. */
enum {
  kDSpContextState_Active       = 0L,
  kDSpContextState_Paused       = 1L,
  kDSpContextState_Inactive     = 2L
};
typedef UInt32 DSpContextState;

/* The options of a context. */
enum {
  kDSpContextOption_QD3DAccel   = 1 << 0,
  kDSpContextOption_PageFlip    = 1 << 1,
  kDSpContextOption_DontSyncVBL = 1 << 2,
  kDSpContextOption_Stereoscopic = 1 << 3
};
typedef OptionBits DSpContextOption;

/* The kinds of a back buffer. */
enum {
  kDSpBufferKind_Normal         = 0
};
typedef UInt32 DSpBufferKind;

/* A display context. */
typedef struct OpaqueDSpContextReference *DSpContextReference;
typedef const struct OpaqueDSpContextReference *DSpContextReferenceConst;

/* The function that DSpContext_SwapBuffers calls while the swap waits. */
typedef CALLBACK_API_C(Boolean, DSpCallbackProcPtr)(DSpContextReference inContext,
                                                   void *inRefCon);

/* The attributes of a context. */
struct DSpContextAttributes {
  Fixed               frequency;
  UInt32              displayWidth;
  UInt32              displayHeight;
  UInt32              reserved1;
  UInt32              reserved2;
  UInt32              colorNeeds;
  CTabHandle          colorTable;
  OptionBits          contextOptions;
  OptionBits          backBufferDepthMask;
  OptionBits          displayDepthMask;
  UInt32              backBufferBestDepth;
  UInt32              displayBestDepth;
  UInt32              pageCount;
  char                filler[3];
  Boolean             gameMustConfirmSwitch;
  UInt32              reserved3[4];
};
typedef struct DSpContextAttributes DSpContextAttributes;
typedef DSpContextAttributes *DSpContextAttributesPtr;

#pragma pack(pop)

/* Start up and shut down DrawSprocket. */
extern OSStatus DSpStartup(void);
extern OSStatus DSpShutdown(void);
extern NumVersion DSpGetVersion(void);

/* Find contexts. */
extern OSStatus DSpGetFirstContext(DisplayIDType inDisplayID, DSpContextReference *outContext);
extern OSStatus DSpGetNextContext(DSpContextReference inCurrentContext,
                                  DSpContextReference *outContext);
extern OSStatus DSpGetCurrentContext(DisplayIDType inDisplayID, DSpContextReference *outContext);
extern OSStatus DSpFindBestContext(DSpContextAttributesPtr inDesiredAttributes,
                                   DSpContextReference *outContext);
extern OSStatus DSpFindBestContextOnDisplayID(DSpContextAttributesPtr inDesiredAttributes,
                                              DSpContextReference *outContext,
                                              DisplayIDType inDisplayID);
extern OSStatus DSpFindContextFromPoint(Point inGlobalPoint, DSpContextReference *outContext);

/* Reserve, release and change contexts. */
extern OSStatus DSpContext_Reserve(DSpContextReference inContext,
                                   DSpContextAttributesPtr inDesiredAttributes);
extern OSStatus DSpContext_Queue(DSpContextReference inParentContext,
                                 DSpContextReference inChildContext,
                                 DSpContextAttributesPtr inDesiredAttributes);
extern OSStatus DSpContext_Switch(DSpContextReference inOldContext,
                                  DSpContextReference inNewContext);
extern OSStatus DSpContext_Release(DSpContextReference inContext);
extern OSStatus DSpContext_Dispose(DSpContextReference inContext);
extern OSStatus DSpContext_GetAttributes(DSpContextReferenceConst inContext,
                                         DSpContextAttributesPtr outAttributes);
extern OSStatus DSpContext_SetState(DSpContextReference inContext, DSpContextState inState);
extern OSStatus DSpContext_GetState(DSpContextReferenceConst inContext, DSpContextState *outState);
extern OSStatus DSpContext_IsBusy(DSpContextReferenceConst inContext, Boolean *outBusyFlag);
extern OSStatus DSpContext_GetDisplayID(DSpContextReferenceConst inContext,
                                        DisplayIDType *outDisplayID);
extern OSStatus DSpContext_GetMonitorFrequency(DSpContextReferenceConst inContext,
                                               Fixed *outFrequency);
extern OSStatus DSpContext_GlobalToLocal(DSpContextReferenceConst inContext, Point *ioPoint);
extern OSStatus DSpContext_LocalToGlobal(DSpContextReferenceConst inContext, Point *ioPoint);

/* Gamma fades. */
extern OSStatus DSpContext_FadeGammaOut(DSpContextReference inContext,
                                        RGBColor *inZeroIntensityColor);
extern OSStatus DSpContext_FadeGammaIn(DSpContextReference inContext,
                                       RGBColor *inZeroIntensityColor);
extern OSStatus DSpContext_FadeGamma(DSpContextReference inContext,
                                     SInt32 inPercentOfOriginalIntensity,
                                     RGBColor *inZeroIntensityColor);

/* Buffers and color tables. */
extern OSStatus DSpContext_SwapBuffers(DSpContextReference inContext,
                                       DSpCallbackProcPtr inBusyProc, void *inUserRefCon);
extern OSStatus DSpContext_GetBackBuffer(DSpContextReference inContext,
                                         DSpBufferKind inBufferKind, CGrafPtr *outBackBuffer);
extern OSStatus DSpContext_GetFrontBuffer(DSpContextReferenceConst inContext,
                                          CGrafPtr *outFrontBuffer);
extern OSStatus DSpContext_SetCLUTEntries(DSpContextReference inContext,
                                          const ColorSpec *inEntries,
                                          UInt16 inStartingEntry, UInt16 inLastEntry);
extern OSStatus DSpContext_GetCLUTEntries(DSpContextReferenceConst inContext,
                                          ColorSpec *outEntries,
                                          UInt16 inStartingEntry, UInt16 inLastEntry);

/* Events, the mouse and the other settings. */
extern OSStatus DSpProcessEvent(EventRecord *inEvent, Boolean *outEventWasProcessed);
extern OSStatus DSpGetMouse(Point *outGlobalPoint);
extern OSStatus DSpSetBlankingColor(const RGBColor *inRGBColor);
extern OSStatus DSpSetDebugMode(Boolean inDebugMode);

#ifdef __cplusplus
}
#endif

#endif /* __DRAWSPROCKET__ */
