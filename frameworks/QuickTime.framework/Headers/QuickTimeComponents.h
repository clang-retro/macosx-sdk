/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QuickTime/QuickTimeComponents*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __QUICKTIMECOMPONENTS__
#define __QUICKTIMECOMPONENTS__

#include <CoreServices/CoreServices.h>
#include <ApplicationServices/ApplicationServices.h>
#include <AvailabilityMacros.h>
#include <Carbon/Carbon.h>
#include <QuickTime/ImageCompression.h>
#include <QuickTime/Movies.h>
#include <QuickTime/QuickTimeMusic.h>
#include <QuickTime/QuickTimeMusic.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct VDGammaRecord VDGammaRecord;
typedef struct DataHScheduleRecord DataHScheduleRecord;
typedef struct DataHVolumeListRecord DataHVolumeListRecord;
typedef struct MovieExportGetDataParams MovieExportGetDataParams;
typedef struct TextDisplayData TextDisplayData;
typedef struct TimeCodeTime TimeCodeTime;
typedef struct TimeCodeCounter TimeCodeCounter;
typedef union TimeCodeRecord TimeCodeRecord;
typedef struct TimeCodeDef TimeCodeDef;
typedef struct TimeCodeDescription TimeCodeDescription;
typedef struct TCTextOptions TCTextOptions;
typedef struct TweenRecord TweenRecord;
typedef struct gxPoint gxPoint;
typedef struct gxPath gxPath;
typedef struct gxPaths gxPaths;
typedef struct SeqGrabExtendedFrameInfo SeqGrabExtendedFrameInfo;
typedef struct seqGrabFrameInfo seqGrabFrameInfo;
typedef struct SGDeviceName SGDeviceName;
typedef struct SGDeviceListRecord SGDeviceListRecord;
typedef struct SGCompressInfo SGCompressInfo;
typedef struct VideoBottles VideoBottles;
typedef struct DigitizerInfo DigitizerInfo;
typedef struct VdigBufferRec VdigBufferRec;
typedef struct VdigBufferRecList VdigBufferRecList;
typedef struct VDCompressionList VDCompressionList;
typedef struct SCSpatialSettings SCSpatialSettings;
typedef struct SCTemporalSettings SCTemporalSettings;
typedef struct SCDataRateSettings SCDataRateSettings;
typedef struct SCExtendedProcs SCExtendedProcs;
typedef struct SCParams SCParams;

struct VDGammaRecord {
    Ptr csGTable;
};

typedef VDGammaRecord *VDGamRecPtr;

typedef ComponentInstance GraphicsImportComponent;

typedef ComponentInstance GraphicsExportComponent;

