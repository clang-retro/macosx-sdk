/*
 * CMFormatDescription.h: the descriptions of the format of media data
 * (audio, video, muxed, text, closed caption, time code and metadata).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media documentation.
 */
#ifndef CMFORMATDESCRIPTION_H
#define CMFORMATDESCRIPTION_H

#include <CoreMedia/CMBase.h>
#include <CoreMedia/CMTime.h>
#include <CoreAudio/CoreAudioTypes.h>
#include <AudioToolbox/AudioFormat.h>
#include <CoreVideo/CVPixelBuffer.h>
#include <CoreVideo/CVImageBuffer.h>

#if defined(__cplusplus)
extern "C" {
#endif

#pragma pack(push, 4)

/* The error codes of the format description functions. */
enum {
	kCMFormatDescriptionError_InvalidParameter = -12710,
	kCMFormatDescriptionError_AllocationFailed = -12711
};

/* A reference to a format description. */
typedef const struct opaqueCMFormatDescription *CMFormatDescriptionRef;

/* The media types. */
typedef FourCharCode CMMediaType;
enum {
	kCMMediaType_Video = 'vide',
	kCMMediaType_Audio = 'soun',
	kCMMediaType_Muxed = 'muxx',
	kCMMediaType_Text = 'text',
	kCMMediaType_ClosedCaption = 'clcp',
	kCMMediaType_Subtitle = 'sbtl',
	kCMMediaType_TimeCode = 'tmcd',
	kCMMediaType_TimedMetadata = 'tmet'
};

/* Make a format description of any media type. */
CM_EXPORT OSStatus CMFormatDescriptionCreate(CFAllocatorRef allocator, CMMediaType mediaType,
                                             FourCharCode mediaSubtype, CFDictionaryRef extensions,
                                             CMFormatDescriptionRef *descOut) CM_AVAILABLE_10_7;

/* Return the Core Foundation type ID of format descriptions. */
CM_EXPORT CFTypeID CMFormatDescriptionGetTypeID(void) CM_AVAILABLE_10_7;

/* Return true when two format descriptions are equal. */
CM_EXPORT Boolean CMFormatDescriptionEqual(CMFormatDescriptionRef desc1,
                                           CMFormatDescriptionRef desc2) CM_AVAILABLE_10_7;

/* Return true when two format descriptions are equal, except for the given extension keys. */
CM_EXPORT Boolean CMFormatDescriptionEqualIgnoringExtensionKeys(CMFormatDescriptionRef desc1,
                                                                CMFormatDescriptionRef desc2,
                                                                CFTypeRef formatDescriptionExtensionKeysToIgnore,
                                                                CFTypeRef sampleDescriptionExtensionAtomKeysToIgnore)
    CM_AVAILABLE_10_7;

/* Return the media type of a format description. */
CM_EXPORT CMMediaType CMFormatDescriptionGetMediaType(CMFormatDescriptionRef desc) CM_AVAILABLE_10_7;

/* Return the media subtype (the codec type) of a format description. */
CM_EXPORT FourCharCode CMFormatDescriptionGetMediaSubType(CMFormatDescriptionRef desc) CM_AVAILABLE_10_7;

/* Return the extensions dictionary of a format description. */
CM_EXPORT CFDictionaryRef CMFormatDescriptionGetExtensions(CMFormatDescriptionRef desc) CM_AVAILABLE_10_7;

/* The common extension keys. */
CM_EXPORT const CFStringRef kCMFormatDescriptionExtension_OriginalCompressionSettings CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMFormatDescriptionExtension_SampleDescriptionExtensionAtoms CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMFormatDescriptionExtension_VerbatimSampleDescription CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMFormatDescriptionExtension_VerbatimISOSampleEntry CM_AVAILABLE_10_7;
#define kCMFormatDescriptionExtension_VerbatimImageDescription kCMFormatDescriptionExtension_VerbatimSampleDescription

/* Return the value of one extension of a format description. */
CM_EXPORT CFPropertyListRef CMFormatDescriptionGetExtension(CMFormatDescriptionRef desc,
                                                            CFStringRef extensionKey) CM_AVAILABLE_10_7;

/* ---- Audio ---- */

/* The audio codec types that Core Media adds to those of Core Audio. */
typedef FourCharCode CMAudioCodecType;
enum {
	kCMAudioCodecType_AAC_LCProtected = 'paac',
	kCMAudioCodecType_AAC_AudibleProtected = 'aaac'
};

/* A reference to an audio format description. */
typedef CMFormatDescriptionRef CMAudioFormatDescriptionRef;

/* Make an audio format description. */
CM_EXPORT OSStatus CMAudioFormatDescriptionCreate(CFAllocatorRef allocator, const AudioStreamBasicDescription *asbd,
                                                  size_t layoutSize, const AudioChannelLayout *layout,
                                                  size_t magicCookieSize, const void *magicCookie,
                                                  CFDictionaryRef extensions,
                                                  CMAudioFormatDescriptionRef *outDesc) CM_AVAILABLE_10_7;

/* Return the stream basic description of an audio format description. */
CM_EXPORT const AudioStreamBasicDescription *
CMAudioFormatDescriptionGetStreamBasicDescription(CMAudioFormatDescriptionRef desc) CM_AVAILABLE_10_7;

/* Return the magic cookie of an audio format description, and its size. */
CM_EXPORT const void *CMAudioFormatDescriptionGetMagicCookie(CMAudioFormatDescriptionRef desc,
                                                             size_t *cookieSizeOut) CM_AVAILABLE_10_7;

/* Return the channel layout of an audio format description, and its size. */
CM_EXPORT const AudioChannelLayout *CMAudioFormatDescriptionGetChannelLayout(CMAudioFormatDescriptionRef desc,
                                                                             size_t *layoutSize) CM_AVAILABLE_10_7;

/* Return the format list of an audio format description, and its size. */
CM_EXPORT const AudioFormatListItem *CMAudioFormatDescriptionGetFormatList(CMAudioFormatDescriptionRef desc,
                                                                           size_t *formatListSize) CM_AVAILABLE_10_7;

/* Return the richest format of the list that the system can decode. */
CM_EXPORT const AudioFormatListItem *
CMAudioFormatDescriptionGetRichestDecodableFormat(CMAudioFormatDescriptionRef desc) CM_AVAILABLE_10_7;

/* Return the most compatible format of the list. */
CM_EXPORT const AudioFormatListItem *
CMAudioFormatDescriptionGetMostCompatibleFormat(CMAudioFormatDescriptionRef desc) CM_AVAILABLE_10_7;

/* Make one audio format description that summarizes an array of them. */
CM_EXPORT OSStatus CMAudioFormatDescriptionCreateSummary(CFAllocatorRef allocator,
                                                         CFArrayRef formatDescriptionArray, uint32_t flags,
                                                         CMAudioFormatDescriptionRef *summaryFormatDescriptionOut)
    CM_AVAILABLE_10_7;

/* The parts of an audio format description that CMAudioFormatDescriptionEqual compares. */
enum {
	kCMAudioFormatDescriptionMask_StreamBasicDescription = (1 << 0),
	kCMAudioFormatDescriptionMask_MagicCookie = (1 << 1),
	kCMAudioFormatDescriptionMask_ChannelLayout = (1 << 2),
	kCMAudioFormatDescriptionMask_Extensions = (1 << 3),
	kCMAudioFormatDescriptionMask_All = kCMAudioFormatDescriptionMask_StreamBasicDescription |
	                                    kCMAudioFormatDescriptionMask_MagicCookie |
	                                    kCMAudioFormatDescriptionMask_ChannelLayout |
	                                    kCMAudioFormatDescriptionMask_Extensions
};
typedef uint32_t CMAudioFormatDescriptionMask;

/* Compare the given parts of two audio format descriptions. */
CM_EXPORT Boolean CMAudioFormatDescriptionEqual(CMAudioFormatDescriptionRef desc1, CMAudioFormatDescriptionRef desc2,
                                                CMAudioFormatDescriptionMask equalityMask,
                                                CMAudioFormatDescriptionMask *equalityMaskOut) CM_AVAILABLE_10_7;

/* ---- Video ---- */

/* A reference to a video format description. */
typedef CMFormatDescriptionRef CMVideoFormatDescriptionRef;

/* The pixel formats of uncompressed video. */
typedef FourCharCode CMPixelFormatType;
enum {
	kCMPixelFormat_32ARGB = 32,
	kCMPixelFormat_32BGRA = 'BGRA',
	kCMPixelFormat_24RGB = 24,
	kCMPixelFormat_16BE555 = 16,
	kCMPixelFormat_16BE565 = 'B565',
	kCMPixelFormat_16LE555 = 'L555',
	kCMPixelFormat_16LE565 = 'L565',
	kCMPixelFormat_16LE5551 = '5551',
	kCMPixelFormat_422YpCbCr8 = '2vuy',
	kCMPixelFormat_422YpCbCr8_yuvs = 'yuvs',
	kCMPixelFormat_444YpCbCr8 = 'v308',
	kCMPixelFormat_4444YpCbCrA8 = 'v408',
	kCMPixelFormat_422YpCbCr16 = 'v216',
	kCMPixelFormat_422YpCbCr10 = 'v210',
	kCMPixelFormat_444YpCbCr10 = 'v410',
	kCMPixelFormat_8IndexedGray_WhiteIsZero = 0x00000028
};

/* The video codec types. */
typedef FourCharCode CMVideoCodecType;
enum {
	kCMVideoCodecType_422YpCbCr8 = kCMPixelFormat_422YpCbCr8,
	kCMVideoCodecType_Animation = 'rle ',
	kCMVideoCodecType_Cinepak = 'cvid',
	kCMVideoCodecType_JPEG = 'jpeg',
	kCMVideoCodecType_JPEG_OpenDML = 'dmb1',
	kCMVideoCodecType_SorensonVideo = 'SVQ1',
	kCMVideoCodecType_SorensonVideo3 = 'SVQ3',
	kCMVideoCodecType_H263 = 'h263',
	kCMVideoCodecType_H264 = 'avc1',
	kCMVideoCodecType_MPEG4Video = 'mp4v',
	kCMVideoCodecType_MPEG2Video = 'mp2v',
	kCMVideoCodecType_MPEG1Video = 'mp1v',
	kCMVideoCodecType_DVCNTSC = 'dvc ',
	kCMVideoCodecType_DVCPAL = 'dvcp',
	kCMVideoCodecType_DVCProPAL = 'dvpp',
	kCMVideoCodecType_DVCPro50NTSC = 'dv5n',
	kCMVideoCodecType_DVCPro50PAL = 'dv5p',
	kCMVideoCodecType_DVCPROHD720p60 = 'dvhp',
	kCMVideoCodecType_DVCPROHD720p50 = 'dvhq',
	kCMVideoCodecType_DVCPROHD1080i60 = 'dvh6',
	kCMVideoCodecType_DVCPROHD1080i50 = 'dvh5',
	kCMVideoCodecType_DVCPROHD1080p30 = 'dvh3',
	kCMVideoCodecType_DVCPROHD1080p25 = 'dvh2',
	kCMVideoCodecType_AppleProRes4444 = 'ap4h',
	kCMVideoCodecType_AppleProRes422HQ = 'apch',
	kCMVideoCodecType_AppleProRes422 = 'apcn',
	kCMVideoCodecType_AppleProRes422LT = 'apcs',
	kCMVideoCodecType_AppleProRes422Proxy = 'apco'
};

/* The width and the height of video, in pixels. */
typedef struct {
	int32_t width;
	int32_t height;
} CMVideoDimensions;

/* The video extension keys. Some have the same value as a Core Video key. */
CM_EXPORT const CFStringRef kCMFormatDescriptionExtension_FormatName CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMFormatDescriptionExtension_Depth CM_AVAILABLE_10_7;
#define kCMFormatDescriptionExtension_CleanAperture kCVImageBufferCleanApertureKey
#define kCMFormatDescriptionKey_CleanApertureWidth kCVImageBufferCleanApertureWidthKey
#define kCMFormatDescriptionKey_CleanApertureHeight kCVImageBufferCleanApertureHeightKey
#define kCMFormatDescriptionKey_CleanApertureHorizontalOffset kCVImageBufferCleanApertureHorizontalOffsetKey
#define kCMFormatDescriptionKey_CleanApertureVerticalOffset kCVImageBufferCleanApertureVerticalOffsetKey
CM_EXPORT const CFStringRef kCMFormatDescriptionKey_CleanApertureWidthRational CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMFormatDescriptionKey_CleanApertureHeightRational CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMFormatDescriptionKey_CleanApertureHorizontalOffsetRational CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMFormatDescriptionKey_CleanApertureVerticalOffsetRational CM_AVAILABLE_10_7;
#define kCMFormatDescriptionExtension_FieldCount kCVImageBufferFieldCountKey
#define kCMFormatDescriptionExtension_FieldDetail kCVImageBufferFieldDetailKey
#define kCMFormatDescriptionFieldDetail_TemporalTopFirst kCVImageBufferFieldDetailTemporalTopFirst
#define kCMFormatDescriptionFieldDetail_TemporalBottomFirst kCVImageBufferFieldDetailTemporalBottomFirst
#define kCMFormatDescriptionFieldDetail_SpatialFirstLineEarly kCVImageBufferFieldDetailSpatialFirstLineEarly
#define kCMFormatDescriptionFieldDetail_SpatialFirstLineLate kCVImageBufferFieldDetailSpatialFirstLineLate
#define kCMFormatDescriptionExtension_PixelAspectRatio kCVImageBufferPixelAspectRatioKey
#define kCMFormatDescriptionKey_PixelAspectRatioHorizontalSpacing kCVImageBufferPixelAspectRatioHorizontalSpacingKey
#define kCMFormatDescriptionKey_PixelAspectRatioVerticalSpacing kCVImageBufferPixelAspectRatioVerticalSpacingKey
#define kCMFormatDescriptionExtension_ColorPrimaries kCVImageBufferColorPrimariesKey
#define kCMFormatDescriptionColorPrimaries_ITU_R_709_2 kCVImageBufferColorPrimaries_ITU_R_709_2
#define kCMFormatDescriptionColorPrimaries_EBU_3213 kCVImageBufferColorPrimaries_EBU_3213
#define kCMFormatDescriptionColorPrimaries_SMPTE_C kCVImageBufferColorPrimaries_SMPTE_C
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* The P22 phosphor primaries (10.8 and later). */
CM_EXPORT const CFStringRef kCMFormatDescriptionColorPrimaries_P22 CM_AVAILABLE_10_8;
#endif
#define kCMFormatDescriptionExtension_TransferFunction kCVImageBufferTransferFunctionKey
#define kCMFormatDescriptionTransferFunction_ITU_R_709_2 kCVImageBufferTransferFunction_ITU_R_709_2
#define kCMFormatDescriptionTransferFunction_SMPTE_240M_1995 kCVImageBufferTransferFunction_SMPTE_240M_1995
#define kCMFormatDescriptionTransferFunction_UseGamma kCVImageBufferTransferFunction_UseGamma
#define kCMFormatDescriptionExtension_GammaLevel kCVImageBufferGammaLevelKey
#define kCMFormatDescriptionExtension_YCbCrMatrix kCVImageBufferYCbCrMatrixKey
#define kCMFormatDescriptionYCbCrMatrix_ITU_R_709_2 kCVImageBufferYCbCrMatrix_ITU_R_709_2
#define kCMFormatDescriptionYCbCrMatrix_ITU_R_601_4 kCVImageBufferYCbCrMatrix_ITU_R_601_4
#define kCMFormatDescriptionYCbCrMatrix_SMPTE_240M_1995 kCVImageBufferYCbCrMatrix_SMPTE_240M_1995
CM_EXPORT const CFStringRef kCMFormatDescriptionExtension_FullRangeVideo CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMFormatDescriptionExtension_ICCProfile CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMFormatDescriptionExtension_BytesPerRow CM_AVAILABLE_10_7;
#define kCMFormatDescriptionExtension_ChromaLocationTopField kCVImageBufferChromaLocationTopFieldKey
#define kCMFormatDescriptionExtension_ChromaLocationBottomField kCVImageBufferChromaLocationBottomFieldKey
#define kCMFormatDescriptionChromaLocation_Left kCVImageBufferChromaLocation_Left
#define kCMFormatDescriptionChromaLocation_Center kCVImageBufferChromaLocation_Center
#define kCMFormatDescriptionChromaLocation_TopLeft kCVImageBufferChromaLocation_TopLeft
#define kCMFormatDescriptionChromaLocation_Top kCVImageBufferChromaLocation_Top
#define kCMFormatDescriptionChromaLocation_BottomLeft kCVImageBufferChromaLocation_BottomLeft
#define kCMFormatDescriptionChromaLocation_Bottom kCVImageBufferChromaLocation_Bottom
#define kCMFormatDescriptionChromaLocation_DV420 kCVImageBufferChromaLocation_DV420
CM_EXPORT const CFStringRef kCMFormatDescriptionConformsToMPEG2VideoProfile CM_AVAILABLE_10_7;

/* The MPEG-2 video profiles. */
enum {
	kCMMPEG2VideoProfile_HDV_720p30 = 'hdv1',
	kCMMPEG2VideoProfile_HDV_1080i60 = 'hdv2',
	kCMMPEG2VideoProfile_HDV_1080i50 = 'hdv3',
	kCMMPEG2VideoProfile_HDV_720p24 = 'hdv4',
	kCMMPEG2VideoProfile_HDV_720p25 = 'hdv5',
	kCMMPEG2VideoProfile_HDV_1080p24 = 'hdv6',
	kCMMPEG2VideoProfile_HDV_1080p25 = 'hdv7',
	kCMMPEG2VideoProfile_HDV_1080p30 = 'hdv8',
	kCMMPEG2VideoProfile_HDV_720p60 = 'hdv9',
	kCMMPEG2VideoProfile_HDV_720p50 = 'hdva',
	kCMMPEG2VideoProfile_XDCAM_HD_1080i60_VBR35 = 'xdv2',
	kCMMPEG2VideoProfile_XDCAM_HD_1080i50_VBR35 = 'xdv3',
	kCMMPEG2VideoProfile_XDCAM_HD_1080p24_VBR35 = 'xdv6',
	kCMMPEG2VideoProfile_XDCAM_HD_1080p25_VBR35 = 'xdv7',
	kCMMPEG2VideoProfile_XDCAM_HD_1080p30_VBR35 = 'xdv8',
	kCMMPEG2VideoProfile_XDCAM_EX_720p24_VBR35 = 'xdv4',
	kCMMPEG2VideoProfile_XDCAM_EX_720p25_VBR35 = 'xdv5',
	kCMMPEG2VideoProfile_XDCAM_EX_720p30_VBR35 = 'xdv1',
	kCMMPEG2VideoProfile_XDCAM_EX_720p50_VBR35 = 'xdva',
	kCMMPEG2VideoProfile_XDCAM_EX_720p60_VBR35 = 'xdv9',
	kCMMPEG2VideoProfile_XDCAM_EX_1080i60_VBR35 = 'xdvb',
	kCMMPEG2VideoProfile_XDCAM_EX_1080i50_VBR35 = 'xdvc',
	kCMMPEG2VideoProfile_XDCAM_EX_1080p24_VBR35 = 'xdvd',
	kCMMPEG2VideoProfile_XDCAM_EX_1080p25_VBR35 = 'xdve',
	kCMMPEG2VideoProfile_XDCAM_EX_1080p30_VBR35 = 'xdvf',
	kCMMPEG2VideoProfile_XDCAM_HD422_720p50_CBR50 = 'xd5a',
	kCMMPEG2VideoProfile_XDCAM_HD422_720p60_CBR50 = 'xd59',
	kCMMPEG2VideoProfile_XDCAM_HD422_1080i60_CBR50 = 'xd5b',
	kCMMPEG2VideoProfile_XDCAM_HD422_1080i50_CBR50 = 'xd5c',
	kCMMPEG2VideoProfile_XDCAM_HD422_1080p24_CBR50 = 'xd5d',
	kCMMPEG2VideoProfile_XDCAM_HD422_1080p25_CBR50 = 'xd5e',
	kCMMPEG2VideoProfile_XDCAM_HD422_1080p30_CBR50 = 'xd5f',
	kCMMPEG2VideoProfile_XDCAM_HD_540p = 'xdhd',
	kCMMPEG2VideoProfile_XDCAM_HD422_540p = 'xdh2',
	kCMMPEG2VideoProfile_XDCAM_HD422_720p24_CBR50 = 'xd54',
	kCMMPEG2VideoProfile_XDCAM_HD422_720p25_CBR50 = 'xd55',
	kCMMPEG2VideoProfile_XDCAM_HD422_720p30_CBR50 = 'xd51'
};

CM_EXPORT const CFStringRef kCMFormatDescriptionExtension_TemporalQuality CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMFormatDescriptionExtension_SpatialQuality CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMFormatDescriptionExtension_Version CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMFormatDescriptionExtension_RevisionLevel CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMFormatDescriptionExtension_Vendor CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMFormatDescriptionVendor_Apple CM_AVAILABLE_10_7;

/* Make a video format description. */
CM_EXPORT OSStatus CMVideoFormatDescriptionCreate(CFAllocatorRef allocator, CMVideoCodecType codecType,
                                                  int32_t width, int32_t height, CFDictionaryRef extensions,
                                                  CMVideoFormatDescriptionRef *outDesc) CM_AVAILABLE_10_7;

/* Make a video format description that describes an image buffer. */
CM_EXPORT OSStatus CMVideoFormatDescriptionCreateForImageBuffer(CFAllocatorRef allocator,
                                                                CVImageBufferRef imageBuffer,
                                                                CMVideoFormatDescriptionRef *outDesc)
    CM_AVAILABLE_10_7;

/* Return the codec type of a video format description. */
#define CMVideoFormatDescriptionGetCodecType(desc) CMFormatDescriptionGetMediaSubType(desc)

/* Return the encoded dimensions of a video format description. */
CM_EXPORT CMVideoDimensions CMVideoFormatDescriptionGetDimensions(CMVideoFormatDescriptionRef videoDesc)
    CM_AVAILABLE_10_7;

/* Return the dimensions of the video on the display. */
CM_EXPORT CGSize CMVideoFormatDescriptionGetPresentationDimensions(CMVideoFormatDescriptionRef videoDesc,
                                                                   Boolean usePixelAspectRatio,
                                                                   Boolean useCleanAperture) CM_AVAILABLE_10_7;

/* Return the clean aperture of a video format description. */
CM_EXPORT CGRect CMVideoFormatDescriptionGetCleanAperture(CMVideoFormatDescriptionRef videoDesc,
                                                          Boolean originIsAtTopLeft) CM_AVAILABLE_10_7;

/* Return the extension keys that video format descriptions and image buffers have in common. */
CM_EXPORT CFArrayRef CMVideoFormatDescriptionGetExtensionKeysCommonWithImageBuffers(void) CM_AVAILABLE_10_7;

/* Return true when a video format description describes an image buffer. */
CM_EXPORT Boolean CMVideoFormatDescriptionMatchesImageBuffer(CMVideoFormatDescriptionRef desc,
                                                             CVImageBufferRef imageBuffer) CM_AVAILABLE_10_7;

/* ---- Muxed ---- */

/* A reference to a muxed format description. */
typedef CMFormatDescriptionRef CMMuxedFormatDescriptionRef;

/* The muxed stream types. */
typedef FourCharCode CMMuxedStreamType;
enum {
	kCMMuxedStreamType_MPEG1System = 'mp1s',
	kCMMuxedStreamType_MPEG2Transport = 'mp2t',
	kCMMuxedStreamType_MPEG2Program = 'mp2p',
	kCMMuxedStreamType_DV = 'dv  '
};

/* Make a muxed format description. */
CM_EXPORT OSStatus CMMuxedFormatDescriptionCreate(CFAllocatorRef allocator, CMMuxedStreamType muxType,
                                                  CFDictionaryRef extensions,
                                                  CMMuxedFormatDescriptionRef *outDesc) CM_AVAILABLE_10_7;

/* Return the stream type of a muxed format description. */
#define CMMuxedFormatDescriptionGetStreamType(desc) CMFormatDescriptionGetMediaSubType(desc)

/* ---- Closed caption ---- */

/* A reference to a closed caption format description. */
typedef CMFormatDescriptionRef CMClosedCaptionFormatDescriptionRef;

/* The closed caption format types. */
typedef FourCharCode CMClosedCaptionFormatType;
enum {
	kCMClosedCaptionFormatType_CEA608 = 'c608',
	kCMClosedCaptionFormatType_CEA708 = 'c708',
	kCMClosedCaptionFormatType_ATSC = 'atcc'
};

/* Return the format type of a closed caption format description. */
#define CMClosedCaptionFormatDescriptionGetFormatType(desc) CMFormatDescriptionGetMediaSubType(desc)

/* ---- Text ---- */

/* The text format types. */
typedef FourCharCode CMTextFormatType;
enum {
	kCMTextFormatType_QTText = 'text',
	kCMTextFormatType_3GText = 'tx3g'
};

/* The display flags of text. */
typedef uint32_t CMTextDisplayFlags;
enum {
	kCMTextDisplayFlag_scrollIn = 0x00000020,
	kCMTextDisplayFlag_scrollOut = 0x00000040,
	kCMTextDisplayFlag_scrollDirectionMask = 0x00000180,
	kCMTextDisplayFlag_scrollDirection_bottomToTop = 0x00000000,
	kCMTextDisplayFlag_scrollDirection_rightToLeft = 0x00000080,
	kCMTextDisplayFlag_scrollDirection_topToBottom = 0x00000100,
	kCMTextDisplayFlag_scrollDirection_leftToRight = 0x00000180,
	kCMTextDisplayFlag_continuousKaraoke = 0x00000800,
	kCMTextDisplayFlag_writeTextVertically = 0x00020000,
	kCMTextDisplayFlag_fillTextRegion = 0x00040000,
	kCMTextDisplayFlag_forcedSubtitlesPresent = 0x40000000,
	kCMTextDisplayFlag_allSubtitlesForced = 0x80000000
};

/* The justification of text. */
typedef int8_t CMTextJustificationValue;
enum {
	kCMTextJustification_left_top = 0,
	kCMTextJustification_centered = 1,
	kCMTextJustification_bottom_right = -1
};

/* The text extension keys. */
CM_EXPORT const CFStringRef kCMTextFormatDescriptionExtension_DisplayFlags CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionExtension_BackgroundColor CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionColor_Red CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionColor_Green CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionColor_Blue CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionColor_Alpha CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionExtension_DefaultTextBox CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionRect_Top CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionRect_Left CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionRect_Bottom CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionRect_Right CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionExtension_DefaultStyle CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionStyle_StartChar CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionStyle_Font CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionStyle_FontFace CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionStyle_ForegroundColor CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionStyle_FontSize CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionExtension_HorizontalJustification CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionExtension_VerticalJustification CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionStyle_EndChar CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionExtension_FontTable CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionExtension_TextJustification CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionStyle_Height CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionStyle_Ascent CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTextFormatDescriptionExtension_DefaultFontName CM_AVAILABLE_10_7;

/* Get the display flags of a text format description. */
CM_EXPORT OSStatus CMTextFormatDescriptionGetDisplayFlags(CMFormatDescriptionRef desc,
                                                          CMTextDisplayFlags *outDisplayFlags) CM_AVAILABLE_10_7;

/* Get the horizontal and the vertical justification of a text format description. */
CM_EXPORT OSStatus CMTextFormatDescriptionGetJustification(CMFormatDescriptionRef desc,
                                                           CMTextJustificationValue *outHorizontalJust,
                                                           CMTextJustificationValue *outVerticalJust)
    CM_AVAILABLE_10_7;

/* Get the default text box of a text format description. */
CM_EXPORT OSStatus CMTextFormatDescriptionGetDefaultTextBox(CMFormatDescriptionRef desc, Boolean originIsAtTopLeft,
                                                            CGFloat heightOfTextTrack,
                                                            CGRect *outDefaultTextBox) CM_AVAILABLE_10_7;

/* Get the default style of a text format description. */
CM_EXPORT OSStatus CMTextFormatDescriptionGetDefaultStyle(CMFormatDescriptionRef desc, uint16_t *outLocalFontID,
                                                          Boolean *outBold, Boolean *outItalic,
                                                          Boolean *outUnderline, CGFloat *outFontSize,
                                                          CGFloat outColorComponents[4]) CM_AVAILABLE_10_7;

/* Get the name of a font of a text format description, by its local font ID. */
CM_EXPORT OSStatus CMTextFormatDescriptionGetFontName(CMFormatDescriptionRef desc, uint16_t localFontID,
                                                      CFStringRef *outFontName) CM_AVAILABLE_10_7;

/* ---- Time code ---- */

/* A reference to a time code format description. */
typedef CMFormatDescriptionRef CMTimeCodeFormatDescriptionRef;

/* The time code format types. */
typedef FourCharCode CMTimeCodeFormatType;
enum {
	kCMTimeCodeFormatType_TimeCode32 = 'tmcd',
	kCMTimeCodeFormatType_TimeCode64 = 'tc64',
	kCMTimeCodeFormatType_Counter32 = 'cn32',
	kCMTimeCodeFormatType_Counter64 = 'cn64'
};

/* The time code flags. */
enum {
	kCMTimeCodeFlag_DropFrame = 1 << 0,
	kCMTimeCodeFlag_24HourMax = 1 << 1,
	kCMTimeCodeFlag_NegTimesOK = 1 << 2
};

/* Make a time code format description. */
CM_EXPORT OSStatus CMTimeCodeFormatDescriptionCreate(CFAllocatorRef allocator,
                                                     CMTimeCodeFormatType timeCodeFormatType, CMTime frameDuration,
                                                     uint32_t frameQuanta, uint32_t tcFlags,
                                                     CFDictionaryRef extensions,
                                                     CMTimeCodeFormatDescriptionRef *descOut) CM_AVAILABLE_10_7;

/* Return the duration of one frame of a time code format description. */
CM_EXPORT CMTime CMTimeCodeFormatDescriptionGetFrameDuration(CMTimeCodeFormatDescriptionRef timeCodeFormatDescription)
    CM_AVAILABLE_10_7;

/* Return the number of frames in one second (the frame quanta). */
CM_EXPORT uint32_t CMTimeCodeFormatDescriptionGetFrameQuanta(CMTimeCodeFormatDescriptionRef timeCodeFormatDescription)
    CM_AVAILABLE_10_7;

/* Return the format type of a time code format description. */
#define CMTimeCodeFormatDescriptionGetFormatType(desc) CMFormatDescriptionGetMediaSubType(desc)

/* Return the time code flags of a time code format description. */
CM_EXPORT uint32_t
CMTimeCodeFormatDescriptionGetTimeCodeFlags(CMTimeCodeFormatDescriptionRef desc) CM_AVAILABLE_10_7;

/* The time code extension keys. */
CM_EXPORT const CFStringRef kCMTimeCodeFormatDescriptionExtension_SourceReferenceName CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTimeCodeFormatDescriptionKey_Value CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMTimeCodeFormatDescriptionKey_LangCode CM_AVAILABLE_10_7;

/* ---- Metadata ---- */

/* A reference to a metadata format description. */
typedef CMFormatDescriptionRef CMMetadataFormatDescriptionRef;

/* The metadata format types. */
typedef FourCharCode CMMetadataFormatType;
enum {
	kCMTimedMetadataFormatType_ICY = 'icy ',
	kCMTimedMetadataFormatType_ID3 = 'id3 ',
	kCMTimedMetadataFormatType_Boxed = 'mebx'
};

/* The metadata extension keys. */
CM_EXPORT const CFStringRef kCMFormatDescriptionExtensionKey_MetadataKeyTable CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMMetadataFormatDescriptionKey_Namespace CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMMetadataFormatDescriptionKey_Value CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMMetadataFormatDescriptionKey_LocalID CM_AVAILABLE_10_7;

/* Make a metadata format description from an array of key dictionaries. */
CM_EXPORT OSStatus CMMetadataFormatDescriptionCreateWithKeys(CFAllocatorRef allocator,
                                                             CMMetadataFormatType metadataType, CFArrayRef keys,
                                                             CMMetadataFormatDescriptionRef *outDesc)
    CM_AVAILABLE_10_7;

/* Return the key dictionary of a local key ID. */
CM_EXPORT CFDictionaryRef CMMetadataFormatDescriptionGetKeyWithLocalID(CMMetadataFormatDescriptionRef desc,
                                                                       OSType localKeyID) CM_AVAILABLE_10_7;

#pragma pack(pop)

#if defined(__cplusplus)
}
#endif

#endif /* CMFORMATDESCRIPTION_H */
