/*
 * JavaApplet.h: run Java applets in a Carbon program (Java Embedding).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Java Embedding and Java Native Interface
 * documentation.
 *
 * Only Mac OS X 10.1 to 10.3 have the JavaEmbedding framework. For
 * another release, this header declares nothing.
 */
#ifndef __JAVAAPPLET__
#define __JAVAAPPLET__

#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1010 && MAC_OS_X_VERSION_MAX_ALLOWED < 1040

#include <CoreServices/CoreServices.h>
#include <JavaEmbedding/JavaControl.h>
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

/* The description of an applet: the URLs of the document and the code, and the attributes and parameters of the APPLET tag. */
typedef struct AppletDescriptor {
	CFURLRef docBase;
	CFURLRef codeBase;
	CFDictionaryRef htmlAttrs;
	CFDictionaryRef appletParams;
} AppletDescriptor;

/* An applet arena: the applets of an arena share a class loader. */
typedef struct OpaqueAppletArena *AppletArena;

/* Use kUniqueArena to put the applet in an arena of its own. */
#define kUniqueArena ((AppletArena)NULL)

/* The applet calls this function to show the document at URL in the target frame. */
typedef void (*JE_ShowDocumentCallback)(jobject applet, CFURLRef url, CFStringRef windowName, void *userData);

/* The applet calls this function to show the status text. */
typedef void (*JE_SetStatusCallback)(jobject applet, CFStringRef statusMessage, void *userData);

/* Sets the arguments of the Java VM that Java Embedding needs. */
extern OSStatus GetEmbeddingVMParams(JavaVMInitArgs *ioJavaVMInitArgs) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/* Makes a new applet arena. */
extern OSStatus CreateAppletArena(AppletArena *outNewArena);

/* Makes the applet that APPLET describes in ARENA, and gets the frame that holds it. */
extern OSStatus CreateJavaApplet(JNIEnv *env, AppletDescriptor applet, Boolean trusted, AppletArena arena, jobject *outJavaFrame);

/* The states of an applet. */
enum AppletState {
	kAppletStart = 1,
	kAppletStop = 2,
	kAppletDestroy = 4
};
typedef enum AppletState AppletState;

/* Starts, stops or destroys the applet in the frame INAPPLETFRAME. */
extern OSStatus SetJavaAppletState(JNIEnv *env, jobject inAppletFrame, AppletState inNewState);

/* Sets the function that shows the status text of the applet. */
extern OSStatus RegisterStatusCallback(JNIEnv *env, jobject inJavaFrame, JE_SetStatusCallback showStatusFunction, void *userData);

/* Sets the function that shows a document for the applet. */
extern OSStatus RegisterShowDocumentCallback(JNIEnv *env, jobject inJavaFrame, JE_ShowDocumentCallback showDocumentFunction, void *userData);

#ifdef __cplusplus
}
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1010 && MAC_OS_X_VERSION_MAX_ALLOWED < 1040 */

#endif /* __JAVAAPPLET__ */
