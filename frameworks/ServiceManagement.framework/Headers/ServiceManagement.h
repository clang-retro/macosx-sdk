/*
 * ServiceManagement.h: the Service Management framework (Mac OS X 10.6
 * and later). It submits, removes and reads launchd jobs, and installs
 * privileged helper tools.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Service Management documentation.
 */
#ifndef __SERVICEMANAGEMENT__
#define __SERVICEMANAGEMENT__

#include <CoreFoundation/CoreFoundation.h>
#include <Security/Authorization.h>
#include <ServiceManagement/SMErrors.h>
#include <ServiceManagement/SMLoginItem.h>

#if defined(__cplusplus)
extern "C" {
#endif

/* The launchd domains: the system daemons and the agents of the user. */
CF_EXPORT const CFStringRef kSMDomainSystemLaunchd;
CF_EXPORT const CFStringRef kSMDomainUserLaunchd;

/* The authorization rights of SMJobBless and of the system daemons. */
#define kSMRightBlessPrivilegedHelper   "com.apple.ServiceManagement.blesshelper"
#define kSMRightModifySystemDaemons     "com.apple.ServiceManagement.daemons.modify"

/* The Info.plist keys of an application that installs helper tools,
 * and of a helper tool. */
CF_EXPORT const CFStringRef kSMInfoKeyPrivilegedExecutables;
CF_EXPORT const CFStringRef kSMInfoKeyAuthorizedClients;

/* Give the job dictionary of the job JOBLABEL in DOMAIN, or NULL. */
CF_EXPORT CFDictionaryRef SMJobCopyDictionary(CFStringRef domain, CFStringRef jobLabel);

/* Give the job dictionaries of all the jobs in DOMAIN. */
CF_EXPORT CFArrayRef SMCopyAllJobDictionaries(CFStringRef domain);

/* Submit the job JOB to DOMAIN. */
CF_EXPORT Boolean SMJobSubmit(CFStringRef domain, CFDictionaryRef job, AuthorizationRef auth,
                              CFErrorRef *outError);

/* Remove the job JOBLABEL from DOMAIN. If WAIT is true, wait until the
 * job has stopped. */
CF_EXPORT Boolean SMJobRemove(CFStringRef domain, CFStringRef jobLabel, AuthorizationRef auth,
                              Boolean wait, CFErrorRef *outError);

/* Install the helper tool EXECUTABLELABEL from the bundle of the
 * application, and submit it to DOMAIN. */
CF_EXPORT Boolean SMJobBless(CFStringRef domain, CFStringRef executableLabel, AuthorizationRef auth,
                             CFErrorRef *outError);

#if defined(__cplusplus)
}
#endif

#endif /* __SERVICEMANAGEMENT__ */
