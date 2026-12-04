/*
 * KerberosPreferences.h: find and create the Kerberos preferences files.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __KERBEROSPREFERENCES__
#define __KERBEROSPREFERENCES__

#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif


/* The preferences files to list. */
enum {
	kpUserPreferences = 1,
	kpSystemPreferences = 2
};

/* The name, the creator and the file type of the preferences file. */
#define kerberosPreferences_FileName "\pKerberos Preferences"
#define kerberosPreferences_Creator 'Krb '
#define kerberosPreferences_FileType 'pref'

/* Writes the default Kerberos preferences to a preferences file. */
extern OSErr KPInitializeWithDefaultKerberosLibraryPreferences(const FSSpec *prefLocation);

/* Gets the FSSpecs of the user or system preferences files. */
extern OSErr KPGetListOfPreferencesFiles(UInt32 userSystemFlags, FSSpecPtr *thePrefFiles, UInt32 *outNumberOfFiles);

/* Releases a list that KPGetListOfPreferencesFiles returned. */
extern void KPFreeListOfPreferencesFiles(FSSpecPtr thePrefFiles);

/* Tells if a preferences file can be read. It returns noErr if it can. */
extern OSErr KPPreferencesFileIsReadable(const FSSpec *inPrefsFile);

/* Tells if a preferences file can be written. It returns noErr if it can. */
extern OSErr KPPreferencesFileIsWritable(const FSSpec *inPrefsFile);

/* Creates an empty preferences file. */
extern OSErr KPCreatePreferencesFile(const FSSpec *inPrefsFile);

#ifdef __cplusplus
}
#endif

#endif /* __KERBEROSPREFERENCES__ */
