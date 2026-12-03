/*
 * CWGlobals.h: the types, error codes and keys of Core WLAN 1.0
 * (Mac OS X 10.6). In Mac OS X 10.7, CoreWLANTypes.h and
 * CoreWLANConstants.h have them, and this header includes them.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core WLAN documentation.
 */
#ifndef _CORE_WLAN_GLOBALS_H_
#define _CORE_WLAN_GLOBALS_H_

#import <Foundation/Foundation.h>
#import <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

#import <CoreWLAN/CoreWLANTypes.h>
#import <CoreWLAN/CoreWLANConstants.h>

#else

/* The error codes of Core WLAN. The spelling of kCWUknownErr is that
 * of the published interface. */
enum CWErr {
	kCWNoErr                          = 0,
	kCWParamErr                       = -3900,
	kCWNoMemErr                       = -3901,
	kCWUknownErr                      = -3902,
	kCWNotSupportedErr                = -3903,
	kCWFormatErr                      = -3904,
	kCWTimeoutErr                     = -3905,
	kCWUnspecifiedFailureErr          = -3906,
	kCWUnsupportedCapabilitiesErr     = -3907,
	kCWReassociationDeniedErr         = -3908,
	kCWAssociationDeniedErr           = -3909,
	kCWAuthAlgUnsupportedErr          = -3910,
	kCWInvalidAuthSeqNumErr           = -3911,
	kCWChallengeFailureErr            = -3912,
	kCWAPFullErr                      = -3913,
	kCWUnsupportedRateSetErr          = -3914,
	kCWShortSlotUnsupportedErr        = -3915,
	kCWDSSSOFDMUnsupportedErr         = -3916,
	kCWInvalidInfoElementErr          = -3917,
	kCWInvalidGroupCipherErr          = -3918,
	kCWInvalidPairwiseCipherErr       = -3919,
	kCWInvalidAKMPErr                 = -3920,
	kCWUnsupportedRSNVersionErr       = -3921,
	kCWInvalidRSNCapabilitiesErr      = -3922,
	kCWCipherSuiteRejectedErr         = -3923,
	kCWInvalidPMKErr                  = -3924,
	kCWSupplicantTimeoutErr           = -3925,
	kCWHTFeaturesNotSupported         = -3926,
	kCWPCOTransitionTimeNotSupported  = -3927,
	kCWRefNotBoundErr                 = -3928,
	kCWIPCError                       = -3929,
	kCWOpNotPermitted                 = -3930,
	kCWError                          = -3931
};
typedef enum CWErr CWErr;

/* The PHY modes of an interface or a network. */
enum CWPHYMode {
	kCWPHYMode11A = 0,
	kCWPHYMode11B = 1,
	kCWPHYMode11G = 2,
	kCWPHYMode11N = 3
};
typedef enum CWPHYMode CWPHYMode;

/* The operating modes of an interface. */
enum CWOpMode {
	kCWOpModeStation     = 0,
	kCWOpModeIBSS        = 1,
	kCWOpModeMonitorMode = 2,
	kCWOpModeHostAP      = 3
};
typedef enum CWOpMode CWOpMode;

/* The security modes of a network. */
enum CWSecurityMode {
	kCWSecurityModeOpen            = 0,
	kCWSecurityModeWEP             = 1,
	kCWSecurityModeWPA_PSK         = 2,
	kCWSecurityModeWPA2_PSK        = 3,
	kCWSecurityModeWPA_Enterprise  = 4,
	kCWSecurityModeWPA2_Enterprise = 5,
	kCWSecurityModeWPS             = 6,
	kCWSecurityModeDynamicWEP      = 7
};
typedef enum CWSecurityMode CWSecurityMode;

/* The states of an interface. */
enum CWInterfaceState {
	kCWInterfaceStateInactive       = 0,
	kCWInterfaceStateScanning       = 1,
	kCWInterfaceStateAuthenticating = 2,
	kCWInterfaceStateAssociating    = 3,
	kCWInterfaceStateRunning        = 4
};
typedef enum CWInterfaceState CWInterfaceState;

/* The types of scans. */
enum CWScanType {
	kCWScanTypeActive  = 0,
	kCWScanTypePassive = 1,
	kCWScanTypeFast    = 2
};
typedef enum CWScanType CWScanType;

/* The version of Core WLAN. */
#define COREWLAN_VERSION_1_0 1.0

/* The error domain of Core WLAN. */
extern NSString * const kCWErrorDomain;

/* The notifications of an interface. */
extern NSString * const kCWPowerDidChangeNotification;
extern NSString * const kCWSSIDDidChangeNotification;
extern NSString * const kCWBSSIDDidChangeNotification;
extern NSString * const kCWLinkDidChangeNotification;
extern NSString * const kCWModeDidChangeNotification;
extern NSString * const kCWCountryCodeDidChangeNotification;

/* The keys of the parameters of an association. */
extern NSString * const kCWAssocKeyPassphrase;
extern NSString * const kCWAssocKey8021XProfile;

/* The keys of the parameters of an IBSS network. */
extern NSString * const kCWIBSSKeySSID;
extern NSString * const kCWIBSSKeyChannel;
extern NSString * const kCWIBSSKeyPassphrase;

/* The keys of the parameters of a scan. */
extern NSString * const kCWScanKeySSID;
extern NSString * const kCWScanKeyBSSID;
extern NSString * const kCWScanKeyMerge;
extern NSString * const kCWScanKeyScanType;
extern NSString * const kCWScanKeyDwellTime;
extern NSString * const kCWScanKeyRestTime;

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1070 */

#endif /* _CORE_WLAN_GLOBALS_H_ */
