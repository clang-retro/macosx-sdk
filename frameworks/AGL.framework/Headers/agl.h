/*
 * agl.h: AGL, the OpenGL interface of Carbon: pixel formats, renderers,
 * contexts, drawables and pixel buffers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AGL documentation.
 */
#ifndef _AGL_H
#define _AGL_H

#include <AvailabilityMacros.h>
#include <Carbon/Carbon.h>
#include <OpenGL/gl.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The version of the AGL interface. */
#define AGL_VERSION_2_0 1

/* The opaque objects of AGL. */
typedef GDHandle AGLDevice;
typedef CGrafPtr AGLDrawable;
typedef struct __AGLRendererInfoRec *AGLRendererInfo;
typedef struct __AGLPixelFormatRec *AGLPixelFormat;
typedef struct __AGLContextRec *AGLContext;
typedef struct __AGLPBufferRec *AGLPbuffer;

/* The attributes of a pixel format (the same values as GLX). */
#define AGL_NONE 0
#define AGL_ALL_RENDERERS 1
#define AGL_BUFFER_SIZE 2
#define AGL_LEVEL 3
#define AGL_RGBA 4
#define AGL_DOUBLEBUFFER 5
#define AGL_STEREO 6
#define AGL_AUX_BUFFERS 7
#define AGL_RED_SIZE 8
#define AGL_GREEN_SIZE 9
#define AGL_BLUE_SIZE 10
#define AGL_ALPHA_SIZE 11
#define AGL_DEPTH_SIZE 12
#define AGL_STENCIL_SIZE 13
#define AGL_ACCUM_RED_SIZE 14
#define AGL_ACCUM_GREEN_SIZE 15
#define AGL_ACCUM_BLUE_SIZE 16
#define AGL_ACCUM_ALPHA_SIZE 17

/* The extended attributes of a pixel format. */
#define AGL_PIXEL_SIZE 50
#define AGL_MINIMUM_POLICY 51
#define AGL_MAXIMUM_POLICY 52
#define AGL_OFFSCREEN 53
#define AGL_FULLSCREEN 54
#define AGL_SAMPLE_BUFFERS_ARB 55
#define AGL_SAMPLES_ARB 56
#define AGL_AUX_DEPTH_STENCIL 57
#define AGL_COLOR_FLOAT 58
#define AGL_MULTISAMPLE 59
#define AGL_SUPERSAMPLE 60
#define AGL_SAMPLE_ALPHA 61

/* The renderer attributes of a pixel format. */
#define AGL_RENDERER_ID 70
#define AGL_SINGLE_RENDERER 71
#define AGL_NO_RECOVERY 72
#define AGL_ACCELERATED 73
#define AGL_CLOSEST_POLICY 74
#define AGL_ROBUST 75
#define AGL_BACKING_STORE 76
#define AGL_MP_SAFE 78
#define AGL_WINDOW 80
#define AGL_MULTISCREEN 81
#define AGL_VIRTUAL_SCREEN 82
#define AGL_COMPLIANT 83
#define AGL_PBUFFER 90
#define AGL_REMOTE_PBUFFER 91

/* The properties of a renderer (aglDescribeRenderer). */
#define AGL_BUFFER_MODES 100
#define AGL_MIN_LEVEL 101
#define AGL_MAX_LEVEL 102
#define AGL_COLOR_MODES 103
#define AGL_ACCUM_MODES 104
#define AGL_DEPTH_MODES 105
#define AGL_STENCIL_MODES 106
#define AGL_MAX_AUX_BUFFERS 107
#define AGL_VIDEO_MEMORY 120
#define AGL_TEXTURE_MEMORY 121
#define AGL_RENDERER_COUNT 128

/* The options of a context (aglEnable, aglSetInteger). */
#define AGL_SWAP_RECT 200
#define AGL_BUFFER_RECT 202
#define AGL_SWAP_LIMIT 203
#define AGL_COLORMAP_TRACKING 210
#define AGL_COLORMAP_ENTRY 212
#define AGL_RASTERIZATION 220
#define AGL_SWAP_INTERVAL 222
#define AGL_STATE_VALIDATION 230
#define AGL_BUFFER_NAME 231
#define AGL_ORDER_CONTEXT_TO_FRONT 232
#define AGL_CONTEXT_SURFACE_ID 233
#define AGL_CONTEXT_DISPLAY_ID 234
#define AGL_SURFACE_ORDER 235
#define AGL_SURFACE_OPACITY 236
#define AGL_CLIP_REGION 254
#define AGL_FS_CAPTURE_SINGLE 255
#define AGL_SURFACE_BACKING_SIZE 304
#define AGL_ENABLE_SURFACE_BACKING_SIZE 305
#define AGL_SURFACE_VOLATILE 306

