/*
 * afpHLMount.h: the low-level functions that mount AFP volumes and get
 * the mount information of a mounted AFP volume (Mac OS X 10.6 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AppleShare client documentation.
 */
#ifndef __AFPHLMOUNT__
#define __AFPHLMOUNT__

#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The mount information of a volume. The data of the media follow the header. */
struct mountinfo {
	short length;
	int media;
	short flags;
	char media_specific[0];
};
typedef struct mountinfo mountinfo;

/* Mount the AFP URL INFULLURL in the folder INMOUNTDIR. OUTMOUNTPOINT gets the mount point (at most INMAXPATH bytes). Return 0 on success. */
int afp_LLMount(const char *inFullURL, const char *inMountDir, int inMaxPath, char *outMountPoint, int inOptions);

/* Mount the AFP URL INTARGETURL with the user authentication method INUAMNAME and the authenticator data. Return 0 on success. */
int afp_LLMountAuth(const char *inTargetURL, const char *inMountDir, int inMaxPath, char *outMountPoint,
    const char *inAuthDomain, const char *inUserName, const char *inUAMName, void *authenticator,
    int authenticatorlength, int inOptions);

/* Get the URL of the volume mounted at INMOUNTPOINT into OUTMOUNTURL (at most INMAXURL bytes). Return 0 on success. */
int afp_getMountURL(const char *inMountPoint, int inMaxURL, char *outMountURL, int inOptions);

/* Get the size of the mount information of the volume mounted at INMOUNTPOINT. Return 0 on success. */
int afp_getmountinfosize(const char *inMountPoint, int *outSize, int inOptions);

/* Get the mount information of the volume mounted at INMOUNTPOINT. Return 0 on success. */
int afp_getmountinfo(const char *inMountPoint, int inMountInfoMaxSize, mountinfo *outMountInfo, int inOptions);

/* Get the URL that mounts the volume again from the mount information INREMOUNTINFO. Return 0 on success. */
int afp_GetURLFromURLRemountInfo(const mountinfo *inRemountinfo, int inMaxURLlength, char *outComplete_URL, int inOptions);
#endif

#ifdef __cplusplus
}
#endif

#endif /* __AFPHLMOUNT__ */
