/*
 * CGLTypes.h: the types of CGL, the OpenGL interface of the Core
 * OpenGL layer.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * CGL documentation.
 */
#ifndef _CGLTYPES_H
#define _CGLTYPES_H

#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _CGLContextObject *CGLContextObj;
typedef struct _CGLPixelFormatObject *CGLPixelFormatObj;
typedef struct _CGLRendererInfoObject *CGLRendererInfoObj;
typedef struct _CGLPBufferObject *CGLPBufferObj;

/* The attributes of a pixel format. A boolean attribute is there or
 * not; the others are followed by a value. */
typedef enum _CGLPixelFormatAttribute {
	kCGLPFAAllRenderers = 1,
	kCGLPFADoubleBuffer = 5,
	kCGLPFAStereo = 6,
	kCGLPFAAuxBuffers = 7,
	kCGLPFAColorSize = 8,
	kCGLPFAAlphaSize = 11,
	kCGLPFADepthSize = 12,
	kCGLPFAStencilSize = 13,
	kCGLPFAAccumSize = 14,
	kCGLPFAMinimumPolicy = 51,
	kCGLPFAMaximumPolicy = 52,
	kCGLPFAOffScreen = 53,
	kCGLPFAFullScreen = 54,
	kCGLPFASampleBuffers = 55,
	kCGLPFASamples = 56,
	kCGLPFAAuxDepthStencil = 57,
	kCGLPFAColorFloat = 58,
	kCGLPFAMultisample = 59,
	kCGLPFASupersample = 60,
	kCGLPFASampleAlpha = 61,
	kCGLPFARendererID = 70,
	kCGLPFASingleRenderer = 71,
	kCGLPFANoRecovery = 72,
	kCGLPFAAccelerated = 73,
	kCGLPFAClosestPolicy = 74,
	kCGLPFARobust = 75,
	kCGLPFABackingStore = 76,
	kCGLPFAMPSafe = 78,
	kCGLPFAWindow = 80,
	kCGLPFAMultiScreen = 81,
	kCGLPFACompliant = 83,
	kCGLPFADisplayMask = 84,
	kCGLPFAPBuffer = 90,
	kCGLPFARemotePBuffer = 91,
	kCGLPFAVirtualScreenCount = 128
} CGLPixelFormatAttribute;

/* The properties of a renderer, for CGLDescribeRenderer. */
typedef enum _CGLRendererProperty {
	kCGLRPOffScreen = 53,
	kCGLRPFullScreen = 54,
	kCGLRPRendererID = 70,
	kCGLRPAccelerated = 73,
	kCGLRPRobust = 75,
	kCGLRPBackingStore = 76,
	kCGLRPMPSafe = 78,
	kCGLRPWindow = 80,
	kCGLRPMultiScreen = 81,
	kCGLRPCompliant = 83,
	kCGLRPDisplayMask = 84,
	kCGLRPBufferModes = 100,
	kCGLRPColorModes = 103,
	kCGLRPAccumModes = 104,
	kCGLRPDepthModes = 105,
	kCGLRPStencilModes = 106,
	kCGLRPMaxAuxBuffers = 107,
	kCGLRPMaxSampleBuffers = 108,
	kCGLRPMaxSamples = 109,
	kCGLRPSampleModes = 110,
	kCGLRPSampleAlpha = 111,
	kCGLRPVideoMemory = 120,
	kCGLRPTextureMemory = 121,
	kCGLRPRendererCount = 128
} CGLRendererProperty;

/* The options of a context that CGLEnable and CGLDisable change. */
typedef enum _CGLContextEnable {
	kCGLCESwapRectangle = 201,
	kCGLCESwapLimit = 203,
	kCGLCERasterization = 221,
	kCGLCEStateValidation = 301,
	kCGLCESurfaceBackingSize = 305,
	kCGLCEDisplayListOptimization = 307,
	kCGLCEMPEngine = 313
} CGLContextEnable;

/* The parameters of a context, for CGLSetParameter and CGLGetParameter. */
typedef enum _CGLContextParameter {
	kCGLCPSwapRectangle = 200,
	kCGLCPSwapInterval = 222,
	kCGLCPDispatchTableSize = 224,
	kCGLCPClientStorage = 226,
	kCGLCPSurfaceTexture = 228,
	kCGLCPSurfaceOrder = 235,
	kCGLCPSurfaceOpacity = 236,
	kCGLCPSurfaceBackingSize = 304,
	kCGLCPSurfaceSurfaceVolatile = 306,
	kCGLCPReclaimResources = 308,
	kCGLCPCurrentRendererID = 309,
	kCGLCPGPUVertexProcessing = 310,
	kCGLCPGPUFragmentProcessing = 311
} CGLContextParameter;

/* The options of the library, for CGLSetOption and CGLGetOption. */
typedef enum _CGLGlobalOption {
	kCGLGOFormatCacheSize = 501,
	kCGLGOClearFormatCache = 502,
	kCGLGORetainRenderers = 503,
	kCGLGOResetLibrary = 504,
	kCGLGOUseErrorHandler = 505,
	kCGLGOUseBuildCache = 506
} CGLGlobalOption;

/* The results of the CGL functions. */
typedef enum _CGLError {
	kCGLNoError = 0,
	kCGLBadAttribute = 10000,
	kCGLBadProperty = 10001,
	kCGLBadPixelFormat = 10002,
	kCGLBadRendererInfo = 10003,
	kCGLBadContext = 10004,
	kCGLBadDrawable = 10005,
	kCGLBadDisplay = 10006,
	kCGLBadState = 10007,
	kCGLBadValue = 10008,
	kCGLBadMatch = 10009,
	kCGLBadEnumeration = 10010,
	kCGLBadOffScreen = 10011,
	kCGLBadFullScreen = 10012,
	kCGLBadWindow = 10013,
	kCGLBadAddress = 10014,
	kCGLBadCodeModule = 10015,
	kCGLBadAlloc = 10016,
	kCGLBadConnection = 10017
} CGLError;

/* The buffer modes of kCGLRPBufferModes. */
#define kCGLMonoscopicBit 0x00000001
#define kCGLStereoscopicBit 0x00000002
#define kCGLSingleBufferBit 0x00000004
#define kCGLDoubleBufferBit 0x00000008

#ifdef __cplusplus
}
#endif

#endif
