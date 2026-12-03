/*
 * CoreWLANTypes.h: the types and error codes of Core WLAN 2.0
 * (Mac OS X 10.7). Before 10.7, CWGlobals.h has them.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core WLAN documentation.
 */
#ifndef _CORE_WLAN_TYPES_H_
#define _CORE_WLAN_TYPES_H_

#import <Foundation/Foundation.h>
#import <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070

#import <CoreWLAN/CWGlobals.h>

#else

/* The error codes of Core WLAN. The second group has the names of
 * Core WLAN 1.0, which are deprecated. */
enum {
	kCWNoErr                                  = 0,
	kCWEAPOLErr                               = 1,
	kCWInvalidParameterErr                    = -3900,
	kCWNoMemoryErr                            = -3901,
	kCWUnknownErr                             = -3902,
	kCWNotSupportedErr                        = -3903,
	kCWInvalidFormatErr                       = -3904,
	kCWTimeoutErr                             = -3905,
	kCWUnspecifiedFailureErr                  = -3906,
	kCWUnsupportedCapabilitiesErr             = -3907,
	kCWReassociationDeniedErr                 = -3908,
	kCWAssociationDeniedErr                   = -3909,
	kCWAuthenticationAlgorithmUnsupportedErr  = -3910,
	kCWInvalidAuthenticationSequenceNumberErr = -3911,
	kCWChallengeFailureErr                    = -3912,
	kCWAPFullErr                              = -3913,
	kCWUnsupportedRateSetErr                  = -3914,
	kCWShortSlotUnsupportedErr                = -3915,
	kCWDSSSOFDMUnsupportedErr                 = -3916,
	kCWInvalidInformationElementErr           = -3917,
	kCWInvalidGroupCipherErr                  = -3918,
	kCWInvalidPairwiseCipherErr               = -3919,
	kCWInvalidAKMPErr                         = -3920,
	kCWUnsupportedRSNVersionErr               = -3921,
	kCWInvalidRSNCapabilitiesErr              = -3922,
	kCWCipherSuiteRejectedErr                 = -3923,
	kCWInvalidPMKErr                          = -3924,
	kCWSupplicantTimeoutErr                   = -3925,
	kCWHTFeaturesNotSupportedErr              = -3926,
	kCWPCOTransitionTimeNotSupportedErr       = -3927,
	kCWReferenceNotBoundErr                   = -3928,
	kCWIPCFailureErr                          = -3929,
	kCWOperationNotPermittedErr               = -3930,
	kCWErr                                    = -3931,

	/* Deprecated names. kCWUknownErr has the published spelling. */
	kCWParamErr                       = -3900,
	kCWNoMemErr                       = -3901,
	kCWUknownErr                      = -3902,
	kCWFormatErr                      = -3904,
	kCWAuthAlgUnsupportedErr          = -3910,
	kCWInvalidAuthSeqNumErr           = -3911,
	kCWInvalidInfoElementErr          = -3917,
	kCWHTFeaturesNotSupported         = -3926,
	kCWPCOTransitionTimeNotSupported  = -3927,
	kCWRefNotBoundErr                 = -3928,
	kCWIPCError                       = -3929,
	kCWOpNotPermitted                 = -3930,
	kCWError                          = -3931
};
typedef NSInteger CWErr;

/* The PHY modes of an interface or a network. The upper-case names
 * are deprecated and have the values of Core WLAN 1.0. */
enum {
	kCWPHYModeNone = 0,
	kCWPHYMode11a  = 1,
	kCWPHYMode11b  = 2,
	kCWPHYMode11g  = 3,
	kCWPHYMode11n  = 4,

	kCWPHYMode11A  = 0,
	kCWPHYMode11B  = 1,
	kCWPHYMode11G  = 2,
	kCWPHYMode11N  = 3
};
typedef NSInteger CWPHYMode;

/* The modes of an interface. */
enum {
	kCWInterfaceModeNone    = 0,
	kCWInterfaceModeStation = 1,
	kCWInterfaceModeIBSS    = 2,
	kCWInterfaceModeHostAP  = 3
};
typedef NSInteger CWInterfaceMode;

/* The security types of a network. */
enum {
	kCWSecurityNone               = 0,
	kCWSecurityWEP                = 1,
	kCWSecurityWPAPersonal        = 2,
	kCWSecurityWPAPersonalMixed   = 3,
	kCWSecurityWPA2Personal       = 4,
	kCWSecurityPersonal           = 5,
	kCWSecurityDynamicWEP         = 6,
	kCWSecurityWPAEnterprise      = 7,
	kCWSecurityWPAEnterpriseMixed = 8,
	kCWSecurityWPA2Enterprise     = 9,
	kCWSecurityEnterprise         = 10,
	kCWSecurityUnknown            = NSIntegerMax
};
typedef NSInteger CWSecurity;

/* The security types of an IBSS network. */
enum {
	kCWIBSSModeSecurityNone   = 0,
	kCWIBSSModeSecurityWEP40  = 1,
	kCWIBSSModeSecurityWEP104 = 2
};
typedef NSInteger CWIBSSModeSecurity;

/* The widths of a channel. */
enum {
	kCWChannelWidthUnknown = 0,
	kCWChannelWidth20MHz   = 1,
	kCWChannelWidth40MHz   = 2
};
typedef NSInteger CWChannelWidth;

/* The bands of a channel. */
enum {
	kCWChannelBandUnknown = 0,
	kCWChannelBand2GHz    = 1,
	kCWChannelBand5GHz    = 2
};
typedef NSInteger CWChannelBand;

/* The flags of a cipher key. */
enum {
	kCWCipherKeyFlagsNone      = 0,
	kCWCipherKeyFlagsUnicast   = (1 << 1),
	kCWCipherKeyFlagsMulticast = (1 << 2),
	kCWCipherKeyFlagsTx        = (1 << 3),
	kCWCipherKeyFlagsRx        = (1 << 4)
};
typedef NSUInteger CWCipherKeyFlags;

/* The operating modes of an interface (deprecated). */
enum {
	kCWOpModeStation     = 0,
	kCWOpModeIBSS        = 1,
	kCWOpModeHostAP      = 2,
	kCWOpModeMonitorMode = 3
};
typedef NSInteger CWOpMode;

/* The security modes of a network (deprecated). */
enum {
	kCWSecurityModeOpen            = 0,
	kCWSecurityModeWEP             = 1,
	kCWSecurityModeWPA_PSK         = 2,
	kCWSecurityModeWPA2_PSK        = 3,
	kCWSecurityModeDynamicWEP      = 4,
	kCWSecurityModeWPA_Enterprise  = 5,
	kCWSecurityModeWPA2_Enterprise = 6,
	kCWSecurityModeWPS             = 7
};
typedef NSInteger CWSecurityMode;

/* The states of an interface (deprecated). */
enum {
	kCWInterfaceStateInactive       = 0,
	kCWInterfaceStateScanning       = 1,
	kCWInterfaceStateAuthenticating = 2,
	kCWInterfaceStateAssociating    = 3,
	kCWInterfaceStateRunning        = 4
};
typedef NSInteger CWInterfaceState;

/* The types of scans (deprecated). */
enum {
	kCWScanTypeActive  = 0,
	kCWScanTypePassive = 1,
	kCWScanTypeFast    = 2
};
typedef NSInteger CWScanType;

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED < 1070 */

#endif /* _CORE_WLAN_TYPES_H_ */
