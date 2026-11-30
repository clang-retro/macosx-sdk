/*
 * Copyright (c) 2002-2004 Apple Computer, Inc. All Rights Reserved.
 * 
 * @APPLE_LICENSE_HEADER_START@
 * 
 * This file contains Original Code and/or Modifications of Original Code
 * as defined in and that are subject to the Apple Public Source License
 * Version 2.0 (the 'License'). You may not use this file except in
 * compliance with the License. Please obtain a copy of the License at
 * http://www.opensource.apple.com/apsl/ and read it before using this
 * file.
 * 
 * The Original Code and all software distributed under the License are
 * distributed on an 'AS IS' basis, WITHOUT WARRANTY OF ANY KIND, EITHER
 * EXPRESS OR IMPLIED, AND APPLE HEREBY DISCLAIMS ALL SUCH WARRANTIES,
 * INCLUDING WITHOUT LIMITATION, ANY WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE, QUIET ENJOYMENT OR NON-INFRINGEMENT.
 * Please see the License for the specific language governing rights and
 * limitations under the License.
 * 
 * @APPLE_LICENSE_HEADER_END@
 */

/*!
	@header SecIdentity
	The functions provided in SecIdentity implement a convenient way to match private keys with certificates.
*/

#ifndef _SECURITY_SECIDENTITY_H_
#define _SECURITY_SECIDENTITY_H_

#include <Security/SecBase.h>


#if defined(__cplusplus)
extern "C" {
#endif

/*!
	@function SecIdentityGetTypeID
	@abstract Returns the type identifier of SecIdentity instances.
	@result The CFTypeID of SecIdentity instances.
*/
CFTypeID SecIdentityGetTypeID(void);

/*!
	@function SecIdentityCopyCertificate
    @abstract Returns a reference to a certificate for the given identity reference.
    @param identityRef An identity reference.
	@param certificateRef On return, a pointer to the found certificate reference.
    @result A result code.  See "Security Error Codes" (SecBase.h).
*/
OSStatus SecIdentityCopyCertificate(
            SecIdentityRef identityRef, 
            SecCertificateRef *certificateRef);

/*!
	@function SecIdentityGetPrivateKey
    @abstract Returns the private key associated with an identity.
    @param identityRef An identity reference.
	@param privateKeyRef On return, a pointer to the private key for the given identity. The private key must be of class type kSecAppleKeyItemClass.
    @result A result code.  See "Security Error Codes" (SecBase.h).
*/
OSStatus SecIdentityCopyPrivateKey(
            SecIdentityRef identityRef, 
            SecKeyRef *privateKeyRef);

/*
 * clang-retro macosx-sdk changed this file on 2026-11-30: the functions
 * that the SecIdentity.h of Mac OS X 10.5 declares and that are not above
 * were added.
 */
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <Security/cssmtype.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern const CFStringRef kSecIdentityDomainDefault;
extern const CFStringRef kSecIdentityDomainKerberosKDC;

OSStatus SecIdentityCreateWithCertificate(CFTypeRef keychainOrArray,
	SecCertificateRef certificateRef, SecIdentityRef *identityRef);
OSStatus SecIdentityCopyPreference(CFStringRef name, CSSM_KEYUSE keyUsage,
	CFArrayRef validIssuers, SecIdentityRef *identity);
OSStatus SecIdentitySetPreference(SecIdentityRef identity, CFStringRef name,
	CSSM_KEYUSE keyUsage);
OSStatus SecIdentityCopySystemIdentity(CFStringRef domain, SecIdentityRef *idRef,
	CFStringRef *actualDomain);
OSStatus SecIdentitySetSystemIdentity(CFStringRef domain, SecIdentityRef idRef);
#endif

#if defined(__cplusplus)
}
#endif

#endif /* !_SECURITY_SECIDENTITY_H_ */
