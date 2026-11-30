/*
 * CFFileDescriptor.h: watch a file descriptor of the system with a run
 * loop. Mac OS X 10.5 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Foundation documentation.
 */
#if !defined(__COREFOUNDATION_CFFILEDESCRIPTOR__)
#define __COREFOUNDATION_CFFILEDESCRIPTOR__ 1

#include <CoreFoundation/CFBase.h>
#include <CoreFoundation/CFRunLoop.h>

#if defined(__cplusplus)
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

typedef int CFFileDescriptorNativeDescriptor;

typedef struct __CFFileDescriptor *CFFileDescriptorRef;

/* The callback types (a bit mask). */
enum {
    kCFFileDescriptorReadCallBack = 1UL << 0,
    kCFFileDescriptorWriteCallBack = 1UL << 1
};

typedef void (*CFFileDescriptorCallBack)(CFFileDescriptorRef f, CFOptionFlags callBackTypes, void *info);

typedef struct {
    CFIndex version;
    void *info;
    void *(*retain)(void *info);
    void (*release)(void *info);
    CFStringRef (*copyDescription)(void *info);
} CFFileDescriptorContext;

CF_EXPORT CFTypeID CFFileDescriptorGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CF_EXPORT CFFileDescriptorRef CFFileDescriptorCreate(CFAllocatorRef allocator, CFFileDescriptorNativeDescriptor fd, Boolean closeOnInvalidate, CFFileDescriptorCallBack callout, const CFFileDescriptorContext *context) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CF_EXPORT CFFileDescriptorNativeDescriptor CFFileDescriptorGetNativeDescriptor(CFFileDescriptorRef f) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CF_EXPORT void CFFileDescriptorGetContext(CFFileDescriptorRef f, CFFileDescriptorContext *context) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CF_EXPORT void CFFileDescriptorEnableCallBacks(CFFileDescriptorRef f, CFOptionFlags callBackTypes) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CF_EXPORT void CFFileDescriptorDisableCallBacks(CFFileDescriptorRef f, CFOptionFlags callBackTypes) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CF_EXPORT void CFFileDescriptorInvalidate(CFFileDescriptorRef f) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CF_EXPORT Boolean CFFileDescriptorIsValid(CFFileDescriptorRef f) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CF_EXPORT CFRunLoopSourceRef CFFileDescriptorCreateRunLoopSource(CFAllocatorRef allocator, CFFileDescriptorRef f, CFIndex order) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */

#if defined(__cplusplus)
}
#endif

#endif /* ! __COREFOUNDATION_CFFILEDESCRIPTOR__ */