extern OSErr GetGraphicsImporterForFile(const FSSpec *theFile, ComponentInstance *gi) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetGraphicsImporterForDataRef(Handle dataRef, OSType dataRefType, ComponentInstance *gi) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetGraphicsImporterForFileWithFlags(const FSSpec *theFile, ComponentInstance *gi, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetGraphicsImporterForDataRefWithFlags(Handle dataRef, OSType dataRefType, ComponentInstance *gi, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImageImportSetSequenceEnabled(GraphicsImportComponent ci, Boolean enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImageImportGetSequenceEnabled(GraphicsImportComponent ci, Boolean *enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetDataReference(GraphicsImportComponent ci, Handle dataRef, OSType dataReType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetDataReference(GraphicsImportComponent ci, Handle *dataRef, OSType *dataReType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetDataFile(GraphicsImportComponent ci, const FSSpec *theFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetDataFile(GraphicsImportComponent ci, FSSpec *theFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetDataHandle(GraphicsImportComponent ci, Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetDataHandle(GraphicsImportComponent ci, Handle *h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetImageDescription(GraphicsImportComponent ci, ImageDescriptionHandle *desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetDataOffsetAndSize(GraphicsImportComponent ci, unsigned long *offset, unsigned long *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportReadData(GraphicsImportComponent ci, void *dataPtr, unsigned long dataOffset, unsigned long dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetClip(GraphicsImportComponent ci, RgnHandle clipRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetClip(GraphicsImportComponent ci, RgnHandle *clipRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetSourceRect(GraphicsImportComponent ci, const Rect *sourceRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetSourceRect(GraphicsImportComponent ci, Rect *sourceRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetNaturalBounds(GraphicsImportComponent ci, Rect *naturalBounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportDraw(GraphicsImportComponent ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetGWorld(GraphicsImportComponent ci, CGrafPtr port, GDHandle gd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetGWorld(GraphicsImportComponent ci, CGrafPtr *port, GDHandle *gd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetMatrix(GraphicsImportComponent ci, const MatrixRecord *matrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetMatrix(GraphicsImportComponent ci, MatrixRecord *matrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetBoundsRect(GraphicsImportComponent ci, const Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetBoundsRect(GraphicsImportComponent ci, Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSaveAsPicture(GraphicsImportComponent ci, const FSSpec *fss, ScriptCode scriptTag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetGraphicsMode(GraphicsImportComponent ci, long graphicsMode, const RGBColor *opColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetGraphicsMode(GraphicsImportComponent ci, long *graphicsMode, RGBColor *opColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetQuality(GraphicsImportComponent ci, CodecQ quality) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetQuality(GraphicsImportComponent ci, CodecQ *quality) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSaveAsQuickTimeImageFile(GraphicsImportComponent ci, const FSSpec *fss, ScriptCode scriptTag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetDataReferenceOffsetAndLimit(GraphicsImportComponent ci, unsigned long offset, unsigned long limit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetDataReferenceOffsetAndLimit(GraphicsImportComponent ci, unsigned long *offset, unsigned long *limit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetAliasedDataReference(GraphicsImportComponent ci, Handle *dataRef, OSType *dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportValidate(GraphicsImportComponent ci, Boolean *valid) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetMetaData(GraphicsImportComponent ci, void *userData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetMIMETypeList(GraphicsImportComponent ci, void *qtAtomContainerPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportDoesDrawAllPixels(GraphicsImportComponent ci, short *drawsAllPixels) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetAsPicture(GraphicsImportComponent ci, PicHandle *picture) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportExportImageFile(GraphicsImportComponent ci, OSType fileType, OSType fileCreator, const FSSpec *fss, ScriptCode scriptTag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetExportImageTypeList(GraphicsImportComponent ci, void *qtAtomContainerPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportDoExportImageFileDialog(GraphicsImportComponent ci, const FSSpec *inDefaultSpec, StringPtr prompt, ModalFilterYDUPP filterProc, OSType *outExportedType, FSSpec *outExportedSpec, ScriptCode *outScriptTag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetExportSettingsAsAtomContainer(GraphicsImportComponent ci, void *qtAtomContainerPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetExportSettingsFromAtomContainer(GraphicsImportComponent ci, void *qtAtomContainer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetProgressProc(GraphicsImportComponent ci, ICMProgressProcRecordPtr progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetProgressProc(GraphicsImportComponent ci, ICMProgressProcRecordPtr progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetImageCount(GraphicsImportComponent ci, unsigned long *imageCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetImageIndex(GraphicsImportComponent ci, unsigned long imageIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetImageIndex(GraphicsImportComponent ci, unsigned long *imageIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetDataOffsetAndSize64(GraphicsImportComponent ci, wide *offset, wide *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportReadData64(GraphicsImportComponent ci, void *dataPtr, const wide *dataOffset, unsigned long dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetDataReferenceOffsetAndLimit64(GraphicsImportComponent ci, const wide *offset, const wide *limit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetDataReferenceOffsetAndLimit64(GraphicsImportComponent ci, wide *offset, wide *limit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetDefaultMatrix(GraphicsImportComponent ci, MatrixRecord *defaultMatrix) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetDefaultClip(GraphicsImportComponent ci, RgnHandle *defaultRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetDefaultGraphicsMode(GraphicsImportComponent ci, long *defaultGraphicsMode, RGBColor *defaultOpColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetDefaultSourceRect(GraphicsImportComponent ci, Rect *defaultSourceRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetColorSyncProfile(GraphicsImportComponent ci, Handle *profile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetDestRect(GraphicsImportComponent ci, const Rect *destRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetDestRect(GraphicsImportComponent ci, Rect *destRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportSetFlags(GraphicsImportComponent ci, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetFlags(GraphicsImportComponent ci, long *flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsImportGetBaseDataOffsetAndSize64(GraphicsImportComponent ci, wide *offset, wide *size) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ComponentResult GraphicsImportSetImageIndexToThumbnail(GraphicsImportComponent ci) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult GraphicsImportCreateCGImage(GraphicsImportComponent ci, CGImageRef *imageRefOut, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsImportSaveAsPictureToDataRef(GraphicsImportComponent ci, Handle dataRef, OSType dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsImportSaveAsQuickTimeImageFileToDataRef(GraphicsImportComponent ci, Handle dataRef, OSType dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsImportExportImageFileToDataRef(GraphicsImportComponent ci, OSType fileType, OSType fileCreator, Handle dataRef, OSType dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsImportDoExportImageFileToDataRefDialog(GraphicsImportComponent ci, Handle inDataRef, OSType inDataRefType, CFStringRef prompt, ModalFilterYDUPP filterProc, OSType *outExportedType, Handle *outDataRef, OSType *outDataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsImportSetOverrideSourceColorSyncProfileRef(GraphicsImportComponent ci, CMProfileRef newOverrideSourceProfileRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsImportGetOverrideSourceColorSyncProfileRef(GraphicsImportComponent ci, CMProfileRef *outOverrideSourceProfileRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsImportSetDestinationColorSyncProfileRef(GraphicsImportComponent ci, CMProfileRef newDestinationProfileRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsImportGetDestinationColorSyncProfileRef(GraphicsImportComponent ci, CMProfileRef *outDestinationProfileRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsImportWillUseColorMatching(GraphicsImportComponent ci, Boolean *outWillMatch) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsImportGetGenericColorSyncProfile(GraphicsImportComponent ci, OSType pixelFormat, void *reservedSetToNULL, UInt32 flags, Handle *genericColorSyncProfileOut) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsImportSetReturnGenericColorSyncProfile(GraphicsImportComponent ci, Boolean returnGenericProfilesUnlessDontMatchFlagSet) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsImportGetReturnGenericColorSyncProfile(GraphicsImportComponent ci, Boolean *returnGenericProfilesUnlessDontMatchFlagSet) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsExportDoExport(GraphicsExportComponent ci, unsigned long *actualSizeWritten) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportCanTranscode(GraphicsExportComponent ci, Boolean *canTranscode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportDoTranscode(GraphicsExportComponent ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportCanUseCompressor(GraphicsExportComponent ci, Boolean *canUseCompressor, void *codecSettingsAtomContainerPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportDoUseCompressor(GraphicsExportComponent ci, void *codecSettingsAtomContainer, ImageDescriptionHandle *outDesc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportDoStandaloneExport(GraphicsExportComponent ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetDefaultFileTypeAndCreator(GraphicsExportComponent ci, OSType *fileType, OSType *fileCreator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetDefaultFileNameExtension(GraphicsExportComponent ci, OSType *fileNameExtension) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetMIMETypeList(GraphicsExportComponent ci, void *qtAtomContainerPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportRequestSettings(GraphicsExportComponent ci, ModalFilterYDUPP filterProc, void *yourDataProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetSettingsFromAtomContainer(GraphicsExportComponent ci, void *qtAtomContainer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetSettingsAsAtomContainer(GraphicsExportComponent ci, void *qtAtomContainerPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetSettingsAsText(GraphicsExportComponent ci, Handle *theText) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetDontRecompress(GraphicsExportComponent ci, Boolean dontRecompress) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetDontRecompress(GraphicsExportComponent ci, Boolean *dontRecompress) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetInterlaceStyle(GraphicsExportComponent ci, unsigned long interlaceStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetInterlaceStyle(GraphicsExportComponent ci, unsigned long *interlaceStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetMetaData(GraphicsExportComponent ci, void *userData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetMetaData(GraphicsExportComponent ci, void *userData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetTargetDataSize(GraphicsExportComponent ci, unsigned long targetDataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetTargetDataSize(GraphicsExportComponent ci, unsigned long *targetDataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetCompressionMethod(GraphicsExportComponent ci, long compressionMethod) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetCompressionMethod(GraphicsExportComponent ci, long *compressionMethod) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetCompressionQuality(GraphicsExportComponent ci, CodecQ spatialQuality) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetCompressionQuality(GraphicsExportComponent ci, CodecQ *spatialQuality) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetResolution(GraphicsExportComponent ci, Fixed horizontalResolution, Fixed verticalResolution) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetResolution(GraphicsExportComponent ci, Fixed *horizontalResolution, Fixed *verticalResolution) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetDepth(GraphicsExportComponent ci, long depth) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetDepth(GraphicsExportComponent ci, long *depth) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetColorSyncProfile(GraphicsExportComponent ci, Handle colorSyncProfile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetColorSyncProfile(GraphicsExportComponent ci, Handle *colorSyncProfile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetProgressProc(GraphicsExportComponent ci, ICMProgressProcRecordPtr progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetProgressProc(GraphicsExportComponent ci, ICMProgressProcRecordPtr progressProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetInputDataReference(GraphicsExportComponent ci, Handle dataRef, OSType dataRefType, ImageDescriptionHandle desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetInputDataReference(GraphicsExportComponent ci, Handle *dataRef, OSType *dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetInputFile(GraphicsExportComponent ci, const FSSpec *theFile, ImageDescriptionHandle desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetInputFile(GraphicsExportComponent ci, FSSpec *theFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetInputHandle(GraphicsExportComponent ci, Handle h, ImageDescriptionHandle desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetInputHandle(GraphicsExportComponent ci, Handle *h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetInputPtr(GraphicsExportComponent ci, Ptr p, unsigned long size, ImageDescriptionHandle desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetInputPtr(GraphicsExportComponent ci, Ptr *p, unsigned long *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetInputGraphicsImporter(GraphicsExportComponent ci, GraphicsImportComponent grip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetInputGraphicsImporter(GraphicsExportComponent ci, GraphicsImportComponent *grip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetInputPicture(GraphicsExportComponent ci, PicHandle picture) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetInputPicture(GraphicsExportComponent ci, PicHandle *picture) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetInputGWorld(GraphicsExportComponent ci, GWorldPtr gworld) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetInputGWorld(GraphicsExportComponent ci, GWorldPtr *gworld) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetInputPixmap(GraphicsExportComponent ci, PixMapHandle pixmap) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetInputPixmap(GraphicsExportComponent ci, PixMapHandle *pixmap) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetInputOffsetAndLimit(GraphicsExportComponent ci, unsigned long offset, unsigned long limit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetInputOffsetAndLimit(GraphicsExportComponent ci, unsigned long *offset, unsigned long *limit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportMayExporterReadInputData(GraphicsExportComponent ci, Boolean *mayReadInputData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetInputDataSize(GraphicsExportComponent ci, unsigned long *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportReadInputData(GraphicsExportComponent ci, void *dataPtr, unsigned long dataOffset, unsigned long dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetInputImageDescription(GraphicsExportComponent ci, ImageDescriptionHandle *desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetInputImageDimensions(GraphicsExportComponent ci, Rect *dimensions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetInputImageDepth(GraphicsExportComponent ci, long *inputDepth) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportDrawInputImage(GraphicsExportComponent ci, CGrafPtr gw, GDHandle gd, const Rect *srcRect, const Rect *dstRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetOutputDataReference(GraphicsExportComponent ci, Handle dataRef, OSType dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetOutputDataReference(GraphicsExportComponent ci, Handle *dataRef, OSType *dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetOutputFile(GraphicsExportComponent ci, const FSSpec *theFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetOutputFile(GraphicsExportComponent ci, FSSpec *theFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetOutputHandle(GraphicsExportComponent ci, Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetOutputHandle(GraphicsExportComponent ci, Handle *h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetOutputOffsetAndMaxSize(GraphicsExportComponent ci, unsigned long offset, unsigned long maxSize, Boolean truncateFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetOutputOffsetAndMaxSize(GraphicsExportComponent ci, unsigned long *offset, unsigned long *maxSize, Boolean *truncateFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetOutputFileTypeAndCreator(GraphicsExportComponent ci, OSType fileType, OSType fileCreator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetOutputFileTypeAndCreator(GraphicsExportComponent ci, OSType *fileType, OSType *fileCreator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportWriteOutputData(GraphicsExportComponent ci, const void *dataPtr, unsigned long dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetOutputMark(GraphicsExportComponent ci, unsigned long mark) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportGetOutputMark(GraphicsExportComponent ci, unsigned long *mark) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportReadOutputData(GraphicsExportComponent ci, void *dataPtr, unsigned long dataOffset, unsigned long dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GraphicsExportSetThumbnailEnabled(GraphicsExportComponent ci, Boolean enableThumbnail, long maxThumbnailWidth, long maxThumbnailHeight) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ComponentResult GraphicsExportGetThumbnailEnabled(GraphicsExportComponent ci, Boolean *thumbnailEnabled, long *maxThumbnailWidth, long *maxThumbnailHeight) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ComponentResult GraphicsExportSetExifEnabled(GraphicsExportComponent ci, Boolean enableExif) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ComponentResult GraphicsExportGetExifEnabled(GraphicsExportComponent ci, Boolean *exifEnabled) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ComponentResult GraphicsExportSetInputCGImage(GraphicsExportComponent ci, CGImageRef imageRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsExportGetInputCGImage(GraphicsExportComponent ci, CGImageRef *imageRefOut) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsExportSetInputCGBitmapContext(GraphicsExportComponent ci, CGContextRef bitmapContextRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsExportGetInputCGBitmapContext(GraphicsExportComponent ci, CGContextRef *bitmapContextRefOut) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsExportSetFlags(GraphicsExportComponent ci, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult GraphicsExportGetFlags(GraphicsExportComponent ci, UInt32 *flagsOut) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef void (*DataHCompletionProcPtr)(Ptr request, long refcon, OSErr err);
typedef DataHCompletionProcPtr DataHCompletionUPP;
extern DataHCompletionUPP NewDataHCompletionUPP(DataHCompletionProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataHCompletionUPP(DataHCompletionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDataHCompletionUPP(Ptr request, long refcon, OSErr err, DataHCompletionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct DataHScheduleRecord {
    TimeRecord timeNeededBy;
    long extendedID;
    long extendedVers;
    Fixed priority;
};

typedef DataHScheduleRecord *DataHSchedulePtr;

struct DataHVolumeListRecord {
    short vRefNum;
    long flags;
};

typedef DataHVolumeListRecord *DataHVolumeListPtr;

typedef DataHVolumeListRecord **DataHVolumeList;

typedef OSType *DataHFileTypeOrderingPtr;

typedef OSType **DataHFileTypeOrderingHandle;

extern ComponentResult DataHGetData(DataHandler dh, Handle h, long hOffset, long offset, long size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHPutData(DataHandler dh, Handle h, long hOffset, long *offset, long size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHFlushData(DataHandler dh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHOpenForWrite(DataHandler dh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHCloseForWrite(DataHandler dh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHOpenForRead(DataHandler dh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHCloseForRead(DataHandler dh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHSetDataRef(DataHandler dh, Handle dataRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetDataRef(DataHandler dh, Handle *dataRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHCompareDataRef(DataHandler dh, Handle dataRef, Boolean *equal) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHTask(DataHandler dh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHScheduleData(DataHandler dh, Ptr PlaceToPutDataPtr, long FileOffset, long DataSize, long RefCon, DataHSchedulePtr scheduleRec, DataHCompletionUPP CompletionRtn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHFinishData(DataHandler dh, Ptr PlaceToPutDataPtr, Boolean Cancel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHFlushCache(DataHandler dh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHResolveDataRef(DataHandler dh, Handle theDataRef, Boolean *wasChanged, Boolean userInterfaceAllowed) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetFileSize(DataHandler dh, long *fileSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHCanUseDataRef(DataHandler dh, Handle dataRef, long *useFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetVolumeList(DataHandler dh, DataHVolumeList *volumeList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHWrite(DataHandler dh, Ptr data, long offset, long size, DataHCompletionUPP completion, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHPreextend(DataHandler dh, unsigned long maxToAdd, unsigned long *spaceAdded) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHSetFileSize(DataHandler dh, long fileSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetFreeSpace(DataHandler dh, unsigned long *freeSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHCreateFile(DataHandler dh, OSType creator, Boolean deleteExisting) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetPreferredBlockSize(DataHandler dh, long *blockSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetDeviceIndex(DataHandler dh, long *deviceIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHIsStreamingDataHandler(DataHandler dh, Boolean *yes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetDataInBuffer(DataHandler dh, long startOffset, long *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetScheduleAheadTime(DataHandler dh, long *millisecs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHSetCacheSizeLimit(DataHandler dh, Size cacheSizeLimit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetCacheSizeLimit(DataHandler dh, Size *cacheSizeLimit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetMovie(DataHandler dh, Movie *theMovie, short *id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHAddMovie(DataHandler dh, Movie theMovie, short *id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHUpdateMovie(DataHandler dh, Movie theMovie, short id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHDoesBuffer(DataHandler dh, Boolean *buffersReads, Boolean *buffersWrites) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetFileName(DataHandler dh, Str255 str) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetAvailableFileSize(DataHandler dh, long *fileSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetMacOSFileType(DataHandler dh, OSType *fileType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetMIMEType(DataHandler dh, Str255 mimeType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHSetDataRefWithAnchor(DataHandler dh, Handle anchorDataRef, OSType dataRefType, Handle dataRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetDataRefWithAnchor(DataHandler dh, Handle anchorDataRef, OSType dataRefType, Handle *dataRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHSetMacOSFileType(DataHandler dh, OSType fileType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHSetTimeBase(DataHandler dh, TimeBase tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetInfoFlags(DataHandler dh, UInt32 *flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHScheduleData64(DataHandler dh, Ptr PlaceToPutDataPtr, const wide *FileOffset, long DataSize, long RefCon, DataHSchedulePtr scheduleRec, DataHCompletionUPP CompletionRtn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHWrite64(DataHandler dh, Ptr data, const wide *offset, long size, DataHCompletionUPP completion, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetFileSize64(DataHandler dh, wide *fileSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHPreextend64(DataHandler dh, const wide *maxToAdd, wide *spaceAdded) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHSetFileSize64(DataHandler dh, const wide *fileSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetFreeSpace64(DataHandler dh, wide *freeSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHAppend64(DataHandler dh, void *data, wide *fileOffset, unsigned long size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHReadAsync(DataHandler dh, void *dataPtr, UInt32 dataSize, const wide *dataOffset, DataHCompletionUPP completion, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHPollRead(DataHandler dh, void *dataPtr, UInt32 *dataSizeSoFar) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetDataAvailability(DataHandler dh, long offset, long len, long *missing_offset, long *missing_len) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetFileSizeAsync(DataHandler dh, wide *fileSize, DataHCompletionUPP completionRtn, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetDataRefAsType(DataHandler dh, OSType requestedType, Handle *dataRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHSetDataRefExtension(DataHandler dh, Handle extension, OSType idType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetDataRefExtension(DataHandler dh, Handle *extension, OSType idType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetMovieWithFlags(DataHandler dh, Movie *theMovie, short *id, short flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetFileTypeOrdering(DataHandler dh, DataHFileTypeOrderingHandle *orderingListHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHCreateFileWithFlags(DataHandler dh, OSType creator, Boolean deleteExisting, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetMIMETypeAsync(DataHandler dh, Str255 mimeType, DataHCompletionUPP completionRtn, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetInfo(DataHandler dh, OSType what, void *info) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ComponentResult DataHSetIdleManager(DataHandler dh, IdleManager im) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult DataHDeleteFile(DataHandler dh) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult DataHSetMovieUsageFlags(DataHandler dh, long flags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult DataHUseTemporaryDataRef(DataHandler dh, long inFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult DataHGetTemporaryDataRefCapabilities(DataHandler dh, long *outUnderstoodFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult DataHRenameFile(DataHandler dh, Handle newDataRef) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult DataHGetAvailableFileSize64(DataHandler dh, wide *fileSize) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult DataHGetDataAvailability64(DataHandler dh, const wide *offset, long len, wide *missing_offset, long *missing_len) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult DataHPlaybackHints(DataHandler dh, long flags, unsigned long minFileOffset, unsigned long maxFileOffset, long bytesPerSecond) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHPlaybackHints64(DataHandler dh, long flags, const wide *minFileOffset, const wide *maxFileOffset, long bytesPerSecond) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHGetDataRate(DataHandler dh, long flags, long *bytesPerSecond) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataHSetTimeHints(DataHandler dh, long flags, long bandwidthPriority, TimeScale scale, TimeValue minTime, TimeValue maxTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockGetTime(ComponentInstance aClock, TimeRecord *out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockGetRate(ComponentInstance aClock, Fixed *rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockGetRateChangeConstraints(ComponentInstance aClock, TimeRecord *minimumDelay, TimeRecord *maximumDelay) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult ClockGetTimesForRateChange(ComponentInstance aClock, Fixed fromRate, Fixed toRate, TimeRecord *currentTime, TimeRecord *preferredTime, TimeRecord *safeIncrementForPreferredTime) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef OSErr (*MovieExportGetPropertyProcPtr)(void *refcon, long trackID, OSType propertyType, void *propertyValue);
typedef MovieExportGetPropertyProcPtr MovieExportGetPropertyUPP;
extern MovieExportGetPropertyUPP NewMovieExportGetPropertyUPP(MovieExportGetPropertyProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMovieExportGetPropertyUPP(MovieExportGetPropertyUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeMovieExportGetPropertyUPP(void *refcon, long trackID, OSType propertyType, void *propertyValue, MovieExportGetPropertyUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct MovieExportGetDataParams {
    long recordSize;
    long trackID;
    TimeScale sourceTimeScale;
    TimeValue requestedTime;
    TimeValue actualTime;
    Ptr dataPtr;
    long dataSize;
    SampleDescriptionHandle desc;
    OSType descType;
    long descSeed;
    long requestedSampleCount;
    long actualSampleCount;
    TimeValue durationPerSample;
    long sampleFlags;
};

typedef OSErr (*MovieExportGetDataProcPtr)(void *refCon, MovieExportGetDataParams *params);
typedef MovieExportGetDataProcPtr MovieExportGetDataUPP;
extern MovieExportGetDataUPP NewMovieExportGetDataUPP(MovieExportGetDataProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMovieExportGetDataUPP(MovieExportGetDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeMovieExportGetDataUPP(void *refCon, MovieExportGetDataParams *params, MovieExportGetDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*MovieExportStageReachedCallbackProcPtr)(OSType inStage, Movie inMovie, ComponentInstance inDataHandler, Handle inDataRef, OSType inDataRefType, void *refCon);
typedef MovieExportStageReachedCallbackProcPtr MovieExportStageReachedCallbackUPP;
extern MovieExportStageReachedCallbackUPP NewMovieExportStageReachedCallbackUPP(MovieExportStageReachedCallbackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern void DisposeMovieExportStageReachedCallbackUPP(MovieExportStageReachedCallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSErr InvokeMovieExportStageReachedCallbackUPP(OSType inStage, Movie inMovie, ComponentInstance inDataHandler, Handle inDataRef, OSType inDataRefType, void *refCon, MovieExportStageReachedCallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef ComponentInstance MovieImportComponent;

extern ComponentResult MovieImportDataRef(MovieImportComponent ci, Handle dataRef, OSType dataRefType, Movie theMovie, Track targetTrack, Track *usedTrack, TimeValue atTime, TimeValue *addedDuration, long inFlags, long *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportDoUserDialogDataRef(MovieImportComponent ci, Handle dataRef, OSType dataRefType, Boolean *canceled) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult MovieImportGetMIMETypeList(MovieImportComponent ci, QTAtomContainer *mimeInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetOffsetAndLimit(MovieImportComponent ci, unsigned long offset, unsigned long limit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetOffsetAndLimit64(MovieImportComponent ci, const wide *offset, const wide *limit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportGetSettingsAsAtomContainer(MovieImportComponent ci, QTAtomContainer *settings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetSettingsFromAtomContainer(MovieImportComponent ci, QTAtomContainer settings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetMediaDataRef(MovieImportComponent ci, Handle dataRef, OSType dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult MovieImportValidate(MovieImportComponent ci, const FSSpec *theFile, Handle theData, Boolean *valid) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportValidateDataRef(MovieImportComponent ci, Handle dataRef, OSType dataRefType, UInt8 *valid) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportGetFileType(MovieImportComponent ci, OSType *fileType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportGetDestinationMediaType(MovieImportComponent ci, OSType *mediaType) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult MovieImportGetSampleDescription(MovieImportComponent ci, SampleDescriptionHandle *desc, OSType *mediaType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportGetAuxiliaryDataType(MovieImportComponent ci, Handle dataRef, OSType dataRefType, OSType *auxType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportIdle(MovieImportComponent ci, long inFlags, long *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportGetLoadState(MovieImportComponent ci, long *importerLoadState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportGetMaxLoadedTime(MovieImportComponent ci, TimeValue *time) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportEstimateCompletionTime(MovieImportComponent ci, TimeRecord *time) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetDontBlock(MovieImportComponent ci, Boolean dontBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportGetDontBlock(MovieImportComponent ci, Boolean *willBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetIdleManager(MovieImportComponent ci, IdleManager im) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult MovieImportSetNewMovieFlags(MovieImportComponent ci, long newMovieFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef ComponentInstance MovieExportComponent;

extern ComponentResult MovieExportToDataRef(MovieExportComponent ci, Handle dataRef, OSType dataRefType, Movie theMovie, Track onlyThisTrack, TimeValue startTime, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportFromProceduresToDataRef(MovieExportComponent ci, Handle dataRef, OSType dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportAddDataSource(MovieExportComponent ci, OSType trackType, TimeScale scale, long *trackID, MovieExportGetPropertyUPP getPropertyProc, MovieExportGetDataUPP getDataProc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportValidate(MovieExportComponent ci, Movie theMovie, Track onlyThisTrack, Boolean *valid) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportGetSettingsAsAtomContainer(MovieExportComponent ci, QTAtomContainer *settings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportSetSettingsFromAtomContainer(MovieExportComponent ci, QTAtomContainer settings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportGetFileNameExtension(MovieExportComponent ci, OSType *extension) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportGetShortFileTypeString(MovieExportComponent ci, Str255 typeString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportGetSourceMediaType(MovieExportComponent ci, OSType *mediaType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportSetGetMoviePropertyProc(MovieExportComponent ci, MovieExportGetPropertyUPP getPropertyProc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportGetCreatorType(MovieExportComponent ci, OSType *creator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportSetSampleDescription(MovieExportComponent ci, SampleDescriptionHandle desc, OSType mediaType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportNewGetDataAndPropertiesProcs(MovieExportComponent ci, OSType trackType, TimeScale *scale, Movie theMovie, Track theTrack, TimeValue startTime, TimeValue duration, MovieExportGetPropertyUPP *getPropertyProc, MovieExportGetDataUPP *getDataProc, void **refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportDisposeGetDataAndPropertiesProcs(MovieExportComponent ci, MovieExportGetPropertyUPP getPropertyProc, MovieExportGetDataUPP getDataProc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentInstance TextExportComponent;

struct TextDisplayData {
    long displayFlags;
    long textJustification;
    RGBColor bgColor;
    Rect textBox;
    short beginHilite;
    short endHilite;
    RGBColor hiliteColor;
    Boolean doHiliteColor;
    SInt8 filler;
    TimeValue scrollDelayDur;
    Point dropShadowOffset;
    short dropShadowTransparency;
};

typedef TextDisplayData *TextDisplayDataPtr;

extern ComponentResult TextExportGetDisplayData(TextExportComponent ci, TextDisplayData *textDisplay) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextExportGetTimeFraction(TextExportComponent ci, long *movieTimeFraction) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextExportSetTimeFraction(TextExportComponent ci, long movieTimeFraction) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextExportGetSettings(TextExportComponent ci, long *setting) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextExportSetSettings(TextExportComponent ci, long setting) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MIDIImportGetSettings(TextExportComponent ci, long *setting) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MIDIImportSetSettings(TextExportComponent ci, long setting) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct XMLDocRecord *XMLDoc;

typedef ComponentResult (*StartDocumentHandlerProcPtr)(long refcon);
typedef StartDocumentHandlerProcPtr StartDocumentHandlerUPP;
extern StartDocumentHandlerUPP NewStartDocumentHandlerUPP(StartDocumentHandlerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeStartDocumentHandlerUPP(StartDocumentHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeStartDocumentHandlerUPP(long refcon, StartDocumentHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*EndDocumentHandlerProcPtr)(long refcon);
typedef EndDocumentHandlerProcPtr EndDocumentHandlerUPP;
extern EndDocumentHandlerUPP NewEndDocumentHandlerUPP(EndDocumentHandlerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeEndDocumentHandlerUPP(EndDocumentHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeEndDocumentHandlerUPP(long refcon, EndDocumentHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*StartElementHandlerProcPtr)(const char *name, const char **atts, long refcon);
typedef StartElementHandlerProcPtr StartElementHandlerUPP;
extern StartElementHandlerUPP NewStartElementHandlerUPP(StartElementHandlerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeStartElementHandlerUPP(StartElementHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeStartElementHandlerUPP(const char *name, const char **atts, long refcon, StartElementHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*EndElementHandlerProcPtr)(const char *name, long refcon);
typedef EndElementHandlerProcPtr EndElementHandlerUPP;
extern EndElementHandlerUPP NewEndElementHandlerUPP(EndElementHandlerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeEndElementHandlerUPP(EndElementHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeEndElementHandlerUPP(const char *name, long refcon, EndElementHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*CharDataHandlerProcPtr)(const char *charData, long refcon);
typedef CharDataHandlerProcPtr CharDataHandlerUPP;
extern CharDataHandlerUPP NewCharDataHandlerUPP(CharDataHandlerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCharDataHandlerUPP(CharDataHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeCharDataHandlerUPP(const char *charData, long refcon, CharDataHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*PreprocessInstructionHandlerProcPtr)(const char *name, const char *constatts[], long refcon);
typedef PreprocessInstructionHandlerProcPtr PreprocessInstructionHandlerUPP;
extern PreprocessInstructionHandlerUPP NewPreprocessInstructionHandlerUPP(PreprocessInstructionHandlerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposePreprocessInstructionHandlerUPP(PreprocessInstructionHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokePreprocessInstructionHandlerUPP(const char *name, const char *constatts[], long refcon, PreprocessInstructionHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*CommentHandlerProcPtr)(const char *comment, long refcon);
typedef CommentHandlerProcPtr CommentHandlerUPP;
extern CommentHandlerUPP NewCommentHandlerUPP(CommentHandlerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCommentHandlerUPP(CommentHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeCommentHandlerUPP(const char *comment, long refcon, CommentHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*CDataHandlerProcPtr)(const char *cdata, long refcon);
typedef CDataHandlerProcPtr CDataHandlerUPP;
extern CDataHandlerUPP NewCDataHandlerUPP(CDataHandlerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void DisposeCDataHandlerUPP(CDataHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern ComponentResult InvokeCDataHandlerUPP(const char *cdata, long refcon, CDataHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult XMLParseDataRef(ComponentInstance aParser, Handle dataRef, OSType dataRefType, long parseFlags, XMLDoc *document) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseFile(ComponentInstance aParser, ConstFSSpecPtr fileSpec, long parseFlags, XMLDoc *document) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseDisposeXMLDoc(ComponentInstance aParser, XMLDoc document) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseGetDetailedParseError(ComponentInstance aParser, long *errorLine, StringPtr errDesc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseAddElement(ComponentInstance aParser, char *elementName, UInt32 nameSpaceID, UInt32 *elementID, long elementFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseAddAttribute(ComponentInstance aParser, UInt32 elementID, UInt32 nameSpaceID, char *attributeName, UInt32 *attributeID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseAddMultipleAttributes(ComponentInstance aParser, UInt32 elementID, UInt32 *nameSpaceIDs, char *attributeNames, UInt32 *attributeIDs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseAddAttributeAndValue(ComponentInstance aParser, UInt32 elementID, UInt32 nameSpaceID, char *attributeName, UInt32 *attributeID, UInt32 attributeValueKind, void *attributeValueKindInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseAddMultipleAttributesAndValues(ComponentInstance aParser, UInt32 elementID, UInt32 *nameSpaceIDs, char *attributeNames, UInt32 *attributeIDs, UInt32 *attributeValueKinds, void **attributeValueKindInfos) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseAddAttributeValueKind(ComponentInstance aParser, UInt32 elementID, UInt32 attributeID, UInt32 attributeValueKind, void *attributeValueKindInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseAddNameSpace(ComponentInstance aParser, char *nameSpaceURL, UInt32 *nameSpaceID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseSetOffsetAndLimit(ComponentInstance aParser, UInt32 offset, UInt32 limit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseSetEventParseRefCon(ComponentInstance aParser, long refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseSetStartDocumentHandler(ComponentInstance aParser, StartDocumentHandlerUPP startDocument) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseSetEndDocumentHandler(ComponentInstance aParser, EndDocumentHandlerUPP endDocument) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseSetStartElementHandler(ComponentInstance aParser, StartElementHandlerUPP startElement) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseSetEndElementHandler(ComponentInstance aParser, EndElementHandlerUPP endElement) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseSetCharDataHandler(ComponentInstance aParser, CharDataHandlerUPP charData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseSetPreprocessInstructionHandler(ComponentInstance aParser, PreprocessInstructionHandlerUPP preprocessInstruction) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseSetCommentHandler(ComponentInstance aParser, CommentHandlerUPP comment) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult XMLParseSetCDataHandler(ComponentInstance aParser, CDataHandlerUPP cdata) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#if !__LP64__
struct TimeCodeTime {
    UInt8 hours;
    UInt8 minutes;
    UInt8 seconds;
    UInt8 frames;
};
#endif

#if !__LP64__
struct TimeCodeCounter {
    long counter;
};
#endif

#if !__LP64__
union TimeCodeRecord {
    TimeCodeTime t;
    TimeCodeCounter c;
};
#endif

struct TimeCodeDef {
#if __LP64__
    SInt32 flags;
#else
    long flags;
#endif
    TimeScale fTimeScale;
    TimeValue frameDuration;
    UInt8 numFrames;
    UInt8 padding;
};

struct TimeCodeDescription {
    long descSize;
    long dataFormat;
    long resvd1;
    short resvd2;
    short dataRefIndex;
    long flags;
    TimeCodeDef timeCodeDef;
    long srcRef[1];
};

typedef TimeCodeDescription *TimeCodeDescriptionPtr;

typedef TimeCodeDescription **TimeCodeDescriptionHandle;

#if !__LP64__
struct TCTextOptions {
    short txFont;
    short txFace;
    short txSize;
    short pad;
    RGBColor foreColor;
    RGBColor backColor;
};
#endif

typedef TCTextOptions *TCTextOptionsPtr;

extern HandlerError TCGetCurrentTimeCode(MediaHandler mh, long *frameNum, TimeCodeDef *tcdef, TimeCodeRecord *tcrec, UserData *srcRefH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern HandlerError TCGetTimeCodeAtTime(MediaHandler mh, TimeValue mediaTime, long *frameNum, TimeCodeDef *tcdef, TimeCodeRecord *tcdata, UserData *srcRefH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern HandlerError TCTimeCodeToString(MediaHandler mh, TimeCodeDef *tcdef, TimeCodeRecord *tcrec, StringPtr tcStr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern HandlerError TCTimeCodeToFrameNumber(MediaHandler mh, TimeCodeDef *tcdef, TimeCodeRecord *tcrec, long *frameNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern HandlerError TCFrameNumberToTimeCode(MediaHandler mh, long frameNumber, TimeCodeDef *tcdef, TimeCodeRecord *tcrec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern HandlerError TCGetSourceRef(MediaHandler mh, TimeCodeDescriptionHandle tcdH, UserData *srefH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern HandlerError TCSetSourceRef(MediaHandler mh, TimeCodeDescriptionHandle tcdH, UserData srefH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern HandlerError TCSetTimeCodeFlags(MediaHandler mh, long flags, long flagsMask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern HandlerError TCGetTimeCodeFlags(MediaHandler mh, long *flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern HandlerError TCSetDisplayOptions(MediaHandler mh, TCTextOptionsPtr textOptions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern HandlerError TCGetDisplayOptions(MediaHandler mh, TCTextOptionsPtr textOptions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentInstance TweenerComponent;

typedef ComponentResult (*TweenerDataProcPtr)(struct TweenRecord *tr, void *tweenData, long tweenDataSize, long dataDescSeed, Handle dataDesc, ICMCompletionProcRecordPtr asyncCompletionProc, UniversalProcPtr transferProc, void *refCon);
typedef TweenerDataProcPtr TweenerDataUPP;
extern TweenerDataUPP NewTweenerDataUPP(TweenerDataProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTweenerDataUPP(TweenerDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeTweenerDataUPP(struct TweenRecord *tr, void *tweenData, long tweenDataSize, long dataDescSeed, Handle dataDesc, ICMCompletionProcRecordPtr asyncCompletionProc, UniversalProcPtr transferProc, void *refCon, TweenerDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct TweenRecord {
    long version;
    QTAtomContainer container;
    QTAtom tweenAtom;
    QTAtom dataAtom;
    Fixed percent;
    TweenerDataUPP dataProc;
    void *private1;
    void *private2;
};

extern ComponentResult TweenerInitialize(TweenerComponent tc, QTAtomContainer container, QTAtom tweenAtom, QTAtom dataAtom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TweenerDoTween(TweenerComponent tc, TweenRecord *tr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TweenerReset(TweenerComponent tc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTNewTween(QTTweener *tween, QTAtomContainer container, QTAtom tweenAtom, TimeValue maxTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QTDisposeTween(QTTweener tween) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTDoTween(QTTweener tween, TimeValue atTime, Handle result, long *resultSize, TweenerDataUPP tweenDataProc, void *tweenDataRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct gxPoint {
    Fixed x;
    Fixed y;
};
#endif

#if !__LP64__
struct gxPath {
    long vectors;
    long controlBits[1];
    gxPoint vector[1];
};
#endif

#if !__LP64__
struct gxPaths {
    long contours;
    gxPath contour[1];
};
#endif

extern ComponentResult CurveAddAtomToVectorStream(ComponentInstance effect, OSType atomType, Size atomSize, void *pAtomData, Handle vectorStream) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CurveAddPathAtomToVectorStream(ComponentInstance effect, Handle pathData, Handle vectorStream) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CurveAddZeroAtomToVectorStream(ComponentInstance effect, Handle vectorStream) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CurveGetAtomDataFromVectorStream(ComponentInstance effect, Handle vectorStream, long atomType, long *dataSize, Ptr *dataPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CurveCreateVectorStream(ComponentInstance effect, Handle *pStream) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CurveCountPointsInPath(ComponentInstance effect, gxPaths *aPath, unsigned long contourIndex, unsigned long *pCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CurveGetLength(ComponentInstance effect, gxPaths *target, long index, wide *wideLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CurveLengthToPoint(ComponentInstance effect, gxPaths *target, long index, Fixed length, FixedPoint *location, FixedPoint *tangent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CurveNewPath(ComponentInstance effect, Handle *pPath) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CurveGetNearestPathPoint(ComponentInstance effect, gxPaths *aPath, FixedPoint *thePoint, unsigned long *contourIndex, unsigned long *pointIndex, Fixed *theDelta) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CurvePathPointToLength(ComponentInstance ci, gxPaths *aPath, Fixed startDist, Fixed endDist, FixedPoint *thePoint, Fixed *pLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CurveInsertPointIntoPath(ComponentInstance effect, gxPoint *aPoint, Handle thePath, unsigned long contourIndex, unsigned long pointIndex, Boolean ptIsOnPath) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CurveGetPathPoint(ComponentInstance effect, gxPaths *aPath, unsigned long contourIndex, unsigned long pointIndex, gxPoint *thePoint, Boolean *ptIsOnPath) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CurveSetPathPoint(ComponentInstance effect, gxPaths *aPath, unsigned long contourIndex, unsigned long pointIndex, gxPoint *thePoint, Boolean ptIsOnPath) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentInstance QTVideoOutputComponent;

extern ComponentResult QTVideoOutputGetDisplayModeList(QTVideoOutputComponent vo, QTAtomContainer *outputs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputGetCurrentClientName(QTVideoOutputComponent vo, Str255 str) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputSetClientName(QTVideoOutputComponent vo, ConstStr255Param str) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputGetClientName(QTVideoOutputComponent vo, Str255 str) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputBegin(QTVideoOutputComponent vo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputEnd(QTVideoOutputComponent vo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputSetDisplayMode(QTVideoOutputComponent vo, long displayModeID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputGetDisplayMode(QTVideoOutputComponent vo, long *displayModeID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputCustomConfigureDisplay(QTVideoOutputComponent vo, ModalFilterUPP filter) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputSaveState(QTVideoOutputComponent vo, QTAtomContainer *state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputRestoreState(QTVideoOutputComponent vo, QTAtomContainer state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputGetGWorld(QTVideoOutputComponent vo, GWorldPtr *gw) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputGetGWorldParameters(QTVideoOutputComponent vo, Ptr *baseAddr, long *rowBytes, CTabHandle *colorTable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputGetIndSoundOutput(QTVideoOutputComponent vo, long index, Component *outputComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputGetClock(QTVideoOutputComponent vo, ComponentInstance *clock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputSetEchoPort(QTVideoOutputComponent vo, CGrafPtr echoPort) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputGetIndImageDecompressor(QTVideoOutputComponent vo, long index, Component *codec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTVideoOutputBaseSetEchoPort(QTVideoOutputComponent vo, CGrafPtr echoPort) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult QTVideoOutputCopyIndAudioOutputDeviceUID(QTVideoOutputComponent vo, long index, CFStringRef *audioDeviceUID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef struct SGOutputRecord *SGOutput;

typedef ComponentInstance SGChannel;

struct SeqGrabExtendedFrameInfo {
    wide frameOffset;
    long frameTime;
    long frameSize;
    SGChannel frameChannel;
    long frameRefCon;
    SGOutput frameOutput;
};

typedef SeqGrabExtendedFrameInfo *SeqGrabExtendedFrameInfoPtr;

typedef ComponentInstance SeqGrabComponent;

extern ComponentResult SGNewOutput(SeqGrabComponent s, Handle dataRef, OSType dataRefType, long whereFlags, SGOutput *sgOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGDisposeOutput(SeqGrabComponent s, SGOutput sgOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetOutputFlags(SeqGrabComponent s, SGOutput sgOut, long whereFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelOutput(SeqGrabComponent s, SGChannel c, SGOutput sgOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetDataOutputStorageSpaceRemaining(SeqGrabComponent s, SGOutput sgOut, unsigned long *space) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetDataOutputStorageSpaceRemaining64(SeqGrabComponent s, SGOutput sgOut, wide *space) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetStorageSpaceRemaining64(SeqGrabComponent s, wide *bytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGHandleUpdateEvent(SeqGrabComponent s, const EventRecord *event, Boolean *handled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetOutputNextOutput(SeqGrabComponent s, SGOutput sgOut, SGOutput nextOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetOutputNextOutput(SeqGrabComponent s, SGOutput sgOut, SGOutput *nextOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetOutputMaximumOffset(SeqGrabComponent s, SGOutput sgOut, const wide *maxOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetOutputMaximumOffset(SeqGrabComponent s, SGOutput sgOut, wide *maxOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetOutputDataReference(SeqGrabComponent s, SGOutput sgOut, Handle *dataRef, OSType *dataRefType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGWriteExtendedMovieData(SeqGrabComponent s, SGChannel c, Ptr p, long len, wide *offset, SGOutput *sgOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGAddExtendedFrameReference(SeqGrabComponent s, SeqGrabExtendedFrameInfoPtr frameInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetNextExtendedFrameReference(SeqGrabComponent s, SeqGrabExtendedFrameInfoPtr frameInfo, TimeValue *frameDuration, long *frameNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGAddExtendedMovieData(SeqGrabComponent s, SGChannel c, Ptr p, long len, wide *offset, long chRefCon, TimeValue time, short writeType, SGOutput *whichOutput) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGAddOutputDataRefToMedia(SeqGrabComponent s, SGOutput sgOut, Media theMedia, SampleDescriptionHandle desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetSettingsSummary(SeqGrabComponent s, Handle summaryText) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult SGSetDataRef(SeqGrabComponent s, Handle dataRef, OSType dataRefType, long whereFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetDataRef(SeqGrabComponent s, Handle *dataRef, OSType *dataRefType, long *whereFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetMode(SeqGrabComponent s, Boolean *previewMode, Boolean *recordMode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelRefCon(SGChannel c, long *refCon) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult SGGetChannelTimeBase(SGChannel c, TimeBase *tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGChannelPutPicture(SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGChannelSetRequestedDataRate(SGChannel c, long bytesPerSecond) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGChannelGetRequestedDataRate(SGChannel c, long *bytesPerSecond) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGChannelSetDataSourceName(SGChannel c, ConstStr255Param name, ScriptCode scriptTag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGChannelGetDataSourceName(SGChannel c, Str255 name, ScriptCode *scriptTag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGChannelSetCodecSettings(SGChannel c, Handle settings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGChannelGetCodecSettings(SGChannel c, Handle *settings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelDeviceAndInputNames(SGChannel c, Str255 outDeviceName, Str255 outInputName, short *outInputNumber) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult SGSetChannelDeviceInput(SGChannel c, short inInputNumber) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult SGSetChannelSettingsStateChanging(SGChannel c, UInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult SGSetPreferredPacketSize(SGChannel c, long preferredPacketSizeInBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetPreferredPacketSize(SGChannel c, long *preferredPacketSizeInBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetUserVideoCompressorList(SGChannel c, Handle compressorTypes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetUserVideoCompressorList(SGChannel c, Handle *compressorTypes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetAdditionalSoundRates(SGChannel c, Handle rates) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetAdditionalSoundRates(SGChannel c, Handle *rates) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelGetDitl(SeqGrabComponent s, Handle *ditl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelGetTitle(SeqGrabComponent s, Str255 title) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*SGModalFilterProcPtr)(DialogPtr, EventRecord*, SInt16*, SInt32);
typedef SGModalFilterProcPtr SGModalFilterUPP;
extern SGModalFilterUPP NewSGModalFilterUPP(SGModalFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSGModalFilterUPP(SGModalFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeSGModalFilterUPP(DialogPtr, EventRecord*, SInt16*, SInt32, SGModalFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelSetEventFilter(SeqGrabComponent s, SGModalFilterUPP proc, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelGetDITLForSize(SeqGrabComponent s, Handle *ditl, Point *requestedSize) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ComponentResult SGSetFontName(SGChannel c, StringPtr pstr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetFontSize(SGChannel c, short fontSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetTextForeColor(SGChannel c, RGBColor *theColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetTextBackColor(SGChannel c, RGBColor *theColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetJustification(SGChannel c, short just) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetTextReturnToSpaceValue(SGChannel c, short *rettospace) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetTextReturnToSpaceValue(SGChannel c, short rettospace) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetInstrument(SGChannel c, ToneDescription *td) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetInstrument(SGChannel c, ToneDescription *td) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentInstance VideoDigitizerComponent;

typedef ComponentResult VideoDigitizerError;

extern VideoDigitizerError VDSetDataRate(VideoDigitizerComponent ci, long bytesPerSecond) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetTimeCode(VideoDigitizerComponent ci, TimeRecord *atTime, void *timeCodeFormat, void *timeCodeTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDUseSafeBuffers(VideoDigitizerComponent ci, Boolean useSafeBuffers) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetSoundInputSource(VideoDigitizerComponent ci, long videoInput, long *soundInput) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetCompressionTime(VideoDigitizerComponent ci, OSType compressionType, short depth, Rect *srcRect, CodecQ *spatialQuality, CodecQ *temporalQuality, unsigned long *compressTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetPreferredPacketSize(VideoDigitizerComponent ci, long preferredPacketSizeInBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetPreferredImageDimensions(VideoDigitizerComponent ci, long width, long height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetPreferredImageDimensions(VideoDigitizerComponent ci, long *width, long *height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetInputName(VideoDigitizerComponent ci, long videoInput, Str255 name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetDestinationPort(VideoDigitizerComponent ci, CGrafPtr destPort) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetDeviceNameAndFlags(VideoDigitizerComponent ci, Str255 outName, UInt32 *outNameFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern VideoDigitizerError VDCaptureStateChanging(VideoDigitizerComponent ci, UInt32 inStateFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern VideoDigitizerError VDGetUniqueIDs(VideoDigitizerComponent ci, UInt64 *outDeviceID, UInt64 *outInputID) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern VideoDigitizerError VDSelectUniqueIDs(VideoDigitizerComponent ci, const UInt64 *inDeviceID, const UInt64 *inInputID) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern VideoDigitizerError VDCopyPreferredAudioDevice(VideoDigitizerComponent ci, CFStringRef *outAudioDeviceUID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern VideoDigitizerError VDIIDCGetFeatures(VideoDigitizerComponent ci, QTAtomContainer *container) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern VideoDigitizerError VDIIDCSetFeatures(VideoDigitizerComponent ci, QTAtomContainer container) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern VideoDigitizerError VDIIDCGetDefaultFeatures(VideoDigitizerComponent ci, QTAtomContainer *container) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern VideoDigitizerError VDIIDCGetCSRData(VideoDigitizerComponent ci, Boolean offsetFromUnitBase, UInt32 offset, UInt32 *data) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern VideoDigitizerError VDIIDCSetCSRData(VideoDigitizerComponent ci, Boolean offsetFromUnitBase, UInt32 offset, UInt32 data) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern VideoDigitizerError VDIIDCGetFeaturesForSpecifier(VideoDigitizerComponent ci, OSType specifier, QTAtomContainer *container) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ComponentResult SCSetCompressFlags(ComponentInstance ci, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCGetCompressFlags(ComponentInstance ci, long *flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCGetSettingsAsText(ComponentInstance ci, Handle *text) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCGetSettingsAsAtomContainer(ComponentInstance ci, QTAtomContainer *settings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCSetSettingsFromAtomContainer(ComponentInstance ci, QTAtomContainer settings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCCompressSequenceFrameAsync(ComponentInstance ci, PixMapHandle src, const Rect *srcRect, Handle *data, long *dataSize, short *notSyncFlag, ICMCompletionProcRecordPtr asyncCompletionProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCAsyncIdle(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*SCModalFilterProcPtr)(DialogPtr, EventRecord*, SInt16*, SInt32);
typedef SCModalFilterProcPtr SCModalFilterUPP;
extern SCModalFilterUPP NewSCModalFilterUPP(SCModalFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSCModalFilterUPP(SCModalFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeSCModalFilterUPP(DialogPtr, EventRecord*, SInt16*, SInt32, SCModalFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt16 (*SCModalHookProcPtr)(DialogPtr, SInt16, void*, SInt32);
typedef SCModalHookProcPtr SCModalHookUPP;
extern SCModalHookUPP NewSCModalHookUPP(SCModalHookProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSCModalHookUPP(SCModalHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern SInt16 InvokeSCModalHookUPP(DialogPtr, SInt16, void*, SInt32, SCModalHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCGetCompressionExtended(ComponentInstance ci, SCParams *params, Point where, SCModalFilterProcPtr filterProc, SCModalHookProcPtr hookProc, long refcon, StringPtr customName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCCopyCompressionSessionOptions(ComponentInstance ci, ICMCompressionSessionOptionsRef *outOptions) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult SCAudioInvokeLegacyCodecOptionsDialog(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef ComponentResult (*SGGrabBottleProcPtr)(SGChannel c, short bufferNum, long refCon);
typedef SGGrabBottleProcPtr SGGrabBottleUPP;
extern SGGrabBottleUPP NewSGGrabBottleUPP(SGGrabBottleProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSGGrabBottleUPP(SGGrabBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeSGGrabBottleUPP(SGChannel c, short bufferNum, long refCon, SGGrabBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*SGGrabCompleteBottleProcPtr)(SGChannel c, short bufferNum, Boolean *done, long refCon);
typedef SGGrabCompleteBottleProcPtr SGGrabCompleteBottleUPP;
extern SGGrabCompleteBottleUPP NewSGGrabCompleteBottleUPP(SGGrabCompleteBottleProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSGGrabCompleteBottleUPP(SGGrabCompleteBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeSGGrabCompleteBottleUPP(SGChannel c, short bufferNum, Boolean *done, long refCon, SGGrabCompleteBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*SGDisplayBottleProcPtr)(SGChannel c, short bufferNum, MatrixRecord *mp, RgnHandle clipRgn, long refCon);
typedef SGDisplayBottleProcPtr SGDisplayBottleUPP;
extern SGDisplayBottleUPP NewSGDisplayBottleUPP(SGDisplayBottleProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSGDisplayBottleUPP(SGDisplayBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeSGDisplayBottleUPP(SGChannel c, short bufferNum, MatrixRecord *mp, RgnHandle clipRgn, long refCon, SGDisplayBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*SGCompressBottleProcPtr)(SGChannel c, short bufferNum, long refCon);
typedef SGCompressBottleProcPtr SGCompressBottleUPP;
extern SGCompressBottleUPP NewSGCompressBottleUPP(SGCompressBottleProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSGCompressBottleUPP(SGCompressBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeSGCompressBottleUPP(SGChannel c, short bufferNum, long refCon, SGCompressBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*SGCompressCompleteBottleProcPtr)(SGChannel c, short bufferNum, Boolean *done, SGCompressInfo *ci, long refCon);
typedef SGCompressCompleteBottleProcPtr SGCompressCompleteBottleUPP;
extern SGCompressCompleteBottleUPP NewSGCompressCompleteBottleUPP(SGCompressCompleteBottleProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSGCompressCompleteBottleUPP(SGCompressCompleteBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeSGCompressCompleteBottleUPP(SGChannel c, short bufferNum, Boolean *done, SGCompressInfo *ci, long refCon, SGCompressCompleteBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*SGAddFrameBottleProcPtr)(SGChannel c, short bufferNum, TimeValue atTime, TimeScale scale, const SGCompressInfo *ci, long refCon);
typedef SGAddFrameBottleProcPtr SGAddFrameBottleUPP;
extern SGAddFrameBottleUPP NewSGAddFrameBottleUPP(SGAddFrameBottleProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSGAddFrameBottleUPP(SGAddFrameBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeSGAddFrameBottleUPP(SGChannel c, short bufferNum, TimeValue atTime, TimeScale scale, const SGCompressInfo *ci, long refCon, SGAddFrameBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*SGTransferFrameBottleProcPtr)(SGChannel c, short bufferNum, MatrixRecord *mp, RgnHandle clipRgn, long refCon);
typedef SGTransferFrameBottleProcPtr SGTransferFrameBottleUPP;
extern SGTransferFrameBottleUPP NewSGTransferFrameBottleUPP(SGTransferFrameBottleProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSGTransferFrameBottleUPP(SGTransferFrameBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeSGTransferFrameBottleUPP(SGChannel c, short bufferNum, MatrixRecord *mp, RgnHandle clipRgn, long refCon, SGTransferFrameBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*SGGrabCompressCompleteBottleProcPtr)(SGChannel c, UInt8 *queuedFrameCount, SGCompressInfo *ci, TimeRecord *t, long refCon);
typedef SGGrabCompressCompleteBottleProcPtr SGGrabCompressCompleteBottleUPP;
extern SGGrabCompressCompleteBottleUPP NewSGGrabCompressCompleteBottleUPP(SGGrabCompressCompleteBottleProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSGGrabCompressCompleteBottleUPP(SGGrabCompressCompleteBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeSGGrabCompressCompleteBottleUPP(SGChannel c, UInt8 *queuedFrameCount, SGCompressInfo *ci, TimeRecord *t, long refCon, SGGrabCompressCompleteBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*SGDisplayCompressBottleProcPtr)(SGChannel c, Ptr dataPtr, ImageDescriptionHandle desc, MatrixRecord *mp, RgnHandle clipRgn, long refCon);
typedef SGDisplayCompressBottleProcPtr SGDisplayCompressBottleUPP;
extern SGDisplayCompressBottleUPP NewSGDisplayCompressBottleUPP(SGDisplayCompressBottleProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSGDisplayCompressBottleUPP(SGDisplayCompressBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeSGDisplayCompressBottleUPP(SGChannel c, Ptr dataPtr, ImageDescriptionHandle desc, MatrixRecord *mp, RgnHandle clipRgn, long refCon, SGDisplayCompressBottleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentInstance DataCodecComponent;

enum {
    kDataCodecType = 'dcod',
};

extern ComponentResult DataCodecDecompress(DataCodecComponent dc, void *srcData, UInt32 srcSize, void *dstData, UInt32 dstBufferSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataCodecGetCompressBufferSize(DataCodecComponent dc, UInt32 srcSize, UInt32 *dstSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataCodecCompress(DataCodecComponent dc, void *srcData, UInt32 srcSize, void *dstData, UInt32 dstBufferSize, UInt32 *actualDstSize, UInt32 *decompressSlop) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataCodecBeginInterruptSafe(DataCodecComponent dc, unsigned long maxSrcSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataCodecEndInterruptSafe(DataCodecComponent dc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataCodecDecompressPartial(DataCodecComponent dc, void **next_in, unsigned long *avail_in, unsigned long *total_in, void **next_out, unsigned long *avail_out, unsigned long *total_out, Boolean *didFinish) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DataCodecCompressPartial(DataCodecComponent dc, void **next_in, unsigned long *avail_in, unsigned long *total_in, void **next_out, unsigned long *avail_out, unsigned long *total_out, Boolean tryToFinish, Boolean *didFinish) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt64 TimeCode64Counter;

extern HandlerError TCGetCurrentFrameAndTimeCodeDef(MediaHandler mh, SInt64 *outFrameNum, TimeCodeDef *outTCDef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern HandlerError TCGetFrameAndTimeCodeDefAtTime(MediaHandler mh, const TimeValue64 *mediaTime, SInt64 *outFrameNum, TimeCodeDef *outTCDef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern HandlerError TCTimeCodeTimeToString(MediaHandler mh, const TimeCodeDef *tCDef, const SMPTETime *tCTime, CFStringRef *outTCStr) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern HandlerError TCTimeCodeCounterToString(MediaHandler mh, const TimeCodeDef *tCDef, const TimeCode64Counter *tCCounter, CFStringRef *outTCStr) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern HandlerError TCTimeCodeTimeToFrameNumber(MediaHandler mh, const TimeCodeDef *tCDef, const SMPTETime *tCTime, SInt64 *outFrameNum) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern HandlerError TCTimeCodeCounterToFrameNumber(MediaHandler mh, const TimeCodeDef *tCDef, const TimeCode64Counter *tCCounter, SInt64 *outFrameNum) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern HandlerError TCFrameNumberToTimeCodeTime(MediaHandler mh, const SInt64 *frameNumber, const TimeCodeDef *tCDef, SMPTETime *outTCTime) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern HandlerError TCFrameNumberToTimeCodeCounter(MediaHandler mh, const SInt64 *frameNumber, const TimeCodeDef *tCDef, TimeCode64Counter *outTCCounter) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

typedef ComponentResult (*SCAudioInputDataProc)(ComponentInstance ci, UInt32 *ioNumberDataPackets, AudioBufferList *ioData, AudioStreamPacketDescription **outDataPacketDescription, void *inRefCon);

extern ComponentResult SCAudioFillBuffer(ComponentInstance ci, SCAudioInputDataProc inInputDataProc, void *inInputDataProcRefCon, UInt32 *ioOutputDataPacketSize, AudioBufferList *outOutputData, AudioStreamPacketDescription *outPacketDescription) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern ComponentResult SCAudioReset(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern QTCallBack ClockNewCallBack(ComponentInstance aClock, TimeBase tb, SInt16 callBackType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockDisposeCallBack(ComponentInstance aClock, QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockCallMeWhen(ComponentInstance aClock, QTCallBack cb, SInt32 param1, SInt32 param2, SInt32 param3) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockCancelCallBack(ComponentInstance aClock, QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockRateChanged(ComponentInstance aClock, QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockTimeChanged(ComponentInstance aClock, QTCallBack cb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockSetTimeBase(ComponentInstance clock, TimeBase tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ClockStartStopChanged(ComponentInstance aClock, QTCallBack cb, Boolean startChanged, Boolean stopChanged) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kClockGetTimeSelect = 1,
    kClockNewCallBackSelect = 2,
    kClockDisposeCallBackSelect = 3,
    kClockCallMeWhenSelect = 4,
    kClockCancelCallBackSelect = 5,
    kClockRateChangedSelect = 6,
    kClockTimeChangedSelect = 7,
    kClockSetTimeBaseSelect = 8,
    kClockStartStopChangedSelect = 9,
    kClockGetRateSelect = 10,
};

enum {
    seqGrabToDisk = 1,
    seqGrabToMemory = 2,
    seqGrabDontUseTempMemory = 4,
    seqGrabAppendToFile = 8,
    seqGrabDontAddMovieResource = 16,
    seqGrabDontMakeMovie = 32,
};

typedef UInt32 SeqGrabDataOutputEnum;

enum {
    seqGrabRecord = 1,
    seqGrabPreview = 2,
    seqGrabPlayDuringRecord = 4,
};

typedef UInt32 SeqGrabUsageEnum;

enum {
    seqGrabHasBounds = 1,
    seqGrabHasVolume = 2,
    seqGrabHasDiscreteSamples = 4,
};

typedef UInt32 SeqGrabChannelInfoEnum;

struct seqGrabFrameInfo {
    SInt32 frameOffset;
    SInt32 frameTime;
    SInt32 frameSize;
    SGChannel frameChannel;
    SInt32 frameRefCon;
};

enum {
    grabPictOffScreen = 1,
    grabPictIgnoreClip = 2,
};

typedef OSErr (*SGDataProcPtr)(SGChannel, Ptr, SInt32, SInt32*, SInt32, TimeValue, SInt16, SInt32);
typedef SGDataProcPtr SGDataUPP;
extern SGDataUPP NewSGDataUPP(SGDataProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSGDataUPP(SGDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeSGDataUPP(SGChannel, Ptr, SInt32, SInt32*, SInt32, TimeValue, SInt16, SInt32, SGDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SGDataProcPtr SGDataProc;

struct SGDeviceName {
    Str63 name;
    Handle icon;
    SInt32 flags;
    SInt32 refCon;
    SInt32 reserved;
};

struct SGDeviceListRecord {
    SInt16 count;
    SInt16 selectedIndex;
    SInt32 reserved;
    SGDeviceName entry[1];
};

typedef struct SGDeviceListRecord *SGDeviceListPtr;

typedef struct SGDeviceListRecord **SGDeviceList;

enum {
    seqGrabWriteAppend = 0,
    seqGrabWriteReserve = 1,
    seqGrabWriteFill = 2,
};

enum {
    seqGrabUnpause = 0,
    seqGrabPause = 1,
    seqGrabPauseForMenu = 3,
};

enum {
    channelFlagDontOpenResFile = 2,
    channelFlagHasDependency = 4,
};

extern ComponentResult SGInitialize(SeqGrabComponent s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetDataOutput(SeqGrabComponent s, FSSpec *movieFile, SInt32 whereFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetDataOutput(SeqGrabComponent s, FSSpec *movieFile, SInt32 *whereFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetGWorld(SeqGrabComponent s, CGrafPtr gp, GDHandle gd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetGWorld(SeqGrabComponent s, CGrafPtr *gp, GDHandle *gd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGNewChannel(SeqGrabComponent s, OSType channelType, SGChannel *ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGDisposeChannel(SeqGrabComponent s, SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGStartPreview(SeqGrabComponent s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGStartRecord(SeqGrabComponent s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGIdle(SeqGrabComponent s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGStop(SeqGrabComponent s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPause(SeqGrabComponent s, Byte pause) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPrepare(SeqGrabComponent s, Boolean prepareForPreview, Boolean prepareForRecord) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGRelease(SeqGrabComponent s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Movie SGGetMovie(SeqGrabComponent s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetMaximumRecordTime(SeqGrabComponent s, UInt32 ticks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetMaximumRecordTime(SeqGrabComponent s, UInt32 *ticks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetStorageSpaceRemaining(SeqGrabComponent s, UInt32 *bytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetTimeRemaining(SeqGrabComponent s, SInt32 *ticksLeft) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGrabPict(SeqGrabComponent s, PicHandle *p, const Rect *bounds, SInt16 offscreenDepth, SInt32 grabPictFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetLastMovieResID(SeqGrabComponent s, SInt16 *resID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetFlags(SeqGrabComponent s, SInt32 sgFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetFlags(SeqGrabComponent s, SInt32 *sgFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetDataProc(SeqGrabComponent sg, SGDataProc proc, SInt32 refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGNewChannelFromComponent(SeqGrabComponent s, SGChannel *newChannel, Component sgChannelComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGDisposeDeviceList(SeqGrabComponent s, SGDeviceList list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGAppendDeviceListToMenu(SeqGrabComponent s, SGDeviceList list, MenuHandle mh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetSettings(SeqGrabComponent s, UserData ud, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetSettings(SeqGrabComponent s, UserData *ud, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetIndChannel(SeqGrabComponent s, SInt16 index, SGChannel *ref, OSType *chanType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGUpdate(SeqGrabComponent s, RgnHandle updateRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetPause(SeqGrabComponent s, Byte *paused) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSettingsDialog(SeqGrabComponent s, SGChannel c, SInt16 numPanels, Component *panelList, SInt32 flags, SGModalFilterProcPtr proc, SInt32 procRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetAlignmentProc(SeqGrabComponent s, AlignmentProcRecordPtr alignmentProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelSettings(SeqGrabComponent s, SGChannel c, UserData ud, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelSettings(SeqGrabComponent s, SGChannel c, UserData *ud, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGWriteMovieData(SeqGrabComponent s, SGChannel c, Ptr p, SInt32 len, SInt32 *offset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGAddFrameReference(SeqGrabComponent s, seqGrabFrameInfo *frameInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetNextFrameReference(SeqGrabComponent s, seqGrabFrameInfo *frameInfo, TimeValue *frameDuration, SInt32 *frameNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetTimeBase(SeqGrabComponent s, TimeBase *tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSortDeviceList(SeqGrabComponent s, SGDeviceList list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGAddMovieData(SeqGrabComponent s, SGChannel c, Ptr p, SInt32 len, SInt32 *offset, SInt32 chRefCon, TimeValue time, SInt16 writeType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGChangedSource(SeqGrabComponent s, SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelUsage(SGChannel c, SInt32 usage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelUsage(SGChannel c, SInt32 *usage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelBounds(SGChannel c, const Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelBounds(SGChannel c, Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelVolume(SGChannel c, SInt16 volume) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelVolume(SGChannel c, SInt16 *volume) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelInfo(SGChannel c, SInt32 *channelInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelPlayFlags(SGChannel c, SInt32 playFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelPlayFlags(SGChannel c, SInt32 *playFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelMaxFrames(SGChannel c, SInt32 frameCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelMaxFrames(SGChannel c, SInt32 *frameCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelRefCon(SGChannel c, SInt32 refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelClip(SGChannel c, RgnHandle theClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelClip(SGChannel c, RgnHandle *theClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelSampleDescription(SGChannel c, Handle sampleDesc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelDeviceList(SGChannel c, SInt32 selectionFlags, SGDeviceList *list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelDevice(SGChannel c, StringPtr name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetChannelMatrix(SGChannel c, const MatrixRecord *m) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelMatrix(SGChannel c, MatrixRecord *m) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetChannelTimeScale(SGChannel c, TimeScale *scale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGInitChannel(SGChannel c, SeqGrabComponent owner) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGWriteSamples(SGChannel c, Movie m, AliasHandle theFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetDataRate(SGChannel c, SInt32 *bytesPerSecond) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGAlignChannelRect(SGChannel c, Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelCanRun(SeqGrabComponent s, SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelInstall(SeqGrabComponent s, SGChannel c, DialogPtr d, SInt16 itemOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelEvent(SeqGrabComponent s, SGChannel c, DialogPtr d, SInt16 itemOffset, EventRecord *theEvent, SInt16 *itemHit, Boolean *handled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelItem(SeqGrabComponent s, SGChannel c, DialogPtr d, SInt16 itemOffset, SInt16 itemNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelRemove(SeqGrabComponent s, SGChannel c, DialogPtr d, SInt16 itemOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelSetGrabber(SeqGrabComponent s, SeqGrabComponent sg) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelSetResFile(SeqGrabComponent s, SInt16 resRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelGetSettings(SeqGrabComponent s, SGChannel c, UserData *ud, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelSetSettings(SeqGrabComponent s, SGChannel c, UserData ud, SInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGPanelValidateInput(SeqGrabComponent s, Boolean *ok) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct SGCompressInfo {
    Ptr buffer;
    UInt32 bufferSize;
    UInt8 similarity;
    UInt8 reserved;
};

typedef ComponentResult (*GrabProcPtr)(SGChannel, SInt16, SInt32);
typedef GrabProcPtr GrabUPP;

typedef GrabProcPtr GrabProc;

typedef ComponentResult (*GrabCompleteProcPtr)(SGChannel, SInt16, Boolean*, SInt32);
typedef GrabCompleteProcPtr GrabCompleteUPP;

typedef GrabCompleteProcPtr GrabCompleteProc;

typedef ComponentResult (*DisplayProcPtr)(SGChannel, SInt16, MatrixRecord*, RgnHandle, SInt32);
typedef DisplayProcPtr DisplayUPP;

typedef DisplayProcPtr DisplayProc;

typedef ComponentResult (*CompressProcPtr)(SGChannel, SInt16, SInt32);
typedef CompressProcPtr CompressUPP;

typedef CompressProcPtr CompressProc;

typedef ComponentResult (*CompressCompleteProcPtr)(SGChannel, SInt16, Boolean*, SGCompressInfo*, SInt32);
typedef CompressCompleteProcPtr CompressCompleteUPP;

typedef CompressCompleteProcPtr CompressCompleteProc;

typedef ComponentResult (*AddFrameProcPtr)(SGChannel, SInt16, TimeValue, TimeScale, const SGCompressInfo*, SInt32);
typedef AddFrameProcPtr AddFrameUPP;

typedef AddFrameProcPtr AddFrameProc;

typedef ComponentResult (*TransferFrameProcPtr)(SGChannel, SInt16, MatrixRecord*, RgnHandle, SInt32);
typedef TransferFrameProcPtr TransferFrameUPP;

typedef TransferFrameProcPtr TransferFrameProc;

typedef ComponentResult (*GrabCompressCompleteProcPtr)(SGChannel, Boolean*, SGCompressInfo*, TimeRecord*, SInt32);
typedef GrabCompressCompleteProcPtr GrabCompressCompleteUPP;

typedef GrabCompressCompleteProcPtr GrabCompressCompleteProc;

typedef ComponentResult (*DisplayCompressProcPtr)(SGChannel, Ptr, ImageDescriptionHandle, MatrixRecord*, RgnHandle, SInt32);
typedef DisplayCompressProcPtr DisplayCompressUPP;

typedef DisplayCompressProcPtr DisplayCompressProc;

struct VideoBottles {
    SInt16 procCount;
    GrabProc grabProc;
    GrabCompleteProc grabCompleteProc;
    DisplayProc displayProc;
    CompressProc compressProc;
    CompressCompleteProc compressCompleteProc;
    AddFrameProc addFrameProc;
    TransferFrameProc transferFrameProc;
    GrabCompressCompleteProc grabCompressCompleteProc;
    DisplayCompressProc displayCompressProc;
};

extern ComponentResult SGGetSrcVideoBounds(SGChannel c, Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetVideoRect(SGChannel c, Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetVideoRect(SGChannel c, Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetVideoCompressorType(SGChannel c, OSType *compressorType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetVideoCompressorType(SGChannel c, OSType compressorType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetVideoCompressor(SGChannel c, SInt16 depth, CompressorComponent compressor, CodecQ spatialQuality, CodecQ temporalQuality, SInt32 keyFrameRate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetVideoCompressor(SGChannel c, SInt16 *depth, CompressorComponent *compressor, CodecQ *spatialQuality, CodecQ *temporalQuality, SInt32 *keyFrameRate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentInstance SGGetVideoDigitizerComponent(SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetVideoDigitizerComponent(SGChannel c, ComponentInstance vdig) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGVideoDigitizerChanged(SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetVideoBottlenecks(SGChannel c, VideoBottles *vb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetVideoBottlenecks(SGChannel c, VideoBottles *vb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGrabFrame(SGChannel c, SInt16 bufferNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGrabFrameComplete(SGChannel c, SInt16 bufferNum, Boolean *done) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGDisplayFrame(SGChannel c, SInt16 bufferNum, MatrixRecord *mp, RgnHandle clipRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGCompressFrame(SGChannel c, SInt16 bufferNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGCompressFrameComplete(SGChannel c, SInt16 bufferNum, Boolean *done, SGCompressInfo *ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGAddFrame(SGChannel c, SInt16 bufferNum, TimeValue atTime, TimeScale scale, const SGCompressInfo *ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGTransferFrameForCompress(SGChannel c, SInt16 bufferNum, MatrixRecord *mp, RgnHandle clipRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetCompressBuffer(SGChannel c, SInt16 depth, const Rect *compressSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetCompressBuffer(SGChannel c, SInt16 *depth, Rect *compressSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetBufferInfo(SGChannel c, SInt16 bufferNum, PixMapHandle *bufferPM, Rect *bufferRect, GWorldPtr *compressBuffer, Rect *compressBufferRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetUseScreenBuffer(SGChannel c, Boolean useScreenBuffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetUseScreenBuffer(SGChannel c, Boolean *useScreenBuffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGrabCompressComplete(SGChannel c, Boolean *done, SGCompressInfo *ci, TimeRecord *tr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGDisplayCompress(SGChannel c, Ptr dataPtr, ImageDescriptionHandle desc, MatrixRecord *mp, RgnHandle clipRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetFrameRate(SGChannel c, Fixed frameRate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetFrameRate(SGChannel c, Fixed *frameRate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetSoundInputDriver(SGChannel c, const UInt8 *driverName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 SGGetSoundInputDriver(SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSoundInputDriverChanged(SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetSoundRecordChunkSize(SGChannel c, SInt32 seconds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 SGGetSoundRecordChunkSize(SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetSoundInputRate(SGChannel c, Fixed rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed SGGetSoundInputRate(SGChannel c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGSetSoundInputParameters(SGChannel c, SInt16 sampleSize, SInt16 numChannels, OSType compressionType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SGGetSoundInputParameters(SGChannel c, SInt16 *sampleSize, SInt16 *numChannels, OSType *compressionType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kSGInitializeSelect = 1,
    kSGSetDataOutputSelect = 2,
    kSGGetDataOutputSelect = 3,
    kSGSetGWorldSelect = 4,
    kSGGetGWorldSelect = 5,
    kSGNewChannelSelect = 6,
    kSGDisposeChannelSelect = 7,
    kSGStartPreviewSelect = 16,
    kSGStartRecordSelect = 17,
    kSGIdleSelect = 18,
    kSGStopSelect = 19,
    kSGPauseSelect = 20,
    kSGPrepareSelect = 21,
    kSGReleaseSelect = 22,
    kSGGetMovieSelect = 23,
    kSGSetMaximumRecordTimeSelect = 24,
    kSGGetMaximumRecordTimeSelect = 25,
    kSGGetStorageSpaceRemainingSelect = 26,
    kSGGetTimeRemainingSelect = 27,
    kSGGrabPictSelect = 28,
    kSGGetLastMovieResIDSelect = 29,
    kSGSetFlagsSelect = 30,
    kSGGetFlagsSelect = 31,
    kSGSetDataProcSelect = 32,
    kSGNewChannelFromComponentSelect = 33,
    kSGDisposeDeviceListSelect = 34,
    kSGAppendDeviceListToMenuSelect = 35,
    kSGSetSettingsSelect = 36,
    kSGGetSettingsSelect = 37,
    kSGGetIndChannelSelect = 38,
    kSGUpdateSelect = 39,
    kSGGetPauseSelect = 40,
    kSGSettingsDialogSelect = 41,
    kSGGetAlignmentProcSelect = 42,
    kSGSetChannelSettingsSelect = 43,
    kSGGetChannelSettingsSelect = 44,
    kSGWriteMovieDataSelect = 256,
    kSGAddFrameReferenceSelect = 257,
    kSGGetNextFrameReferenceSelect = 258,
    kSGGetTimeBaseSelect = 259,
    kSGSortDeviceListSelect = 260,
    kSGAddMovieDataSelect = 261,
    kSGChangedSourceSelect = 262,
    kSGCSetChannelUsageSelect = 128,
    kSGCGetChannelUsageSelect = 129,
    kSGCSetChannelBoundsSelect = 130,
    kSGCGetChannelBoundsSelect = 131,
    kSGCSetChannelVolumeSelect = 132,
    kSGCGetChannelVolumeSelect = 133,
    kSGCGetChannelInfoSelect = 134,
    kSGCSetChannelPlayFlagsSelect = 135,
    kSGCGetChannelPlayFlagsSelect = 136,
    kSGCSetChannelMaxFramesSelect = 137,
    kSGCGetChannelMaxFramesSelect = 138,
    kSGCSetChannelRefConSelect = 139,
    kSGCSetChannelClipSelect = 140,
    kSGCGetChannelClipSelect = 141,
    kSGCGetChannelSampleDescriptionSelect = 142,
    kSGCGetChannelDeviceListSelect = 143,
    kSGCSetChannelDeviceSelect = 144,
    kSGCSetChannelMatrixSelect = 145,
    kSGCGetChannelMatrixSelect = 146,
    kSGCGetChannelTimeScaleSelect = 147,
    kSGCInitChannelSelect = 384,
    kSGCWriteSamplesSelect = 385,
    kSGCGetDataRateSelect = 386,
    kSGCAlignChannelRectSelect = 387,
    kSGCPanelGetDitlSelect = 512,
    kSGCPanelCanRunSelect = 514,
    kSGCPanelInstallSelect = 515,
    kSGCPanelEventSelect = 516,
    kSGCPanelItemSelect = 517,
    kSGCPanelRemoveSelect = 518,
    kSGCPanelSetGrabberSelect = 519,
    kSGCPanelSetResFileSelect = 520,
    kSGCPanelGetSettingsSelect = 521,
    kSGCPanelSetSettingsSelect = 522,
    kSGCPanelValidateInputSelect = 523,
    kSGCGetSrcVideoBoundsSelect = 256,
    kSGCSetVideoRectSelect = 257,
    kSGCGetVideoRectSelect = 258,
    kSGCGetVideoCompressorTypeSelect = 259,
    kSGCSetVideoCompressorTypeSelect = 260,
    kSGCSetVideoCompressorSelect = 261,
    kSGCGetVideoCompressorSelect = 262,
    kSGCGetVideoDigitizerComponentSelect = 263,
    kSGCSetVideoDigitizerComponentSelect = 264,
    kSGCVideoDigitizerChangedSelect = 265,
    kSGCSetVideoBottlenecksSelect = 266,
    kSGCGetVideoBottlenecksSelect = 267,
    kSGCGrabFrameSelect = 268,
    kSGCGrabFrameCompleteSelect = 269,
    kSGCDisplayFrameSelect = 270,
    kSGCCompressFrameSelect = 271,
    kSGCCompressFrameCompleteSelect = 272,
    kSGCAddFrameSelect = 273,
    kSGCTransferFrameForCompressSelect = 274,
    kSGCSetCompressBufferSelect = 275,
    kSGCGetCompressBufferSelect = 276,
    kSGCGetBufferInfoSelect = 277,
    kSGCSetUseScreenBufferSelect = 278,
    kSGCGetUseScreenBufferSelect = 279,
    kSGCGrabCompressCompleteSelect = 280,
    kSGCDisplayCompressSelect = 281,
    kSGCSetFrameRateSelect = 282,
    kSGCGetFrameRateSelect = 283,
    kSGCSetSoundInputDriverSelect = 256,
    kSGCGetSoundInputDriverSelect = 257,
    kSGCSoundInputDriverChangedSelect = 258,
    kSGCSetSoundRecordChunkSizeSelect = 259,
    kSGCGetSoundRecordChunkSizeSelect = 260,
    kSGCSetSoundInputRateSelect = 261,
    kSGCGetSoundInputRateSelect = 262,
    kSGCSetSoundInputParametersSelect = 263,
    kSGCGetSoundInputParametersSelect = 264,
};

struct DigitizerInfo {
    SInt16 vdigType;
    SInt32 inputCapabilityFlags;
    SInt32 outputCapabilityFlags;
    SInt32 inputCurrentFlags;
    SInt32 outputCurrentFlags;
    SInt16 slot;
    GDHandle gdh;
    GDHandle maskgdh;
    SInt16 minDestHeight;
    SInt16 minDestWidth;
    SInt16 maxDestHeight;
    SInt16 maxDestWidth;
    SInt16 blendLevels;
    SInt32 reserved;
};

struct VdigBufferRec {
    PixMapHandle dest;
    Point location;
    SInt32 reserved;
};

struct VdigBufferRecList {
    SInt16 count;
    MatrixRecordPtr matrix;
    RgnHandle mask;
    VdigBufferRec list[1];
};

typedef VdigBufferRecList *VdigBufferRecListPtr;

typedef VdigBufferRecList **VdigBufferRecListHandle;

typedef void (*VdigIntProcPtr)(SInt32, SInt32);
typedef VdigIntProcPtr VdigIntUPP;
extern VdigIntUPP NewVdigIntUPP(VdigIntProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeVdigIntUPP(VdigIntUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeVdigIntUPP(SInt32, SInt32, VdigIntUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef VdigIntProcPtr VdigIntProc;

struct VDCompressionList {
    CodecComponent codec;
    CodecType cType;
    Str63 typeName;
    Str63 name;
    SInt32 formatFlags;
    SInt32 compressFlags;
    SInt32 reserved;
};

typedef struct VDCompressionList *VDCompressionListPtr;

typedef struct VDCompressionList **VDCompressionListHandle;

enum {
    dmaDepth1 = 1,
    dmaDepth2 = 2,
    dmaDepth4 = 4,
    dmaDepth8 = 8,
    dmaDepth16 = 16,
    dmaDepth32 = 32,
    dmaDepth2Gray = 64,
    dmaDepth4Gray = 128,
    dmaDepth8Gray = 256,
};

extern VideoDigitizerError VDGetMaxSrcRect(VideoDigitizerComponent ci, SInt16 inputStd, Rect *maxSrcRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetActiveSrcRect(VideoDigitizerComponent ci, SInt16 inputStd, Rect *activeSrcRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetDigitizerRect(VideoDigitizerComponent ci, Rect *digitizerRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetDigitizerRect(VideoDigitizerComponent ci, Rect *digitizerRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetVBlankRect(VideoDigitizerComponent ci, SInt16 inputStd, Rect *vBlankRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetMaskPixMap(VideoDigitizerComponent ci, PixMapHandle maskPixMap) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetPlayThruDestination(VideoDigitizerComponent ci, PixMapHandle *dest, Rect *destRect, MatrixRecord *m, RgnHandle *mask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDUseThisCLUT(VideoDigitizerComponent ci, CTabHandle colorTableHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetInputGammaValue(VideoDigitizerComponent ci, Fixed channel1, Fixed channel2, Fixed channel3) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetInputGammaValue(VideoDigitizerComponent ci, Fixed *channel1, Fixed *channel2, Fixed *channel3) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetBrightness(VideoDigitizerComponent ci, UInt16 *brightness) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetBrightness(VideoDigitizerComponent ci, UInt16 *brightness) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetContrast(VideoDigitizerComponent ci, UInt16 *contrast) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetHue(VideoDigitizerComponent ci, UInt16 *hue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetSharpness(VideoDigitizerComponent ci, UInt16 *sharpness) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetSaturation(VideoDigitizerComponent ci, UInt16 *saturation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetContrast(VideoDigitizerComponent ci, UInt16 *contrast) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetHue(VideoDigitizerComponent ci, UInt16 *hue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetSharpness(VideoDigitizerComponent ci, UInt16 *sharpness) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetSaturation(VideoDigitizerComponent ci, UInt16 *saturation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGrabOneFrame(VideoDigitizerComponent ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetMaxAuxBuffer(VideoDigitizerComponent ci, PixMapHandle *pm, Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetDigitizerInfo(VideoDigitizerComponent ci, DigitizerInfo *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetCurrentFlags(VideoDigitizerComponent ci, SInt32 *inputCurrentFlag, SInt32 *outputCurrentFlag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetKeyColor(VideoDigitizerComponent ci, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetKeyColor(VideoDigitizerComponent ci, SInt32 *index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDAddKeyColor(VideoDigitizerComponent ci, SInt32 *index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetNextKeyColor(VideoDigitizerComponent ci, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetKeyColorRange(VideoDigitizerComponent ci, RGBColor *minRGB, RGBColor *maxRGB) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetKeyColorRange(VideoDigitizerComponent ci, RGBColor *minRGB, RGBColor *maxRGB) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetDigitizerUserInterrupt(VideoDigitizerComponent ci, SInt32 flags, VdigIntProc userInterruptProc, SInt32 refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetInputColorSpaceMode(VideoDigitizerComponent ci, SInt16 colorSpaceMode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetInputColorSpaceMode(VideoDigitizerComponent ci, SInt16 *colorSpaceMode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetClipState(VideoDigitizerComponent ci, SInt16 clipEnable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetClipState(VideoDigitizerComponent ci, SInt16 *clipEnable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetClipRgn(VideoDigitizerComponent ci, RgnHandle clipRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDClearClipRgn(VideoDigitizerComponent ci, RgnHandle clipRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetCLUTInUse(VideoDigitizerComponent ci, CTabHandle *colorTableHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetPLLFilterType(VideoDigitizerComponent ci, SInt16 pllType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetPLLFilterType(VideoDigitizerComponent ci, SInt16 *pllType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetMaskandValue(VideoDigitizerComponent ci, UInt16 blendLevel, SInt32 *mask, SInt32 *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetMasterBlendLevel(VideoDigitizerComponent ci, UInt16 *blendLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetPlayThruDestination(VideoDigitizerComponent ci, PixMapHandle dest, Rect *destRect, MatrixRecord *m, RgnHandle mask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetPlayThruOnOff(VideoDigitizerComponent ci, SInt16 state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetFieldPreference(VideoDigitizerComponent ci, SInt16 fieldFlag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetFieldPreference(VideoDigitizerComponent ci, SInt16 *fieldFlag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDPreflightDestination(VideoDigitizerComponent ci, Rect *digitizerRect, PixMap **dest, Rect *destRect, MatrixRecord *m) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDPreflightGlobalRect(VideoDigitizerComponent ci, GrafPtr theWindow, Rect *globalRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetPlayThruGlobalRect(VideoDigitizerComponent ci, GrafPtr theWindow, Rect *globalRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetInputGammaRecord(VideoDigitizerComponent ci, VDGamRecPtr inputGammaPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetInputGammaRecord(VideoDigitizerComponent ci, VDGamRecPtr *inputGammaPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetBlackLevelValue(VideoDigitizerComponent ci, UInt16 *blackLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetBlackLevelValue(VideoDigitizerComponent ci, UInt16 *blackLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetWhiteLevelValue(VideoDigitizerComponent ci, UInt16 *whiteLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetWhiteLevelValue(VideoDigitizerComponent ci, UInt16 *whiteLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetVideoDefaults(VideoDigitizerComponent ci, UInt16 *blackLevel, UInt16 *whiteLevel, UInt16 *brightness, UInt16 *hue, UInt16 *saturation, UInt16 *contrast, UInt16 *sharpness) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetNumberOfInputs(VideoDigitizerComponent ci, SInt16 *inputs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetInputFormat(VideoDigitizerComponent ci, SInt16 input, SInt16 *format) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetInput(VideoDigitizerComponent ci, SInt16 input) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetInput(VideoDigitizerComponent ci, SInt16 *input) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetInputStandard(VideoDigitizerComponent ci, SInt16 inputStandard) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetupBuffers(VideoDigitizerComponent ci, VdigBufferRecListHandle bufferList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGrabOneFrameAsync(VideoDigitizerComponent ci, SInt16 buffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDDone(VideoDigitizerComponent ci, SInt16 buffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetCompression(VideoDigitizerComponent ci, OSType compressType, SInt16 depth, Rect *bounds, CodecQ spatialQuality, CodecQ temporalQuality, SInt32 keyFrameRate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDCompressOneFrameAsync(VideoDigitizerComponent ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDCompressDone(VideoDigitizerComponent ci, Boolean *done, Ptr *theData, SInt32 *dataSize, UInt8 *similarity, TimeRecord *t) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDReleaseCompressBuffer(VideoDigitizerComponent ci, Ptr bufferAddr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetImageDescription(VideoDigitizerComponent ci, ImageDescriptionHandle desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDResetCompressSequence(VideoDigitizerComponent ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetCompressionOnOff(VideoDigitizerComponent ci, Boolean state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetCompressionTypes(VideoDigitizerComponent ci, VDCompressionListHandle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetTimeBase(VideoDigitizerComponent ci, TimeBase t) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDSetFrameRate(VideoDigitizerComponent ci, Fixed framesPerSecond) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetDataRate(VideoDigitizerComponent ci, SInt32 *milliSecPerFrame, Fixed *framesPerSecond, SInt32 *bytesPerSecond) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetSoundInputDriver(VideoDigitizerComponent ci, UInt8 *soundDriverName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetDMADepths(VideoDigitizerComponent ci, SInt32 *depthArray, SInt32 *preferredDepth) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDGetPreferredTimeScale(VideoDigitizerComponent ci, TimeScale *preferred) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern VideoDigitizerError VDReleaseAsyncBuffers(VideoDigitizerComponent ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kSelectVDGetMaxSrcRect = 1,
    kSelectVDGetActiveSrcRect = 2,
    kSelectVDSetDigitizerRect = 3,
    kSelectVDGetDigitizerRect = 4,
    kSelectVDGetVBlankRect = 5,
    kSelectVDGetMaskPixMap = 6,
    kSelectVDGetPlayThruDestination = 8,
    kSelectVDUseThisCLUT = 9,
    kSelectVDSetInputGammaValue = 10,
    kSelectVDGetInputGammaValue = 11,
    kSelectVDSetBrightness = 12,
    kSelectVDGetBrightness = 13,
    kSelectVDSetContrast = 14,
    kSelectVDSetHue = 15,
    kSelectVDSetSharpness = 16,
    kSelectVDSetSaturation = 17,
    kSelectVDGetContrast = 18,
    kSelectVDGetHue = 19,
    kSelectVDGetSharpness = 20,
    kSelectVDGetSaturation = 21,
    kSelectVDGrabOneFrame = 22,
    kSelectVDGetMaxAuxBuffer = 23,
    kSelectVDGetDigitizerInfo = 25,
    kSelectVDGetCurrentFlags = 26,
    kSelectVDSetKeyColor = 27,
    kSelectVDGetKeyColor = 28,
    kSelectVDAddKeyColor = 29,
    kSelectVDGetNextKeyColor = 30,
    kSelectVDSetKeyColorRange = 31,
    kSelectVDGetKeyColorRange = 32,
    kSelectVDSetDigitizerUserInterrupt = 33,
    kSelectVDSetInputColorSpaceMode = 34,
    kSelectVDGetInputColorSpaceMode = 35,
    kSelectVDSetClipState = 36,
    kSelectVDGetClipState = 37,
    kSelectVDSetClipRgn = 38,
    kSelectVDClearClipRgn = 39,
    kSelectVDGetCLUTInUse = 40,
    kSelectVDSetPLLFilterType = 41,
    kSelectVDGetPLLFilterType = 42,
    kSelectVDGetMaskandValue = 43,
    kSelectVDSetMasterBlendLevel = 44,
    kSelectVDSetPlayThruDestination = 45,
    kSelectVDSetPlayThruOnOff = 46,
    kSelectVDSetFieldPreference = 47,
    kSelectVDGetFieldPreference = 48,
    kSelectVDPreflightDestination = 50,
    kSelectVDPreflightGlobalRect = 51,
    kSelectVDSetPlayThruGlobalRect = 52,
    kSelectVDSetInputGammaRecord = 53,
    kSelectVDGetInputGammaRecord = 54,
    kSelectVDSetBlackLevelValue = 55,
    kSelectVDGetBlackLevelValue = 56,
    kSelectVDSetWhiteLevelValue = 57,
    kSelectVDGetWhiteLevelValue = 58,
    kSelectVDGetVideoDefaults = 59,
    kSelectVDGetNumberOfInputs = 60,
    kSelectVDGetInputFormat = 61,
    kSelectVDSetInput = 62,
    kSelectVDGetInput = 63,
    kSelectVDSetInputStandard = 64,
    kSelectVDSetupBuffers = 65,
    kSelectVDGrabOneFrameAsync = 66,
    kSelectVDDone = 67,
    kSelectVDSetCompression = 68,
    kSelectVDCompressOneFrameAsync = 69,
    kSelectVDCompressDone = 70,
    kSelectVDReleaseCompressBuffer = 71,
    kSelectVDGetImageDescription = 72,
    kSelectVDResetCompressSequence = 73,
    kSelectVDSetCompressionOnOff = 74,
    kSelectVDGetCompressionTypes = 75,
    kSelectVDSetTimeBase = 76,
    kSelectVDSetFrameRate = 77,
    kSelectVDGetDataRate = 78,
    kSelectVDGetSoundInputDriver = 79,
    kSelectVDGetDMADepths = 80,
    kSelectVDGetPreferredTimeScale = 81,
    kSelectVDReleaseAsyncBuffers = 82,
};

struct SCSpatialSettings {
    CodecType codecType;
    CodecComponent codec;
    SInt16 depth;
    CodecQ spatialQuality;
};

struct SCTemporalSettings {
    CodecQ temporalQuality;
    Fixed frameRate;
    SInt32 keyFrameRate;
};

struct SCDataRateSettings {
    SInt32 dataRate;
    SInt32 frameDuration;
    CodecQ minSpatialQuality;
    CodecQ minTemporalQuality;
};

struct SCExtendedProcs {
    SCModalFilterProcPtr filterProc;
    SCModalHookProcPtr hookProc;
    SInt32 refcon;
    Str31 customName;
};

extern ComponentResult SCPositionRect(ComponentInstance ci, Rect *rp, Point *where) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCPositionDialog(ComponentInstance ci, SInt16 id, Point *where) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCSetTestImagePictHandle(ComponentInstance ci, PicHandle testPict, Rect *testRect, SInt16 testFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCSetTestImagePictFile(ComponentInstance ci, SInt16 testFileRef, Rect *testRect, SInt16 testFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCSetTestImagePixMap(ComponentInstance ci, PixMapHandle testPixMap, Rect *testRect, SInt16 testFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCGetBestDeviceRect(ComponentInstance ci, Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCRequestImageSettings(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCCompressImage(ComponentInstance ci, PixMapHandle src, Rect *srcRect, ImageDescriptionHandle *desc, Handle *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCCompressPicture(ComponentInstance ci, PicHandle srcPicture, PicHandle dstPicture) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCCompressPictureFile(ComponentInstance ci, SInt16 srcRefNum, SInt16 dstRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCRequestSequenceSettings(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCCompressSequenceBegin(ComponentInstance ci, PixMapHandle src, Rect *srcRect, ImageDescriptionHandle *desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCCompressSequenceFrame(ComponentInstance ci, PixMapHandle src, Rect *srcRect, Handle *data, SInt32 *dataSize, SInt16 *notSyncFlag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCCompressSequenceEnd(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCDefaultPictHandleSettings(ComponentInstance ci, PicHandle srcPicture, SInt16 motion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCDefaultPictFileSettings(ComponentInstance ci, SInt16 srcRef, SInt16 motion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCDefaultPixMapSettings(ComponentInstance ci, PixMapHandle src, SInt16 motion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCGetInfo(ComponentInstance ci, OSType type, void *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCSetInfo(ComponentInstance ci, OSType type, void *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SCNewGWorld(ComponentInstance ci, GWorldPtr *gwp, Rect *rp, GWorldFlags flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct SCParams {
    SInt32 flags;
    CodecType theCodecType;
    CodecComponent theCodec;
    CodecQ spatialQuality;
    CodecQ temporalQuality;
    SInt16 depth;
    Fixed frameRate;
    SInt32 keyFrameRate;
    SInt32 reserved1;
    SInt32 reserved2;
};

enum {
    canMovieImportHandles = 1,
    canMovieImportFiles = 2,
    hasMovieImportUserInterface = 4,
    canMovieExportHandles = 8,
    canMovieExportFiles = 16,
    hasMovieExportUserInterface = 32,
    dontAutoFileMovieImport = 64,
};

enum {
    kMovieImportHandleSelect = 1,
    kMovieImportFileSelect = 2,
    kMovieImportSetSampleDescriptionSelect = 4,
    kMovieImportSetMediaFileSelect = 5,
    kMovieImportSetDimensionsSelect = 6,
    kMovieImportSetChunkSizeSelect = 7,
    kMovieImportSetProgressProcSelect = 8,
    kMovieImportSetAuxiliaryDataSelect = 9,
    kMovieImportSetFromScrapSelect = 10,
    kMovieImportDoUserDialogSelect = 11,
    kMovieImportSetDurationSelect = 12,
    kMovieExportToHandleSelect = 128,
    kMovieExportToFileSelect = 129,
    kMovieExportDoUserDialogSelect = 130,
    kMovieExportGetAuxiliaryDataSelect = 131,
    kMovieExportSetProgressProcSelect = 132,
};

enum {
    movieImportCreateTrack = 1,
    movieImportInParallel = 2,
    movieImportMustUseTrack = 4,
};

enum {
    movieImportResultUsedMultipleTracks = 8,
};

extern ComponentResult MovieImportHandle(MovieImportComponent ci, Handle dataH, Movie theMovie, Track targetTrack, Track *usedTrack, TimeValue atTime, TimeValue *addedDuration, SInt32 inFlags, SInt32 *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportFile(MovieImportComponent ci, const FSSpec *theFile, Movie theMovie, Track targetTrack, Track *usedTrack, TimeValue atTime, TimeValue *addedDuration, SInt32 inFlags, SInt32 *outFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetSampleDuration(MovieImportComponent ci, TimeValue duration, TimeScale scale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetSampleDescription(MovieImportComponent ci, SampleDescriptionHandle desc, OSType mediaType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetMediaFile(MovieImportComponent ci, AliasHandle alias) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetDimensions(MovieImportComponent ci, Fixed width, Fixed height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetChunkSize(MovieImportComponent ci, SInt32 chunkSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetProgressProc(MovieImportComponent ci, MovieProgressProcPtr proc, SInt32 refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetAuxiliaryData(MovieImportComponent ci, Handle data, OSType handleType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetFromScrap(MovieImportComponent ci, Boolean fromScrap) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportDoUserDialog(MovieImportComponent ci, const FSSpec *theFile, Handle theData, Boolean *canceled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieImportSetDuration(MovieImportComponent ci, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportToHandle(MovieExportComponent ci, Handle dataH, Movie theMovie, Track onlyThisTrack, TimeValue startTime, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportToFile(MovieExportComponent ci, const FSSpec *theFile, Movie theMovie, Track onlyThisTrack, TimeValue startTime, TimeValue duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportDoUserDialog(MovieExportComponent ci, const FSSpec *theFile, Handle theData, Boolean *canceled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportGetAuxiliaryData(MovieExportComponent ci, Handle dataH, OSType *handleType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MovieExportSetProgressProc(MovieExportComponent ci, MovieProgressProcPtr proc, SInt32 refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentInstance pnotComponent;

enum {
    pnotComponentWantsEvents = 1,
    pnotComponentNeedsNoCache = 2,
};

enum {
    kPreviewShowDataSelector = 1,
    kPreviewMakePreviewSelector = 2,
    kPreviewMakePreviewReferenceSelector = 3,
    kPreviewEventSelector = 4,
};

extern ComponentResult PreviewShowData(pnotComponent p, OSType dataType, Handle data, const Rect *inHere) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult PreviewMakePreview(pnotComponent p, OSType *previewType, Handle *previewResult, const FSSpec *sourceFile, ProgressProcRecordPtr progress) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult PreviewMakePreviewReference(pnotComponent p, OSType *previewType, SInt16 *resID, const FSSpec *sourceFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult PreviewEvent(pnotComponent p, EventRecord *e, Boolean *handledEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __QUICKTIMECOMPONENTS__ */
