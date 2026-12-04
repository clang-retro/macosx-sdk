/*
 * jawt.h: the AWT native interface: draw in a Java component from C.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Java Embedding and Java Native Interface
 * documentation.
 *
 * Only Mac OS X 10.1 to 10.3 have the JavaEmbedding framework. For
 * another release, this header declares nothing.
 */
#ifndef _JAVASOFT_JAWT_H_
#define _JAVASOFT_JAWT_H_

#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1010 && MAC_OS_X_VERSION_MAX_ALLOWED < 1040


/*
 * The JNI types that this header uses. They come from <JavaVM/jni.h> when
 * the SDK has it. Else this header gives the types that the Java Native
 * Interface specification gives, without the function tables.
 */
#if defined(__has_include) && __has_include(<JavaVM/jni.h>)
#include <JavaVM/jni.h>
#elif !defined(_JAVASOFT_JNI_H_) && !defined(__RETRO_JNI_TYPES__)
#define __RETRO_JNI_TYPES__
typedef unsigned char jboolean;
typedef int jint;
typedef struct _jobject *jobject;
struct JNINativeInterface_;
typedef const struct JNINativeInterface_ *JNIEnv;
typedef struct JavaVMInitArgs JavaVMInitArgs;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* The version of JAWT. */
#define JAWT_VERSION_1_3 0x00010003

/* The bits of the result of Lock. */
#define JAWT_LOCK_ERROR 0x00000001
#define JAWT_LOCK_CLIP_CHANGED 0x00000002
#define JAWT_LOCK_BOUNDS_CHANGED 0x00000004
#define JAWT_LOCK_SURFACE_CHANGED 0x00000008

/* A rectangle. */
typedef struct jawt_Rectangle {
	jint x;
	jint y;
	jint width;
	jint height;
} JAWT_Rectangle;

struct jawt_DrawingSurface;

/* The information of a locked drawing surface. */
typedef struct jawt_DrawingSurfaceInfo {
	void *platformInfo;
	struct jawt_DrawingSurface *ds;
	JAWT_Rectangle bounds;
	jint clipSize;
	JAWT_Rectangle *clip;
} JAWT_DrawingSurfaceInfo;

/* The drawing surface of a component. */
typedef struct jawt_DrawingSurface {
	JNIEnv *env;
	jobject target;
	jint (*Lock)(struct jawt_DrawingSurface *ds);
	JAWT_DrawingSurfaceInfo *(*GetDrawingSurfaceInfo)(struct jawt_DrawingSurface *ds);
	void (*FreeDrawingSurfaceInfo)(JAWT_DrawingSurfaceInfo *dsi);
	void (*Unlock)(struct jawt_DrawingSurface *ds);
} JAWT_DrawingSurface;

/* The functions of the AWT native interface. */
typedef struct jawt {
	jint version;
	JAWT_DrawingSurface *(*GetDrawingSurface)(JNIEnv *env, jobject target);
	void (*FreeDrawingSurface)(JAWT_DrawingSurface *ds);
} JAWT;

/* Fills in AWT (set awt->version first). Returns false if the version is not supported. */
extern jboolean JAWT_GetAWT(JNIEnv *env, JAWT *awt);

#ifdef __cplusplus
}
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1010 && MAC_OS_X_VERSION_MAX_ALLOWED < 1040 */

#endif /* _JAVASOFT_JAWT_H_ */
