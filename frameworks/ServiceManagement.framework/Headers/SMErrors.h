/*
 * SMErrors.h: the error domains and codes of the Service Management
 * framework (Mac OS X 10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Service Management documentation.
 */
#ifndef __SMERRORS_H__
#define __SMERRORS_H__

#include <CoreFoundation/CoreFoundation.h>

#if defined(__cplusplus)
extern "C" {
#endif

/* The error domains: inter-process communication, the framework, and
 * launchd. */
CF_EXPORT const CFStringRef kSMErrorDomainIPC;
CF_EXPORT const CFStringRef kSMErrorDomainFramework;
CF_EXPORT const CFStringRef kSMErrorDomainLaunchd;

/* The error codes of the domain kSMErrorDomainFramework. */
enum {
    kSMErrorInternalFailure = 2,
    kSMErrorInvalidSignature,
    kSMErrorAuthorizationFailure,
    kSMErrorToolNotValid,
    kSMErrorJobNotFound,
    kSMErrorServiceUnavailable,
    kSMErrorJobPlistNotFound,
    kSMErrorJobMustBeEnabled
};

#if defined(__cplusplus)
}
#endif

#endif /* __SMERRORS_H__ */
