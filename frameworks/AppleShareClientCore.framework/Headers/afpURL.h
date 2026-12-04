/*
 * afpURL.h: make, parse and mount AFP URLs (afp://...).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AppleShare Client documentation.
 */
#ifndef __AFPURL__
#define __AFPURL__

#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Makes an AFP URL from its parts. Release the result with DisposeAFPURL. */
extern char *NewAFPURL(StringPtr protocolName, StringPtr serverNameOrHost, StringPtr zoneNameOrNULL, StringPtr uamName, StringPtr userName, StringPtr password, StringPtr volume, StringPtr path);

/* Releases a URL that NewAFPURL made. */
extern void DisposeAFPURL(char *url);

/* Returns true if URL is an AFP URL. */
extern Boolean IsAFPURL(const char *url);

/* Gets the parts of the AFP URL URL. A part is not stored when its pointer is NULL. */
extern OSStatus ParseAFPURL(const char *url, StringPtr protocolName, StringPtr serverNameOrHost, StringPtr zoneNameOr, StringPtr uamName, StringPtr userName, StringPtr password, StringPtr volume, StringPtr path);

/* Mounts the volume of the AFP URL INURL on the mount point INMOUNTPOINT. */
extern OSStatus AFPMountURL(const char *inURL, const char *inMountPoint, UInt32 inMountFlags, UInt32 inAltFlags);

#ifdef __cplusplus
}
#endif

#endif /* __AFPURL__ */
