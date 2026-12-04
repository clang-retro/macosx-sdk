/*
 * JavaFrameView.h: a Cocoa view that shows a java.awt.Frame (Mac OS X
 * 10.5).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Java Frame Embedding documentation.
 */
#import <Cocoa/Cocoa.h>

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

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The notification that the view sends when it has made its Java frame. */
extern NSString *JavaFrameViewDidCreateJavaFrame;

/* The view. Do not make a subclass of it on i386 or ppc. */
@interface JavaFrameView : NSView {
	void *_retro_JavaFrameView_reserved[6];
}
/* Set the options of the Java virtual machine before the first view starts it. */
+ (void)setJavaStartupOptions:(NSArray *)options;
/* Make a view that shows a frame of the Java class CLASSNAME (a subclass of java.awt.Frame). */
- (id)initWithFrame:(NSRect)frame javaFrameClassName:(NSString *)className;
- (NSString *)javaFrameClassName;
- (void)setJavaFrameClassName:(NSString *)className;
/* The Java frame, or NULL before the view made it. */
- (jobject)javaFrame;
- (id)delegate;
- (void)setDelegate:(id)delegate;
@end
#endif
