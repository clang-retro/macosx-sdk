/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QD/Quickdraw*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __QUICKDRAW__
#define __QUICKDRAW__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <CoreGraphics/CoreGraphics.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct ITab ITab;
typedef struct GDevice GDevice;
typedef struct SProcRec SProcRec;
typedef struct CProcRec CProcRec;
typedef struct ColorInfo ColorInfo;
typedef struct Palette Palette;
typedef struct ReqListRec ReqListRec;
typedef struct OpenCPicParams OpenCPicParams;
typedef struct CommonSpec CommonSpec;
typedef struct FontSpec FontSpec;
typedef struct PictInfo PictInfo;
typedef struct CustomXFerRec CustomXFerRec;
typedef struct BitMap BitMap;
typedef struct Pattern Pattern;
typedef struct Cursor Cursor;
typedef struct Polygon Polygon;
typedef struct FontInfo FontInfo;
typedef struct QDProcs QDProcs;
typedef struct Picture Picture;
typedef struct PenState PenState;
typedef struct RGBColor RGBColor;
typedef struct HSVColor HSVColor;
typedef struct HSLColor HSLColor;
typedef struct CMYColor CMYColor;
typedef struct ColorSpec ColorSpec;
typedef struct ColorTable ColorTable;
typedef struct CQDProcs CQDProcs;
typedef struct PixMapExtension PixMapExtension;
typedef struct PixMap PixMap;
typedef struct PixPat PixPat;
typedef struct CCrsr CCrsr;
typedef struct MatchRec MatchRec;

enum {
    minSeed = 1024,
};

struct ITab {
    SInt32 iTabSeed;
    SInt16 iTabRes;
    UInt8 iTTable[1];
};

typedef ITab *ITabPtr;

typedef ITabPtr *ITabHandle;

typedef GDevice *GDPtr;

typedef GDPtr GDevicePtr;

typedef GDevicePtr *GDHandle;

typedef SProcRec *SProcPtr;

typedef SProcPtr *SProcHndl;

struct SProcRec {
    SProcHndl nxtSrch;
    ProcPtr srchProc;
};

typedef CProcRec *CProcPtr;

typedef CProcPtr *CProcHndl;

struct CProcRec {
    CProcHndl nxtComp;
    ProcPtr compProc;
};