/* The global options (aglConfigure). */
#define AGL_FORMAT_CACHE_SIZE 501
#define AGL_CLEAR_FORMAT_CACHE 502
#define AGL_RETAIN_RENDERERS 503

/* The buffer modes. */
#define AGL_MONOSCOPIC_BIT 0x00000001
#define AGL_STEREOSCOPIC_BIT 0x00000002
#define AGL_SINGLEBUFFER_BIT 0x00000004
#define AGL_DOUBLEBUFFER_BIT 0x00000008

/* The bit depths. */
#define AGL_0_BIT 0x00000001
#define AGL_1_BIT 0x00000002
#define AGL_2_BIT 0x00000004
#define AGL_3_BIT 0x00000008
#define AGL_4_BIT 0x00000010
#define AGL_5_BIT 0x00000020
#define AGL_6_BIT 0x00000040
#define AGL_8_BIT 0x00000080
#define AGL_10_BIT 0x00000100
#define AGL_12_BIT 0x00000200
#define AGL_16_BIT 0x00000400
#define AGL_24_BIT 0x00000800
#define AGL_32_BIT 0x00001000
#define AGL_48_BIT 0x00002000
#define AGL_64_BIT 0x00004000
#define AGL_96_BIT 0x00008000
#define AGL_128_BIT 0x00010000

/* The color modes. */
#define AGL_RGB8_BIT 0x00000001
#define AGL_RGB8_A8_BIT 0x00000002
#define AGL_BGR233_BIT 0x00000004
#define AGL_BGR233_A8_BIT 0x00000008
#define AGL_RGB332_BIT 0x00000010
#define AGL_RGB332_A8_BIT 0x00000020
#define AGL_RGB444_BIT 0x00000040
#define AGL_ARGB4444_BIT 0x00000080
#define AGL_RGB444_A8_BIT 0x00000100
#define AGL_RGB555_BIT 0x00000200
#define AGL_ARGB1555_BIT 0x00000400
#define AGL_RGB555_A8_BIT 0x00000800
#define AGL_RGB565_BIT 0x00001000
#define AGL_RGB565_A8_BIT 0x00002000
#define AGL_RGB888_BIT 0x00004000
#define AGL_ARGB8888_BIT 0x00008000
#define AGL_RGB888_A8_BIT 0x00010000
#define AGL_RGB101010_BIT 0x00020000
#define AGL_ARGB2101010_BIT 0x00040000
#define AGL_RGB101010_A8_BIT 0x00080000
#define AGL_RGB121212_BIT 0x00100000
#define AGL_ARGB12121212_BIT 0x00200000
#define AGL_RGB161616_BIT 0x00400000
#define AGL_ARGB16161616_BIT 0x00800000
#define AGL_INDEX8_BIT 0x20000000
#define AGL_INDEX16_BIT 0x40000000
#define AGL_RGBFLOAT64_BIT 0x01000000
#define AGL_RGBAFLOAT64_BIT 0x02000000
#define AGL_RGBFLOAT128_BIT 0x04000000
#define AGL_RGBAFLOAT128_BIT 0x08000000
#define AGL_RGBFLOAT256_BIT 0x10000000
#define AGL_RGBAFLOAT256_BIT 0x20000000

/* The error codes. */
#define AGL_NO_ERROR 0
#define AGL_BAD_ATTRIBUTE 10000
#define AGL_BAD_PROPERTY 10001
#define AGL_BAD_PIXELFMT 10002
#define AGL_BAD_RENDINFO 10003
#define AGL_BAD_CONTEXT 10004
#define AGL_BAD_DRAWABLE 10005
#define AGL_BAD_GDEV 10006
#define AGL_BAD_STATE 10007
#define AGL_BAD_VALUE 10008
#define AGL_BAD_MATCH 10009
#define AGL_BAD_ENUM 10010
#define AGL_BAD_OFFSCREEN 10011
#define AGL_BAD_FULLSCREEN 10012
#define AGL_BAD_WINDOW 10013
#define AGL_BAD_POINTER 10014
#define AGL_BAD_MODULE 10015
#define AGL_BAD_ALLOC 10016
#define AGL_BAD_CONNECTION 10017

/* Pixel formats. */
extern AGLPixelFormat aglChoosePixelFormat(const AGLDevice *gdevs, GLint ndev, const GLint *attribs);
extern void aglDestroyPixelFormat(AGLPixelFormat pix);
extern AGLPixelFormat aglNextPixelFormat(AGLPixelFormat pix);
extern GLboolean aglDescribePixelFormat(AGLPixelFormat pix, GLint attrib, GLint *value);
extern AGLDevice *aglDevicesOfPixelFormat(AGLPixelFormat pix, GLint *ndevs);

