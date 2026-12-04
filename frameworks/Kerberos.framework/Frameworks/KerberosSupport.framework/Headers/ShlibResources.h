/*
 * ShlibResources.h: use the resource file of a shared library.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __SHLIBRESOURCES__
#define __SHLIBRESOURCES__

#include <CoreServices/CoreServices.h>
#include <CoreFoundation/CFBundle.h>
#include <KerberosSupport/FileTracker.h>

#ifdef __cplusplus
extern "C" {
#endif


/* The resource state of a shared library. */
struct ShlibContext {
	ShlibFileRef libraryFile;
	SInt16 saveResFile;
	SInt16 shlibResFile;
	Boolean usingShlibResFile;
	OSErr resError;
	Boolean isBundle;
	CFBundleRef bundle;
};
typedef struct ShlibContext ShlibContext;

/* The resource state of the library that includes this header. */
extern ShlibContext gShlibContext;

/* Makes the resource file of the library the current resource file. */
extern short Shlib_ResFileBegin(ShlibContext *ioContext);

/* Restores the resource file that was current before Shlib_ResFileBegin. */
extern short Shlib_ResFileEnd(ShlibContext *ioContext);

/* Tells if the resource file of the library is the current resource file. */
extern Boolean Shlib_UsingResFile(ShlibContext *ioContext);

/* Opens the resources of the library for a context. */
extern OSErr Shlib_InitializeResources(ShlibContext *ioContext, CFBundleRef inBundle);

/* Closes the resources of the library for a context. */
extern void Shlib_TerminateResources(ShlibContext *ioContext);

/* Call the functions above with gShlibContext. */
#define Shlib_InitializeResources_(bundle) Shlib_InitializeResources(&gShlibContext, (bundle))
#define Shlib_TerminateResources_() Shlib_TerminateResources(&gShlibContext)
#define Shlib_ResFileBegin_() Shlib_ResFileBegin(&gShlibContext)
#define Shlib_ResFileEnd_() Shlib_ResFileEnd(&gShlibContext)
#define Shlib_UsingResFile_() Shlib_UsingResFile(&gShlibContext)
#define Shlib_ResError_() (gShlibContext.resError)

#ifdef __cplusplus
}
#endif

#endif /* __SHLIBRESOURCES__ */