typedef void (*DeviceLoopDrawingProcPtr)(SInt16 depth, SInt16 deviceFlags, GDHandle targetDevice, SInt32 userData);
typedef DeviceLoopDrawingProcPtr DeviceLoopDrawingUPP;
extern DeviceLoopDrawingUPP NewDeviceLoopDrawingUPP(DeviceLoopDrawingProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDeviceLoopDrawingUPP(DeviceLoopDrawingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDeviceLoopDrawingUPP(SInt16 depth, SInt16 deviceFlags, GDHandle targetDevice, SInt32 userData, DeviceLoopDrawingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef PixMap *PixMapPtr;

typedef PixMapPtr *PixMapHandle;

struct GDevice {
    SInt16 gdRefNum;
    SInt16 gdID;
    SInt16 gdType;
    ITabHandle gdITable;
    SInt16 gdResPref;
    SProcHndl gdSearchProc;
    CProcHndl gdCompProc;
    SInt16 gdFlags;
    PixMapHandle gdPMap;
    SInt32 gdRefCon;
    GDHandle gdNextGD;
    Rect gdRect;
    SInt32 gdMode;
    SInt16 gdCCBytes;
    SInt16 gdCCDepth;
    Handle gdCCXData;
    Handle gdCCXMask;
#if __LP64__
    long gdReserved;
#else
    SInt32 gdReserved;
#endif
};

typedef UInt32 DeviceLoopFlags;

enum {
    singleDevices = 1 << 0,
    dontMatchSeeds = 1 << 1,
    allDevices = 1 << 2,
};

struct RGBColor {
    UInt16 red;
    UInt16 green;
    UInt16 blue;
};

struct ColorInfo {
    RGBColor ciRGB;
    SInt16 ciUsage;
    SInt16 ciTolerance;
    SInt16 ciFlags;
    SInt32 ciPrivate;
};

typedef struct OpaqueGrafPtr *GrafPtr;

struct Palette {
    SInt16 pmEntries;
#if !__LP64__
    GrafPtr pmWindow;
#endif
#if !__LP64__
    SInt16 pmPrivate;
#endif
#if !__LP64__
    SInt32 pmDevices;
#endif
#if !__LP64__
    Handle pmSeeds;
#endif
#if __LP64__
    short pmDataFields[7];
#endif
    ColorInfo pmInfo[1];
};

typedef Palette *PalettePtr;

enum {
    CI_USAGE_TYPE_BITS = 15,
};

typedef enum {
    pmCourteous = 0,
    pmDithered = 1,
    pmTolerant = 2,
    pmAnimated = 4,
    pmExplicit = 8,
    pmInhibitG2 = 256,
    pmInhibitC2 = 512,
    pmInhibitG4 = 1024,
    pmInhibitC4 = 2048,
    pmInhibitG8 = 4096,
    pmInhibitC8 = 8192,
} pmColorUsage;

typedef enum {
    pmNoUpdates = 32768,
    pmBkUpdates = 40960,
    pmFgUpdates = 49152,
    pmAllUpdates = 57344,
} pmUpdates;

typedef PalettePtr *PaletteHandle;

typedef SInt32 GWorldFlags;

typedef GrafPtr CGrafPtr;

typedef CGrafPtr GWorldPtr;

struct ReqListRec {
    SInt16 reqLSize;
    SInt16 reqLData[1];
};

struct OpenCPicParams {
    Rect srcRect;
    Fixed hRes;
    Fixed vRes;
    SInt16 version;
    SInt16 reserved1;
    SInt32 reserved2;
};

struct CommonSpec {
    SInt16 count;
    SInt16 ID;
};

typedef CommonSpec CommentSpec;

typedef CommentSpec *CommentSpecPtr;

typedef CommentSpecPtr *CommentSpecHandle;

struct FontSpec {
    SInt16 pictFontID;
    SInt16 sysFontID;
#if __LP64__
    long size[4];
#else
    SInt32 size[4];
#endif
    SInt16 style;
#if __LP64__
    long nameOffset;
#else
    SInt32 nameOffset;
#endif
};

typedef FontSpec *FontSpecPtr;

typedef FontSpecPtr *FontSpecHandle;

typedef ColorTable *CTabPtr;

typedef CTabPtr *CTabHandle;

struct PictInfo {
    SInt16 version;
#if __LP64__
    long uniqueColors;
#else
    SInt32 uniqueColors;
#endif
    PaletteHandle thePalette;
    CTabHandle theColorTable;
    Fixed hRes;
    Fixed vRes;
    SInt16 depth;
    Rect sourceRect;
#if __LP64__
    long textCount;
#else
    SInt32 textCount;
#endif
#if __LP64__
    long lineCount;
#else
    SInt32 lineCount;
#endif
#if __LP64__
    long rectCount;
#else
    SInt32 rectCount;
#endif
#if __LP64__
    long rRectCount;
#else
    SInt32 rRectCount;
#endif
#if __LP64__
    long ovalCount;
#else
    SInt32 ovalCount;
#endif
#if __LP64__
    long arcCount;
#else
    SInt32 arcCount;
#endif
#if __LP64__
    long polyCount;
#else
    SInt32 polyCount;
#endif
#if __LP64__
    long regionCount;
#else
    SInt32 regionCount;
#endif
#if __LP64__
    long bitMapCount;
#else
    SInt32 bitMapCount;
#endif
#if __LP64__
    long pixMapCount;
#else
    SInt32 pixMapCount;
#endif
#if __LP64__
    long commentCount;
#else
    SInt32 commentCount;
#endif
#if __LP64__
    long uniqueComments;
#else
    SInt32 uniqueComments;
#endif
    CommentSpecHandle commentHandle;
#if __LP64__
    long uniqueFonts;
#else
    SInt32 uniqueFonts;
#endif
    FontSpecHandle fontHandle;
    Handle fontNamesHandle;
#if __LP64__
    long reserved1;
#else
    SInt32 reserved1;
#endif
#if __LP64__
    long reserved2;
#else
    SInt32 reserved2;
#endif
};

typedef PictInfo *PictInfoPtr;

typedef PictInfoPtr *PictInfoHandle;

typedef SInt32 PictInfoID;

enum {
    RGBDirect = 16,
    Indirect = 0,
};

enum {
    vdriver_rgb_pixel_type = 185,
};

enum {
    pixPurge = 1 << 0,
    noNewDevice = 1 << 1,
    useTempMem = 1 << 2,
    keepLocal = 1 << 3,
    pixelsPurgeable = 1 << 6,
    pixelsLocked = 1 << 7,
    mapPix = 1 << 16,
    newDepth = 1 << 17,
    alignPix = 1 << 18,
    newRowBytes = 1 << 19,
    reallocPix = 1 << 20,
    clipPix = 1 << 28,
    stretchPix = 1 << 29,
    ditherPix = 1 << 30,
};
#define gwFlagErr 0x80000000U

typedef SInt16 QDErr;

enum {
    regionTooBigErr = -147,
    pixmapTooDeepErr = -148,
};

enum {
    colReqErr = -158,
};

extern void SetStdCProcs(CQDProcs *cProcs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OpenCPort(CGrafPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RGBForeColor(RGBColor*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RGBBackColor(RGBColor*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetForeColor(RGBColor*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetBackColor(RGBColor*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef PixPat *PixPatPtr;

typedef PixPatPtr *PixPatHandle;

extern void PenPixPat(PixPatHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BackPixPat(PixPatHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OpColor(RGBColor*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HiliteColor(RGBColor*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PixMapHandle NewPixMap(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposePixMap(PixMapHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CopyPixMap(PixMapHandle, PixMapHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PixPatHandle NewPixPat(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposePixPat(PixPatHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CopyPixPat(PixPatHandle, PixPatHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPortPix(PixMapHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern GDHandle NewGDevice(SInt16, SInt32) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InitGDevice(SInt16, SInt32, GDHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetDeviceAttribute(GDHandle, SInt16, Boolean) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetGDevice(GDHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeGDevice(GDHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern GDHandle GetGDevice(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern GDHandle GetDeviceList(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern GDHandle GetMainDevice(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern GDHandle GetMaxDevice(const Rect*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern GDHandle GetNextDevice(GDHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct OpaqueRgnHandle *RgnHandle;

extern void DeviceLoop(RgnHandle, DeviceLoopDrawingUPP, SInt32, DeviceLoopFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean TestDeviceAttribute(GDHandle, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ScreenRes(SInt16*, SInt16*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 HasDepth(GDHandle, SInt16, SInt16, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDepth(GDHandle, SInt16, SInt16, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MakeITable(CTabHandle, ITabHandle, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 Color2Index(RGBColor*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void Index2Color(SInt32, RGBColor*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetCTSeed(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetSubTable(CTabHandle, SInt16, CTabHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FillCRoundRect(const Rect*, SInt16, SInt16, PixPatHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FillCRect(const Rect*, PixPatHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FillCOval(const Rect*, PixPatHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FillCArc(const Rect*, SInt16, SInt16, PixPatHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Polygon *PolyPtr;

typedef PolyPtr *PolyHandle;

extern void FillCPoly(PolyHandle, PixPatHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FillCRgn(RgnHandle, PixPatHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InvertColor(RGBColor*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean RealColor(RGBColor*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ProtectEntry(SInt16, Boolean) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ReserveEntry(SInt16, Boolean) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetEntries(SInt16, SInt16, ColorSpec *cSpecArray) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AddSearch(ProcPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AddComp(ProcPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DelSearch(ProcPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DelComp(ProcPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetClientID(SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean GetGray(GDHandle, RGBColor*, RGBColor*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PixPatHandle GetPixPat(SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 QDError(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CTabHandle GetCTable(SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeCTable(CTabHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InitPalettes(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PaletteHandle NewPalette(SInt16, CTabHandle, SInt16, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PaletteHandle GetNewPalette(SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PmForeColor(SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PmBackColor(SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetEntryColor(PaletteHandle, SInt16, RGBColor*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetEntryColor(PaletteHandle, SInt16, RGBColor*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetEntryUsage(PaletteHandle, SInt16, SInt16*, SInt16*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetEntryUsage(PaletteHandle, SInt16, SInt16, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CTab2Palette(CTabHandle, PaletteHandle, SInt16, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void Palette2CTab(PaletteHandle, CTabHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef CCrsr *CCrsrPtr;

typedef CCrsrPtr *CCrsrHandle;

extern CCrsrHandle GetCCursor(SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetCCursor(CCrsrHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeCCursor(CCrsrHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AllocCursor(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RestoreDeviceClut(GDHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ResizePalette(PaletteHandle, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 PMgrVersion(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SaveFore(ColorSpec*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RestoreFore(ColorSpec*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SaveBack(ColorSpec*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RestoreBack(ColorSpec*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPaletteUpdates(PaletteHandle, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetPaletteUpdates(PaletteHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CopyPalette(PaletteHandle src_palette, PaletteHandle dst_palette, SInt16 src_start, SInt16 dst_start, SInt16 n_entries) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QDErr NewGWorld(GWorldPtr*, SInt16, const Rect*, CTabHandle, GDHandle, GWorldFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean LockPixels(PixMapHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void UnlockPixels(PixMapHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern GWorldFlags UpdateGWorld(GWorldPtr*, SInt16, const Rect*, CTabHandle, GDHandle, GWorldFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeGWorld(GWorldPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetGWorld(CGrafPtr*, GDHandle*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetGWorld(CGrafPtr, GDHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AllowPurgePixels(PixMapHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void NoPurgePixels(PixMapHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern GWorldFlags GetPixelsState(PixMapHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPixelsState(PixMapHandle, GWorldFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr GetPixBaseAddr(PixMapHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QDErr NewScreenBuffer(const Rect*, Boolean, GDHandle*, PixMapHandle*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeScreenBuffer(PixMapHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern GDHandle GetGWorldDevice(GWorldPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean PixMap32Bit(PixMapHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PixMapHandle GetGWorldPixMap(GWorldPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QDErr NewTempScreenBuffer(const Rect*, Boolean, GDHandle*, PixMapHandle*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GDeviceChanged(GDHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PortChanged(GrafPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PixPatChanged(PixPatHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CTabChanged(CTabHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean QDDone(GrafPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 OffscreenVersion(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr BitMapToRegion(RgnHandle, const BitMap*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 Entry2Index(SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SaveEntries(CTabHandle, CTabHandle, ReqListRec*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RestoreEntries(CTabHandle, CTabHandle, ReqListRec*) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DisposePictInfo(PictInfoID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Picture *PicPtr;

typedef PicPtr *PicHandle;

extern OSErr RecordPictInfo(PictInfoID, PicHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RecordPixMapInfo(PictInfoID, PixMapHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RetrievePictInfo(PictInfoID, PictInfo*, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewPictInfo(PictInfoID*, SInt16, SInt16, SInt16, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetPictInfo(PicHandle, PictInfo*, SInt16, SInt16, SInt16, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetPixMapInfo(PixMapHandle, PictInfo*, SInt16, SInt16, SInt16, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PicHandle OpenCPicture(OpenCPicParams *newheaderp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Pattern *PatPtr;

typedef PatPtr *PatHandle;

extern PixMapHandle GetPortPixMap(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Rect * GetPortBounds(CGrafPtr port, Rect *rect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RGBColor * GetPortForeColor(CGrafPtr port, RGBColor *foreColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RGBColor * GetPortBackColor(CGrafPtr port, RGBColor *backColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RGBColor * GetPortOpColor(CGrafPtr port, RGBColor *opColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RGBColor * GetPortHiliteColor(CGrafPtr port, RGBColor *hiliteColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef CQDProcs *CQDProcsPtr;

extern CQDProcsPtr GetPortGrafProcs(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short GetPortTextFont(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Style GetPortTextFace(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short GetPortTextMode(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short GetPortTextSize(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short GetPortChExtra(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short GetPortFracHPenLocation(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed GetPortSpExtra(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short GetPortPenVisibility(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle GetPortVisibleRegion(CGrafPtr port, RgnHandle visRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle GetPortClipRegion(CGrafPtr port, RgnHandle clipRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PixPatHandle GetPortBackPixPat(CGrafPtr port, PixPatHandle backPattern) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PixPatHandle GetPortPenPixPat(CGrafPtr port, PixPatHandle penPattern) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PixPatHandle GetPortFillPixPat(CGrafPtr port, PixPatHandle fillPattern) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Point * GetPortPenSize(CGrafPtr port, Point *penSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetPortPenMode(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Point * GetPortPenLocation(CGrafPtr port, Point *penLocation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsPortRegionBeingDefined(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsPortPictureBeingDefined(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsPortPolyBeingDefined(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsPortOffscreen(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsPortColor(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsPortVisibleRegionEmpty(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsPortClipRegionEmpty(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsValidPort(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SectRegionWithPortClipRegion(CGrafPtr port, RgnHandle ioRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SectRegionWithPortVisibleRegion(CGrafPtr port, RgnHandle ioRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle SwapPortPicSaveHandle(CGrafPtr port, Handle inPicSaveHdl) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern Handle SwapPortPolySaveHandle(CGrafPtr port, Handle inPolySaveHdl) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Handle SwapPortRegionSaveHandle(CGrafPtr port, Handle inRegionSaveHdl) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern void SetPortBounds(CGrafPtr port, const Rect *rect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPortOpColor(CGrafPtr port, const RGBColor *opColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPortGrafProcs(CGrafPtr port, CQDProcsPtr procs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPortTextFont(CGrafPtr port, short txFont) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern void SetPortTextSize(CGrafPtr port, short txSize) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern void SetPortTextFace(CGrafPtr port, StyleParameter face) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern void SetPortTextMode(CGrafPtr port, short mode) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern void SetPortVisibleRegion(CGrafPtr port, RgnHandle visRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPortClipRegion(CGrafPtr port, RgnHandle clipRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPortPenPixPat(CGrafPtr port, PixPatHandle penPattern) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPortFillPixPat(CGrafPtr port, PixPatHandle penPattern) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPortBackPixPat(CGrafPtr port, PixPatHandle backPattern) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPortPenSize(CGrafPtr port, Point penSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPortPenMode(CGrafPtr port, SInt32 penMode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPortFracHPenLocation(CGrafPtr port, short pnLocHFrac) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Rect * GetPixBounds(PixMapHandle pixMap, Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short GetPixDepth(PixMapHandle pixMap) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetPixRowBytes(PixMapHandle pm) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long GetQDGlobalsRandomSeed(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Cursor * GetQDGlobalsArrow(Cursor *arrow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Pattern * GetQDGlobalsDarkGray(Pattern *dkGray) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Pattern * GetQDGlobalsLightGray(Pattern *ltGray) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Pattern * GetQDGlobalsGray(Pattern *gray) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Pattern * GetQDGlobalsBlack(Pattern *black) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Pattern * GetQDGlobalsWhite(Pattern *white) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CGrafPtr GetQDGlobalsThePort(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetQDGlobalsRandomSeed(long randomSeed) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetQDGlobalsArrow(const Cursor *arrow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsRegionRectangular(RgnHandle region) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CGrafPtr CreateNewPort(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposePort(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetQDError(OSErr err) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean QDSwapPort(CGrafPtr inNewPort, CGrafPtr *outOldPort) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSErr LockPortBits(GrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UnlockPortBits(GrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QDErr NewGWorldFromPtr(GWorldPtr *offscreenGWorld, UInt32 PixelFormat, const Rect *boundsRect, CTabHandle cTable, GDHandle aGDevice, GWorldFlags flags, Ptr newBuffer, SInt32 rowBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus QDBeginCGContext(CGrafPtr inPort, CGContextRef *outContext) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus QDEndCGContext(CGrafPtr inPort, CGContextRef *inoutContext) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus CreateCGContextForPort(CGrafPtr inPort, CGContextRef *outContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SyncCGContextOriginWithPort(CGContextRef inContext, CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ClipCGContextToRegion(CGContextRef gc, const Rect *portRect, RgnHandle region) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean QDIsPortBuffered(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean QDIsPortBufferDirty(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QDAddRectToDirtyRegion(CGrafPtr port, const Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QDAddRegionToDirtyRegion(CGrafPtr port, RgnHandle region) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus QDGetDirtyRegion(CGrafPtr port, RgnHandle rgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus QDSetDirtyRegion(CGrafPtr port, RgnHandle rgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Point * QDLocalToGlobalPoint(CGrafPtr port, Point *point) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Point * QDGlobalToLocalPoint(CGrafPtr port, Point *point) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Rect * QDLocalToGlobalRect(CGrafPtr port, Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Rect * QDGlobalToLocalRect(CGrafPtr port, Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle QDLocalToGlobalRegion(CGrafPtr port, RgnHandle region) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle QDGlobalToLocalRegion(CGrafPtr port, RgnHandle region) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt32 QDRegionParseDirection;

enum {
    kQDParseRegionFromTop = 1 << 0,
    kQDParseRegionFromBottom = 1 << 1,
    kQDParseRegionFromLeft = 1 << 2,
    kQDParseRegionFromRight = 1 << 3,
    kQDParseRegionFromTopLeft = kQDParseRegionFromTop | kQDParseRegionFromLeft,
    kQDParseRegionFromBottomRight = kQDParseRegionFromBottom | kQDParseRegionFromRight,
};

enum {
    kQDRegionToRectsMsgInit = 1,
    kQDRegionToRectsMsgParse = 2,
    kQDRegionToRectsMsgTerminate = 3,
};

typedef OSStatus (*RegionToRectsProcPtr)(UInt16 message, RgnHandle rgn, const Rect *rect, void *refCon);
typedef RegionToRectsProcPtr RegionToRectsUPP;
extern RegionToRectsUPP NewRegionToRectsUPP(RegionToRectsProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeRegionToRectsUPP(RegionToRectsUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeRegionToRectsUPP(UInt16 message, RgnHandle rgn, const Rect *rect, void *refCon, RegionToRectsUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus QDRegionToRects(RgnHandle rgn, QDRegionParseDirection dir, RegionToRectsUPP proc, void *userData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Cursor *CursPtr;

typedef CursPtr *CursHandle;

extern CursHandle GetCursor(short cursorID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PatHandle GetPattern(short patternID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetIndPattern(Pattern *thePat, short patternListID, short index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PicHandle GetPicture(short pictureID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long DeltaPoint(Point ptA, Point ptB) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PackBits(Ptr *srcPtr, Ptr *dstPtr, short srcBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void UnpackBits(Ptr *srcPtr, Ptr *dstPtr, short dstBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed SlopeFromAngle(short angle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short AngleFromSlope(Fixed slope) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern GDHandle LMGetMainDevice(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetMainDevice(GDHandle value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern GDHandle LMGetDeviceList(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetDeviceList(GDHandle value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern GDHandle LMGetTheGDevice(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetTheGDevice(GDHandle value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetHiliteMode(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetHiliteMode(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMGetHiliteRGB(RGBColor *hiliteRGBValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetHiliteRGB(const RGBColor *hiliteRGBValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetScrVRes(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetScrVRes(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetScrHRes(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetScrHRes(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle LMGetWidthListHand(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetWidthListHand(Handle value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle LMGetLastFOND(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetLastFOND(Handle value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetFONDID(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetFONDID(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle LMGetQDColors(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetQDColors(Handle value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetWidthPtr(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetWidthPtr(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle LMGetWidthTabHandle(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetWidthTabHandle(Handle value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 LMGetLastSPExtra(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetLastSPExtra(SInt32 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetFractEnable(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetFractEnable(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed LMGetFScaleHFact(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetFScaleHFact(Fixed value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed LMGetFScaleVFact(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetFScaleVFact(Fixed value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetFontFlag(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetFontFlag(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetFMExist(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetFMExist(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetFMDefaultSize(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetFMDefaultSize(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetFondState(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetFondState(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetSaveFondFlags(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetSaveFondFlags(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean LMGetCursorNew(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetCursorNew(Boolean value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetQDErr(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetQDErr(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Point LMGetMouse(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetMouse(Point value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetMickeyBytes(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetMickeyBytes(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle LMGetPortList(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetPortList(Handle value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle LMGetPmgrHandle(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetPmgrHandle(Handle value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HandleToRgn(Handle oldRegion, RgnHandle region) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RgnToHandle(RgnHandle region, Handle flattenedRgnDataHdl) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern void StdOpcode(const Rect *fromRect, const Rect *toRect, UInt16 opcode, SInt16 version) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle QDSaveRegionBits(RgnHandle region) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus QDRestoreRegionBits(RgnHandle region, Handle regionBits) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus QDDisposeRegionBits(Handle regionBits) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*InitPickMethodProcPtr)(SInt16 colorsRequested, UInt32 *dataRef, SInt16 *colorBankType);
typedef InitPickMethodProcPtr InitPickMethodUPP;
extern InitPickMethodUPP NewInitPickMethodUPP(InitPickMethodProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeInitPickMethodUPP(InitPickMethodUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeInitPickMethodUPP(SInt16 colorsRequested, UInt32 *dataRef, SInt16 *colorBankType, InitPickMethodUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*RecordColorsProcPtr)(UInt32 dataRef, RGBColor *colorsArray, SInt32 colorCount, SInt32 *uniqueColors);
typedef RecordColorsProcPtr RecordColorsUPP;
extern RecordColorsUPP NewRecordColorsUPP(RecordColorsProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeRecordColorsUPP(RecordColorsUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeRecordColorsUPP(UInt32 dataRef, RGBColor *colorsArray, SInt32 colorCount, SInt32 *uniqueColors, RecordColorsUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*CalcColorTableProcPtr)(UInt32 dataRef, SInt16 colorsRequested, void *colorBankPtr, ColorSpec *resultPtr);
typedef CalcColorTableProcPtr CalcColorTableUPP;
extern CalcColorTableUPP NewCalcColorTableUPP(CalcColorTableProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCalcColorTableUPP(CalcColorTableUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeCalcColorTableUPP(UInt32 dataRef, SInt16 colorsRequested, void *colorBankPtr, ColorSpec *resultPtr, CalcColorTableUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*DisposeColorPickMethodProcPtr)(UInt32 dataRef);
typedef DisposeColorPickMethodProcPtr DisposeColorPickMethodUPP;
extern DisposeColorPickMethodUPP NewDisposeColorPickMethodUPP(DisposeColorPickMethodProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDisposeColorPickMethodUPP(DisposeColorPickMethodUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeDisposeColorPickMethodUPP(UInt32 dataRef, DisposeColorPickMethodUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct OpaqueWindowPtr *WindowPtr;

typedef WindowPtr CWindowPtr;

typedef WindowPtr WindowRef;

typedef struct OpaqueDialogPtr *DialogPtr;

typedef DialogPtr DialogRef;

typedef void (*QDOpcodeProcPtr)(const Rect *fromRect, const Rect *toRect, UInt16 opcode, SInt16 version);
typedef QDOpcodeProcPtr QDOpcodeUPP;
extern QDOpcodeUPP NewQDOpcodeUPP(QDOpcodeProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDOpcodeUPP(QDOpcodeUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQDOpcodeUPP(const Rect *fromRect, const Rect *toRect, UInt16 opcode, SInt16 version, QDOpcodeUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*QDStdGlyphsProcPtr)(void *dataStream, ByteCount size);
typedef QDStdGlyphsProcPtr QDStdGlyphsUPP;
extern QDStdGlyphsUPP NewQDStdGlyphsUPP(QDStdGlyphsProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDStdGlyphsUPP(QDStdGlyphsUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeQDStdGlyphsUPP(void *dataStream, ByteCount size, QDStdGlyphsUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt32 PrinterStatusOpcode;

enum {
    kPrinterFontStatus = 0,
    kPrinterScalingStatus = 1,
};

typedef OSStatus (*QDPrinterStatusProcPtr)(PrinterStatusOpcode opcode, CGrafPtr currentPort, void *printerStatus);
typedef QDPrinterStatusProcPtr QDPrinterStatusUPP;

typedef void (*DragGrayRgnProcPtr)(void);
typedef DragGrayRgnProcPtr DragGrayRgnUPP;
extern DragGrayRgnUPP NewDragGrayRgnUPP(DragGrayRgnProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDragGrayRgnUPP(DragGrayRgnUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDragGrayRgnUPP(DragGrayRgnUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*ColorSearchProcPtr)(RGBColor *rgb, long *position);
typedef ColorSearchProcPtr ColorSearchUPP;
extern ColorSearchUPP NewColorSearchUPP(ColorSearchProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeColorSearchUPP(ColorSearchUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeColorSearchUPP(RGBColor *rgb, long *position, ColorSearchUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*ColorComplementProcPtr)(RGBColor *rgb);
typedef ColorComplementProcPtr ColorComplementUPP;
extern ColorComplementUPP NewColorComplementUPP(ColorComplementProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeColorComplementUPP(ColorComplementUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeColorComplementUPP(RGBColor *rgb, ColorComplementUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QDSetPatternOrigin(Point origin) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QDGetPatternOrigin(Point *origin) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus QDGetCursorData(CCrsrHandle crsr, PixMapHandle *cursorImage, Point *hotSpot) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void QDDisplayWaitCursor(Boolean forceWaitCursor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus QDRegisterNamedPixMapCursor(PixMapHandle crsr, PixMapHandle mask, Point hotSpot, const char *name) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus QDUnregisterNamedPixMapCursur(const char *name) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus QDUnregisterNamedPixMapCursor(const char *name) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus QDSetNamedPixMapCursor(const char *name) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean QDIsNamedPixMapCursorRegistered(const char *name) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus QDSetCursorScale(float scale) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus QDGetCursorScale(float *outScale) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const char * QDGetCursorNameForSystemCursor(UInt32 cursorIndex) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CGDirectDisplayID QDGetCGDirectDisplayID(GDHandle inGDevice) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CGrafPtr CreateNewPortForCGDisplayID(UInt32 inCGDisplayID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kQDUseDefaultTextRendering = 0,
    kQDUseTrueTypeScalerGlyphs = (1 << 0),
    kQDUseCGTextRendering = (1 << 1),
    kQDUseCGTextMetrics = (1 << 2),
    kQDSupportedFlags = kQDUseTrueTypeScalerGlyphs | kQDUseCGTextRendering | kQDUseCGTextMetrics,
};
#define kQDDontChangeFlags 0xFFFFFFFFU

extern UInt32 SwapQDTextFlags(UInt32 newFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern UInt32 QDSwapTextFlags(UInt32 newFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern UInt32 QDSwapPortTextFlags(CGrafPtr port, UInt32 newFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef void (*QDJShieldCursorProcPtr)(short left, short top, short right, short bottom);
typedef QDJShieldCursorProcPtr QDJShieldCursorUPP;
extern QDJShieldCursorUPP NewQDJShieldCursorUPP(QDJShieldCursorProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDJShieldCursorUPP(QDJShieldCursorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQDJShieldCursorUPP(short left, short top, short right, short bottom, QDJShieldCursorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Rect * QDGetPictureBounds(PicHandle picH, Rect *outRect) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern long deltapoint(Point *ptA, Point *ptB) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr OpenCursorComponent(Component c, ComponentInstance *ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CloseCursorComponent(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetCursorComponent(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CursorComponentChanged(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CursorComponentSetData(ComponentInstance ci, long data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsValidRgnHandle(RgnHandle rgn) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void ActivatePalette(WindowRef srcWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AnimateEntry(WindowRef dstWindow, short dstEntry, const RGBColor *srcRGB) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AnimatePalette(WindowRef dstWindow, CTabHandle srcCTab, short srcIndex, short dstEntry, short dstLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PaletteHandle GetPalette(WindowRef srcWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPalette(WindowRef dstWindow, PaletteHandle srcPalette, Boolean cUpdates) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void NSetPalette(WindowRef dstWindow, PaletteHandle srcPalette, short nCUpdates) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposePalette(PaletteHandle srcPalette) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct CustomXFerRec {
    UInt32 version;
    void *srcPixels;
    void *destPixels;
    void *resultPixels;
    UInt32 refCon;
    UInt32 pixelSize;
    UInt32 pixelCount;
    Point firstPixelHV;
    Rect destBounds;
};

typedef CustomXFerRec *CustomXFerRecPtr;

typedef void (*CustomXFerProcPtr)(CustomXFerRecPtr info);
typedef CustomXFerProcPtr CustomXFerUPP;

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
extern OSErr GetPortCustomXFerProc(CGrafPtr port, CustomXFerProcPtr *proc, UInt32 *flags, UInt32 *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
extern OSErr SetPortCustomXFerProc(CGrafPtr port, CustomXFerProcPtr proc, UInt32 flags, UInt32 refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

typedef unsigned short SmallFract;

enum {
    grafSize = 206,
};

enum {
    srcCopy = 0,
    srcOr = 1,
    srcXor = 2,
    srcBic = 3,
    notSrcCopy = 4,
    notSrcOr = 5,
    notSrcXor = 6,
    notSrcBic = 7,
};

enum {
    patCopy = 8,
    patOr = 9,
    patXor = 10,
    patBic = 11,
    notPatCopy = 12,
    notPatOr = 13,
    notPatXor = 14,
    notPatBic = 15,
};

enum {
    grayishTextOr = 49,
};

enum {
    hilite = 50,
};

enum {
    blackColor = 33,
    whiteColor = 30,
    redColor = 205,
    greenColor = 341,
    blueColor = 409,
    cyanColor = 273,
    magentaColor = 137,
    yellowColor = 69,
};

enum {
    picLParen = 0,
    picRParen = 1,
};

struct BitMap {
    Ptr baseAddr;
    SInt16 rowBytes;
    Rect bounds;
};

typedef BitMap *BitMapPtr;

typedef BitMap **BitMapHandle;

struct Pattern {
    Byte pat[8];
};

typedef SInt16 Bits16[16];

struct Cursor {
    Bits16 data;
    Bits16 mask;
    Point hotSpot;
};

typedef SignedByte GrafVerb;

enum {
    frame = 0,
    paint = 1,
    erase = 2,
    invert = 3,
    fill = 4,
};

struct Polygon {
    SInt16 polySize;
    Rect polyBBox;
    Point polyPoints[1];
};

struct FontInfo {
    SInt16 ascent;
    SInt16 descent;
    SInt16 widMax;
    SInt16 leading;
};

typedef void (*QDTextProcPtr)(SInt16 bc, Ptr textb, Point num, Point den);
typedef QDTextProcPtr QDTextUPP;
extern QDTextUPP NewQDTextUPP(QDTextProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDTextUPP(QDTextUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQDTextUPP(SInt16 bc, Ptr textb, Point num, Point den, QDTextUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*QDLineProcPtr)(Point drawto);
typedef QDLineProcPtr QDLineUPP;
extern QDLineUPP NewQDLineUPP(QDLineProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDLineUPP(QDLineUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQDLineUPP(Point drawto, QDLineUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*QDRectProcPtr)(GrafVerb verb, const Rect *rp);
typedef QDRectProcPtr QDRectUPP;
extern QDRectUPP NewQDRectUPP(QDRectProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDRectUPP(QDRectUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQDRectUPP(GrafVerb verb, const Rect *rp, QDRectUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*QDRRectProcPtr)(GrafVerb verb, const Rect *rp, SInt16 ow, SInt16 oh);
typedef QDRRectProcPtr QDRRectUPP;
extern QDRRectUPP NewQDRRectUPP(QDRRectProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDRRectUPP(QDRRectUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQDRRectUPP(GrafVerb verb, const Rect *rp, SInt16 ow, SInt16 oh, QDRRectUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*QDOvalProcPtr)(GrafVerb verb, const Rect *rp);
typedef QDOvalProcPtr QDOvalUPP;
extern QDOvalUPP NewQDOvalUPP(QDOvalProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDOvalUPP(QDOvalUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQDOvalUPP(GrafVerb verb, const Rect *rp, QDOvalUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*QDArcProcPtr)(GrafVerb verb, const Rect *rp, SInt16 ang, SInt16 arc);
typedef QDArcProcPtr QDArcUPP;
extern QDArcUPP NewQDArcUPP(QDArcProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDArcUPP(QDArcUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQDArcUPP(GrafVerb verb, const Rect *rp, SInt16 ang, SInt16 arc, QDArcUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*QDPolyProcPtr)(GrafVerb verb, PolyHandle poly);
typedef QDPolyProcPtr QDPolyUPP;
extern QDPolyUPP NewQDPolyUPP(QDPolyProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDPolyUPP(QDPolyUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQDPolyUPP(GrafVerb verb, PolyHandle poly, QDPolyUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*QDRgnProcPtr)(GrafVerb verb, RgnHandle rgn);
typedef QDRgnProcPtr QDRgnUPP;
extern QDRgnUPP NewQDRgnUPP(QDRgnProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDRgnUPP(QDRgnUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQDRgnUPP(GrafVerb verb, RgnHandle rgn, QDRgnUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*QDBitsProcPtr)(const BitMap *srcb, const Rect *srcr, const Rect *dstr, SInt16 mod, RgnHandle mask);
typedef QDBitsProcPtr QDBitsUPP;
extern QDBitsUPP NewQDBitsUPP(QDBitsProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDBitsUPP(QDBitsUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQDBitsUPP(const BitMap *srcb, const Rect *srcr, const Rect *dstr, SInt16 mod, RgnHandle mask, QDBitsUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*QDCommentProcPtr)(SInt16 kind, SInt16 size, Handle data);
typedef QDCommentProcPtr QDCommentUPP;
extern QDCommentUPP NewQDCommentUPP(QDCommentProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDCommentUPP(QDCommentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQDCommentUPP(SInt16 kind, SInt16 size, Handle data, QDCommentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt16 (*QDTxMeasProcPtr)(SInt16 byteCount, const void *textAddr, Point *numer, Point *denom, FontInfo *info);
typedef QDTxMeasProcPtr QDTxMeasUPP;
extern QDTxMeasUPP NewQDTxMeasUPP(QDTxMeasProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDTxMeasUPP(QDTxMeasUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern SInt16 InvokeQDTxMeasUPP(SInt16 byteCount, const void *textAddr, Point *numer, Point *denom, FontInfo *info, QDTxMeasUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*QDGetPicProcPtr)(void *data, SInt16 bc);
typedef QDGetPicProcPtr QDGetPicUPP;
extern QDGetPicUPP NewQDGetPicUPP(QDGetPicProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDGetPicUPP(QDGetPicUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQDGetPicUPP(void *data, SInt16 bc, QDGetPicUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*QDPutPicProcPtr)(const void *data, SInt16 bc);
typedef QDPutPicProcPtr QDPutPicUPP;
extern QDPutPicUPP NewQDPutPicUPP(QDPutPicProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQDPutPicUPP(QDPutPicUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQDPutPicUPP(const void *data, SInt16 bc, QDPutPicUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct QDProcs {
    QDTextUPP textProc;
    QDLineUPP lineProc;
    QDRectUPP rectProc;
    QDRRectUPP rRectProc;
    QDOvalUPP ovalProc;
    QDArcUPP arcProc;
    QDPolyUPP polyProc;
    QDRgnUPP rgnProc;
    QDBitsUPP bitsProc;
    QDCommentUPP commentProc;
    QDTxMeasUPP txMeasProc;
    QDGetPicUPP getPicProc;
    QDPutPicUPP putPicProc;
};

typedef QDProcs *QDProcsPtr;

struct Picture {
    SInt16 picSize;
    Rect picFrame;
};

struct PenState {
    Point pnLoc;
    Point pnSize;
    SInt16 pnMode;
    Pattern pnPat;
};

enum {
    blend = 32,
    addPin,
    addOver,
    subPin,
    transparent,
    adMax,
    subOver,
    adMin,
    mask = 64,
};

enum {
    pHiliteBit = 0,
    hiliteBit = 7,
};

enum {
    defQDColors = 127,
};

#if !__LP64__
struct HSVColor {
    SmallFract hue;
    SmallFract saturation;
    SmallFract value;
};
#endif

#if !__LP64__
struct HSLColor {
    SmallFract hue;
    SmallFract saturation;
    SmallFract lightness;
};
#endif

#if !__LP64__
struct CMYColor {
    SmallFract cyan;
    SmallFract magenta;
    SmallFract yellow;
};
#endif

struct ColorSpec {
    SInt16 value;
    RGBColor rgb;
};

typedef ColorSpec cSpecArray[1];

struct ColorTable {
    SInt32 ctSeed;
    UInt16 ctFlags;
    SInt16 ctSize;
    cSpecArray ctTable;
};

struct CQDProcs {
    QDTextUPP textProc;
    QDLineUPP lineProc;
    QDRectUPP rectProc;
    QDRRectUPP rRectProc;
    QDOvalUPP ovalProc;
    QDArcUPP arcProc;
    QDPolyUPP polyProc;
    QDRgnUPP rgnProc;
    QDBitsUPP bitsProc;
    QDCommentUPP commentProc;
    QDTxMeasUPP txMeasProc;
    QDGetPicUPP getPicProc;
    QDPutPicUPP putPicProc;
    QDOpcodeUPP opcodeProc;
    UniversalProcPtr newProc1;
    QDStdGlyphsUPP glyphsProc;
    QDPrinterStatusUPP printerStatusProc;
    UniversalProcPtr newProc4;
    UniversalProcPtr newProc5;
    UniversalProcPtr newProc6;
};

typedef PixMapExtension *PixMapExtPtr;

typedef PixMapExtPtr *PixMapExtHandle;

struct PixMap {
    Ptr baseAddr;
    SInt16 rowBytes;
    Rect bounds;
    SInt16 pmVersion;
    SInt16 packType;
    SInt32 packSize;
    Fixed hRes;
    Fixed vRes;
    SInt16 pixelType;
    SInt16 pixelSize;
    SInt16 cmpCount;
    SInt16 cmpSize;
    OSType pixelFormat;
    CTabHandle pmTable;
    PixMapExtHandle pmExt;
};

enum {
    ROWMASK = 8191,
};

struct PixPat {
    SInt16 patType;
    PixMapHandle patMap;
    Handle patData;
    Handle patXData;
    SInt16 patXValid;
    Handle patXMap;
    Pattern pat1Data;
};

struct CCrsr {
    SInt16 crsrType;
    PixMapHandle crsrMap;
    Handle crsrData;
    Handle crsrXData;
    SInt16 crsrXValid;
    Handle crsrXHandle;
    Bits16 crsr1Data;
    Bits16 crsrMask;
    Point crsrHotSpot;
    SInt32 crsrXTable;
    SInt32 crsrID;
};

struct MatchRec {
    UInt16 red;
    UInt16 green;
    UInt16 blue;
#if __LP64__
    long matchData;
#else
    SInt32 matchData;
#endif
};

extern void CopyBits(const BitMap *src_bitmap, const BitMap *dst_bitmap, const Rect *src_rect, const Rect *dst_rect, SInt16 mode, RgnHandle mask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ScrollRect(Rect *rp, SInt16 dh, SInt16 dv, RgnHandle updatergn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ForeColor(SInt32 c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BackColor(SInt32 c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ColorBit(SInt16 b) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetCursor(Cursor *cp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InitCursor(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HideCursor(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ShowCursor(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ObscureCursor(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ShieldCursor(Rect *rp, Point p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPort(GrafPtr p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetPort(GrafPtr *pp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GrafDevice(SInt16 d) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPortBits(BitMap *bm) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PortSize(SInt16 w, SInt16 h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MovePortTo(SInt16 lg, SInt16 tg) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetOrigin(SInt16 h, SInt16 v) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetClip(RgnHandle r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetClip(RgnHandle r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ClipRect(Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BackPat(const Pattern *pp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SeedFill(Ptr srcp, Ptr dstp, SInt16 srcr, SInt16 dstr, SInt16 height, SInt16 width, SInt16 seedh, SInt16 seedv) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CalcMask(Ptr srcp, Ptr dstp, SInt16 srcr, SInt16 dstr, SInt16 height, SInt16 width) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CopyMask(const BitMap *srcbp, const BitMap *mskbp, const BitMap *dstbp, const Rect *srcrp, const Rect *mskrp, const Rect *dstrp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16* GetMaskTable(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CharExtra(Fixed Extra) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MakeRGBPat(PixPatHandle ph, RGBColor *colorp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 Random(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean GetPixel(SInt16 h, SInt16 v) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StuffHex(Ptr p, ConstStringPtr s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ScalePt(Point *pt, const Rect *srcr, const Rect *dstr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MapPt(Point *pt, const Rect *srcr, const Rect *dstr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MapRect(Rect *r, const Rect *srcr, const Rect *dstr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MapRgn(RgnHandle rh, const Rect *srcr, const Rect *dstr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MapPoly(PolyHandle poly, const Rect *srcr, const Rect *dstr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HidePen(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ShowPen(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetPen(Point *ptp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetPenState(PenState *ps) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPenState(PenState *ps) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PenSize(SInt16 w, SInt16 h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PenMode(SInt16 m) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PenPat(const Pattern *pp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PenNormal(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MoveTo(SInt16 h, SInt16 v) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void Move(SInt16 dh, SInt16 dv) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LineTo(SInt16 h, SInt16 v) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void Line(SInt16 dh, SInt16 dv) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DrawPicture(PicHandle pic, const Rect *destrp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PicHandle OpenPicture(const Rect *pf) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ClosePicture(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PicComment(SInt16 kind, SInt16 size, Handle hand) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void KillPicture(PicHandle pic) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AddPt(Point src, Point *dst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SubPt(Point src, Point *dst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPt(Point *pt, SInt16 h, SInt16 v) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean EqualPt(Point p1, Point p2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LocalToGlobal(Point *pt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GlobalToLocal(Point *pt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PolyHandle OpenPoly(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ClosePoly(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void KillPoly(PolyHandle poly) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OffsetPoly(PolyHandle poly, SInt16 dh, SInt16 dv) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetRect(Rect *r, SInt16 left, SInt16 top, SInt16 right, SInt16 bottom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OffsetRect(Rect *r, SInt16 dh, SInt16 dv) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InsetRect(Rect *r, SInt16 dh, SInt16 dv) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean EmptyRect(const Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean SectRect(const Rect *s1, const Rect *s2, Rect *dest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void UnionRect(const Rect *s1, const Rect *s2, Rect *dest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean PtInRect(Point p, const Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void Pt2Rect(Point p1, Point p2, Rect *dest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PtToAngle(const Rect *rp, Point p, SInt16 *angle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean EqualRect(const Rect *r1, const Rect *r2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern RgnHandle NewRgn(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OpenRgn(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CopyRgn(RgnHandle s, RgnHandle d) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CloseRgn(RgnHandle rh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeRgn(RgnHandle rh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetEmptyRgn(RgnHandle rh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetRectRgn(RgnHandle rh, SInt16 left, SInt16 top, SInt16 right, SInt16 bottom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RectRgn(RgnHandle rh, const Rect *rect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OffsetRgn(RgnHandle rh, SInt16 dh, SInt16 dv) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean PtInRgn(Point p, RgnHandle rh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InsetRgn(RgnHandle rh, SInt16 dh, SInt16 dv) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SectRgn(RgnHandle s1, RgnHandle s2, RgnHandle dest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void UnionRgn(RgnHandle s1, RgnHandle s2, RgnHandle dest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DiffRgn(RgnHandle s1, RgnHandle s2, RgnHandle dest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void XorRgn(RgnHandle s1, RgnHandle s2, RgnHandle dest) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean RectInRgn(const Rect *rp, RgnHandle rh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean EqualRgn(RgnHandle r1, RgnHandle r2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean EmptyRgn(RgnHandle rh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FrameRect(const Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PaintRect(const Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EraseRect(const Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InvertRect(const Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FillRect(const Rect *r, const Pattern *pat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FrameOval(const Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PaintOval(const Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EraseOval(const Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InvertOval(const Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FillOval(const Rect *r, const Pattern *pat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FrameRoundRect(const Rect *r, SInt16 ow, SInt16 oh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PaintRoundRect(const Rect *r, SInt16 ow, SInt16 oh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EraseRoundRect(const Rect *r, SInt16 ow, SInt16 oh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InvertRoundRect(const Rect *r, SInt16 ow, SInt16 oh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FillRoundRect(const Rect *r, SInt16 ow, SInt16 oh, const Pattern *pat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FrameArc(const Rect *r, SInt16 start, SInt16 angle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PaintArc(const Rect *r, SInt16 start, SInt16 angle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EraseArc(const Rect *r, SInt16 start, SInt16 angle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InvertArc(const Rect *r, SInt16 start, SInt16 angle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FillArc(const Rect *r, SInt16 start, SInt16 angle, const Pattern *pat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FrameRgn(RgnHandle rh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PaintRgn(RgnHandle rh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EraseRgn(RgnHandle rh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InvertRgn(RgnHandle rh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FillRgn(RgnHandle rh, const Pattern *pat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FramePoly(PolyHandle poly) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PaintPoly(PolyHandle poly) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ErasePoly(PolyHandle poly) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InvertPoly(PolyHandle poly) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FillPoly(PolyHandle poly, const Pattern *pat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetStdProcs(QDProcs *procs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StdArc(GrafVerb verb, const Rect *r, SInt16 starta, SInt16 arca) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StdBits(const BitMap *srcbmp, const Rect *srcrp, const Rect *dstrp, SInt16 mode, RgnHandle mask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StdLine(Point p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StdOval(GrafVerb v, const Rect *rp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StdComment(SInt16 kind, SInt16 size, Handle hand) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StdGetPic(void *dp, SInt16 bc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StdPutPic(const void *sp, SInt16 bc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StdPoly(GrafVerb verb, PolyHandle ph) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StdRRect(GrafVerb verb, const Rect *r, SInt16 width, SInt16 height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StdRect(GrafVerb v, const Rect *rp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StdRgn(GrafVerb verb, RgnHandle rgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void StdText(SInt16 n, Ptr textbufp, Point num, Point den) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 StdTxMeas(SInt16 n, Ptr p, Point *nump, Point *denp, FontInfo *finfop) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MeasureText(SInt16 n, Ptr text, Ptr chars) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TextFont(SInt16 f) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TextFace(SInt16 thef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TextMode(SInt16 m) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TextSize(SInt16 s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SpaceExtra(Fixed e) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DrawChar(CharParameter thec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DrawString(ConstStringPtr s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DrawText(Ptr tb, SInt16 fb, SInt16 bc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 CharWidth(CharParameter thec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 StringWidth(ConstStringPtr s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 TextWidth(Ptr tb, SInt16 fb, SInt16 bc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetFontInfo(FontInfo *ip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetCPixel(SInt16 h, SInt16 v, RGBColor *colorp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetCPixel(SInt16 h, SInt16 v, RGBColor *colorp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SeedCFill(BitMap *srcbp, BitMap *dstbp, const Rect *srcrp, const Rect *dstrp, SInt16 seedh, SInt16 seedv, ProcPtr matchprocp, SInt32 matchdata) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CalcCMask(BitMap *srcbp, BitMap *dstbp, const Rect *srcrp, const Rect *dstrp, RGBColor *seedrgbp, ProcPtr matchprocp, SInt32 matchdata) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CopyDeepMask(const BitMap *srcBits, const BitMap *maskBits, const BitMap *dstBits, const Rect *srcRect, const Rect *maskRect, const Rect *dstRect, SInt16 mode, RgnHandle maskRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QDFlushPortBuffer(CGrafPtr p, RgnHandle rgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetRegionBounds(RgnHandle rgn, Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern const BitMap * GetPortBitMapForCopyBits(CGrafPtr p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetQDGlobalsScreenBits(BitMap *bm) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __QUICKDRAW__ */
