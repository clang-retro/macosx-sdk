/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/SecurityHI/SecCertificateSupport*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __SECCERTIFICATESUPPORT__
#define __SECCERTIFICATESUPPORT__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/CarbonEventsCore.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <Security/Security.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern OSStatus SecChooseIdentity(CFStringRef displayInfo, CFArrayRef identities, SecIdentityRef *identity) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SecChooseIdentityAsSheet(WindowRef parentWindow, EventTargetRef inTarget, CFStringRef displayInfo, CFArrayRef identities) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SecDisplayCertificate(SecCertificateRef certificate, CFArrayRef keychainList) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SecDisplayCertificateGroup(const CSSM_CERTGROUP *certificates, CFArrayRef keychainList) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SecEditTrust(CFStringRef displayInfo, SecTrustRef trust) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SecEditTrustAsSheet(WindowRef parentWindow, EventTargetRef inTarget, CFStringRef displayInfo, SecTrustRef trust) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __SECCERTIFICATESUPPORT__ */
