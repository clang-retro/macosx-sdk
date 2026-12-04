/*
 * ErrorLib.h: the error code and error text functions of Kerberos.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __ERRORLIB__
#define __ERRORLIB__

#include <CoreServices/CoreServices.h>
#include <errno.h>

#ifdef __cplusplus
extern "C" {
#endif


#pragma options align=mac68k

/* The last error of the Kerberos support functions. */
extern OSStatus gMITLibError;

/* The formats of the error text. */
enum ErrorFormat {
	kErrorLongFormat,
	kErrorShortFormat,
	kErrorManager,
	kErrorShortString,
	kErrorLongString
};
typedef enum ErrorFormat ErrorFormat;

/* The resource type of an error table. */
#define kErrorTableResType 'ErrT'
/* The maximum length of an error text. */
#define kMaxErrorLength 512

/* Returns the last error that a Kerberos support function set. */
extern OSStatus GetMITLibError(void);

/* Sets the last error of the Kerberos support functions. */
extern void SetMITLibError(OSStatus theError);

/* Clears the last error of the Kerberos support functions. */
extern void ClearMITLibError(void);

/* Registers the error table resource in the file that an FSSpec identifies. */
extern OSStatus RegisterErrorTable(const FSSpec *inResFile, SInt16 inResID);

/* Registers the error table resource of a bundle. */
extern OSStatus RegisterErrorTableForBundle(CFStringRef inBundleID, SInt16 inResID);

/* Gets the long format text of an error code. */
extern OSStatus GetErrorLongFormat(OSStatus error, char *message, long messageLength);

/* Gets the short format text of an error code. */
extern OSStatus GetErrorShortFormat(OSStatus error, char *message, long messageLength);

/* Gets the name of the manager that returns an error code. */
extern OSStatus GetErrorManager(OSStatus error, char *message, long messageLength);

/* Gets the short text of an error code. */
extern OSStatus GetErrorShortString(OSStatus error, char *message, long messageLength);

/* Gets the long text of an error code. */
extern OSStatus GetErrorLongString(OSStatus error, char *message, long messageLength);

/* Gets the text of an error code in the format that you specify. */
extern OSStatus GetErrorString(OSStatus error, char *message, long messageLength, ErrorFormat format);

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ERRORLIB__ */