/* Renderers. */
extern AGLRendererInfo aglQueryRendererInfo(const AGLDevice *gdevs, GLint ndev);
extern void aglDestroyRendererInfo(AGLRendererInfo rend);
extern AGLRendererInfo aglNextRendererInfo(AGLRendererInfo rend);
extern GLboolean aglDescribeRenderer(AGLRendererInfo rend, GLint prop, GLint *value);

/* Contexts. */
extern AGLContext aglCreateContext(AGLPixelFormat pix, AGLContext share);
extern GLboolean aglDestroyContext(AGLContext ctx);
extern GLboolean aglCopyContext(AGLContext src, AGLContext dst, GLuint mask);
extern GLboolean aglUpdateContext(AGLContext ctx);
extern GLboolean aglSetCurrentContext(AGLContext ctx);
extern AGLContext aglGetCurrentContext(void);

/* Drawables. */
extern GLboolean aglSetDrawable(AGLContext ctx, AGLDrawable draw);
extern GLboolean aglSetOffScreen(AGLContext ctx, GLsizei width, GLsizei height, GLsizei rowbytes, GLvoid *baseaddr);
extern GLboolean aglSetFullScreen(AGLContext ctx, GLsizei width, GLsizei height, GLsizei freq, GLint device);
extern AGLDrawable aglGetDrawable(AGLContext ctx);

/* Virtual screens. */
extern GLboolean aglSetVirtualScreen(AGLContext ctx, GLint screen);
extern GLint aglGetVirtualScreen(AGLContext ctx);

/* Global options. */
extern void aglGetVersion(GLint *major, GLint *minor);
extern GLboolean aglConfigure(GLenum pname, GLuint param);

/* Buffers and options of a context. */
extern void aglSwapBuffers(AGLContext ctx);
extern GLboolean aglEnable(AGLContext ctx, GLenum pname);
extern GLboolean aglDisable(AGLContext ctx, GLenum pname);
extern GLboolean aglIsEnabled(AGLContext ctx, GLenum pname);
extern GLboolean aglSetInteger(AGLContext ctx, GLenum pname, const GLint *params);
extern GLboolean aglGetInteger(AGLContext ctx, GLenum pname, GLint *params);

/* Fonts. */
extern GLboolean aglUseFont(AGLContext ctx, GLint fontID, Style face, GLint size, GLint first, GLint count, GLint base);

/* Errors. */
extern GLenum aglGetError(void);
extern const GLubyte *aglErrorString(GLenum code);

/* Reset the library. */
extern void aglResetLibrary(void);

/* Surface textures. */
extern void aglSurfaceTexture(AGLContext context, GLenum target, GLenum internalformat, AGLContext surfacecontext) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/* Pixel buffers. */
extern GLboolean aglCreatePBuffer(GLint width, GLint height, GLenum target, GLenum internalFormat, long max_level, AGLPbuffer *pbuffer) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern GLboolean aglDestroyPBuffer(AGLPbuffer pbuffer) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern GLboolean aglDescribePBuffer(AGLPbuffer pbuffer, GLint *width, GLint *height, GLenum *target, GLenum *internalFormat, GLint *max_level) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern GLboolean aglTexImagePBuffer(AGLContext ctx, AGLPbuffer pbuffer, GLint source) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern GLboolean aglSetPBuffer(AGLContext ctx, AGLPbuffer pbuffer, GLint face, GLint level, GLint screen) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern GLboolean aglGetPBuffer(AGLContext ctx, AGLPbuffer *pbuffer, GLint *face, GLint *level, GLint *screen) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* The CGL objects of AGL objects. */
extern GLboolean aglGetCGLContext(AGLContext ctx, void **cgl_ctx) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern GLboolean aglGetCGLPixelFormat(AGLPixelFormat pix, void **cgl_pix) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5
/* Pixel formats and renderers by display. */
extern AGLPixelFormat aglCreatePixelFormat(const GLint *attribs) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern CGDirectDisplayID *aglDisplaysOfPixelFormat(AGLPixelFormat pix, GLint *ndevs) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern AGLRendererInfo aglQueryRendererInfoForCGDirectDisplayIDs(const CGDirectDisplayID *dspIDs, GLint ndev) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* Windows and HIViews as drawables. */
extern GLboolean aglSetWindowRef(AGLContext ctx, WindowRef window) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern WindowRef aglGetWindowRef(AGLContext ctx) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern GLboolean aglSetHIViewRef(AGLContext ctx, HIViewRef hiview) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern HIViewRef aglGetHIViewRef(AGLContext ctx) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif /* _AGL_H */
