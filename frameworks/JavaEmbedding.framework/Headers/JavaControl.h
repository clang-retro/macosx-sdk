/*
 * JavaControl.h: show a Java frame in a Carbon control (Java Embedding).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Java Embedding and Java Native Interface
 * documentation.
 *
 * Only Mac OS X 10.1 to 10.3 have the JavaEmbedding framework. For
 * another release, this header declares nothing.
 */
#ifndef __JAVACONTROL__
#define __JAVACONTROL__

#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1010 && MAC_OS_X_VERSION_MAX_ALLOWED < 1040

#include <Carbon/Carbon.h>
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

/* The error codes of Java Embedding. */
enum {
	errJavaEmbeddingNotYetImplemented = -9950,
	errJavaEmbeddingIntializationFailed = -9962,
	errJavaEmbeddingMissingURL = -9955,
	errJavaEmbeddingCouldNotCreateApplet = -9956,
	errJavaEmbeddingCouldNotEmbedFrame = -9957,
	errJavaEmbeddingCouldNotConvertURL = -9958,
	errJavaEmbeddingNotAFrame = -9959,
	errJavaEmbeddingControlNotEmbedded = -9960,
	errJavaEmbeddingExceptionThrown = -9961,
	errJavaEmbeddingJavaDisabled = -9963
};

/* Makes a control in window INNATIVEWINDOW that shows the Java frame INAPPLETFRAME. */
extern OSStatus CreateJavaControl(JNIEnv *env, WindowRef inNativeWindow, const Rect *inBounds, jobject inAppletFrame, Boolean inVisible, ControlRef *outControl);

/* Moves the Java control to (POSX, POSY) and clips it to the clip rectangle. */
extern OSStatus MoveAndClipJavaControl(JNIEnv *env, ControlRef theControl, int posX, int posY, int clipX, int clipY, int clipWidth, int clipHeight);

/* Changes the size of the Java control. */
extern OSStatus SizeJavaControl(JNIEnv *env, ControlRef theControl, int width, int height);

/* Shows or hides the Java control. */
extern OSStatus ShowHideJavaControl(JNIEnv *env, ControlRef theControl, Boolean visible);

/* Stops the drawing of the Java control in the background. */
extern OSStatus StopJavaControlAsyncDrawing(JNIEnv *env, ControlRef theControl);

/* Starts again the drawing of the Java control in the background. */
extern OSStatus RestartJavaControlAsyncDrawing(JNIEnv *env, ControlRef theControl);

/* Draws the Java control. */
extern OSStatus DrawJavaControl(JNIEnv *env, ControlRef theControl);

/* Gets the Java window object of the window INMACWINDOW. */
extern OSStatus GetJavaWindowFromWindow(JNIEnv *env, WindowRef inMacWindow, jobject *outJavaWindow);

/* Gets the window of the Java window object INJAVAWINDOW. */
extern OSStatus GetWindowFromJavaWindow(JNIEnv *env, jobject inJavaWindow, WindowRef *outMacWindow);

/* Gets the Java frame that the control INMACCONTROL shows. */
extern OSStatus GetJavaFrameFromControl(JNIEnv *env, ControlRef inMacControl, jobject *outJavaFrame);

/* Gets the control that shows the Java frame INJAVAFRAME. */
extern OSStatus GetControlFromJavaFrame(JNIEnv *env, jobject inJavaFrame, ControlRef *outMacControl);

#ifdef __cplusplus
}
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1010 && MAC_OS_X_VERSION_MAX_ALLOWED < 1040 */

#endif /* __JAVACONTROL__ */
