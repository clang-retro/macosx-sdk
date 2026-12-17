/*
 * NEVPNProtocol.h: the protocol settings of a VPN configuration:
 * IPsec and IKEv2.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network Extension documentation.
 */
#import <NetworkExtension/NEDefines.h>

@class NEProxySettings;

/* The base class of the protocol settings. */
@interface NEVPNProtocol : NSObject <NSCopying, NSSecureCoding>
@property (copy) NSString *serverAddress;
@property (copy) NSString *username;
@property (copy) NSData *passwordReference;
@property (copy) NSData *identityReference;
@property (copy) NSData *identityData;
@property (copy) NSString *identityDataPassword;
@property BOOL disconnectOnSleep;
@property (copy) NEProxySettings *proxySettings;
@end

/* The ways to authenticate to an IPsec server. */
enum {
	NEVPNIKEAuthenticationMethodNone = 0,
	NEVPNIKEAuthenticationMethodCertificate = 1,
	NEVPNIKEAuthenticationMethodSharedSecret = 2
};
typedef NSInteger NEVPNIKEAuthenticationMethod;

/* IPsec (IKEv1) settings. */
@interface NEVPNProtocolIPSec : NEVPNProtocol
@property NEVPNIKEAuthenticationMethod authenticationMethod;
@property BOOL useExtendedAuthentication;
@property (copy) NSData *sharedSecretReference;
@property (copy) NSString *localIdentifier;
@property (copy) NSString *remoteIdentifier;
@end

/* The encryption algorithms of IKEv2. */
enum {
	NEVPNIKEv2EncryptionAlgorithmDES = 1,
	NEVPNIKEv2EncryptionAlgorithm3DES = 2,
	NEVPNIKEv2EncryptionAlgorithmAES128 = 3,
	NEVPNIKEv2EncryptionAlgorithmAES256 = 4,
	NEVPNIKEv2EncryptionAlgorithmAES128GCM = 5,
	NEVPNIKEv2EncryptionAlgorithmAES256GCM = 6
};
typedef NSInteger NEVPNIKEv2EncryptionAlgorithm;

/* The integrity algorithms of IKEv2. */
enum {
	NEVPNIKEv2IntegrityAlgorithmSHA96 = 1,
	NEVPNIKEv2IntegrityAlgorithmSHA160 = 2,
	NEVPNIKEv2IntegrityAlgorithmSHA256 = 3,
	NEVPNIKEv2IntegrityAlgorithmSHA384 = 4,
	NEVPNIKEv2IntegrityAlgorithmSHA512 = 5
};
typedef NSInteger NEVPNIKEv2IntegrityAlgorithm;

/* The rate of dead peer detection. */
enum {
	NEVPNIKEv2DeadPeerDetectionRateNone = 0,
	NEVPNIKEv2DeadPeerDetectionRateLow = 1,
	NEVPNIKEv2DeadPeerDetectionRateMedium = 2,
	NEVPNIKEv2DeadPeerDetectionRateHigh = 3
};
typedef NSInteger NEVPNIKEv2DeadPeerDetectionRate;

/* The Diffie-Hellman groups. */
enum {
	NEVPNIKEv2DiffieHellmanGroupInvalid = 0,
	NEVPNIKEv2DiffieHellmanGroup1 = 1,
	NEVPNIKEv2DiffieHellmanGroup2 = 2,
	NEVPNIKEv2DiffieHellmanGroup5 = 5,
	NEVPNIKEv2DiffieHellmanGroup14 = 14,
	NEVPNIKEv2DiffieHellmanGroup15 = 15,
	NEVPNIKEv2DiffieHellmanGroup16 = 16,
	NEVPNIKEv2DiffieHellmanGroup17 = 17,
	NEVPNIKEv2DiffieHellmanGroup18 = 18,
	NEVPNIKEv2DiffieHellmanGroup19 = 19,
	NEVPNIKEv2DiffieHellmanGroup20 = 20,
	NEVPNIKEv2DiffieHellmanGroup21 = 21
};
typedef NSInteger NEVPNIKEv2DiffieHellmanGroup;

/* The certificate types of IKEv2. */
enum {
	NEVPNIKEv2CertificateTypeRSA = 1,
	NEVPNIKEv2CertificateTypeECDSA256 = 2,
	NEVPNIKEv2CertificateTypeECDSA384 = 3,
	NEVPNIKEv2CertificateTypeECDSA521 = 4,
	NEVPNIKEv2CertificateTypeEd25519 = 5
};
typedef NSInteger NEVPNIKEv2CertificateType;

/* The TLS versions of IKEv2 EAP-TLS. */
enum {
	NEVPNIKEv2TLSVersionDefault = 0,
	NEVPNIKEv2TLSVersion1_0 = 1,
	NEVPNIKEv2TLSVersion1_1 = 2,
	NEVPNIKEv2TLSVersion1_2 = 3
};
typedef NSInteger NEVPNIKEv2TLSVersion;

/* The parameters of an IKEv2 security association. */
@interface NEVPNIKEv2SecurityAssociationParameters : NSObject <NSSecureCoding, NSCopying>
@property NEVPNIKEv2EncryptionAlgorithm encryptionAlgorithm;
@property NEVPNIKEv2IntegrityAlgorithm integrityAlgorithm;
@property NEVPNIKEv2DiffieHellmanGroup diffieHellmanGroup;
@property int32_t lifetimeMinutes;
@end

/* IKEv2 settings. */
@interface NEVPNProtocolIKEv2 : NEVPNProtocolIPSec
@property NEVPNIKEv2DeadPeerDetectionRate deadPeerDetectionRate;
@property (copy) NSString *serverCertificateIssuerCommonName;
@property (copy) NSString *serverCertificateCommonName;
@property NEVPNIKEv2CertificateType certificateType;
@property BOOL useConfigurationAttributeInternalIPSubnet;
@property (readonly) NEVPNIKEv2SecurityAssociationParameters *IKESecurityAssociationParameters;
@property (readonly) NEVPNIKEv2SecurityAssociationParameters *childSecurityAssociationParameters;
@property BOOL disableMOBIKE;
@property BOOL disableRedirect;
@property BOOL enablePFS;
@property BOOL enableRevocationCheck;
@property BOOL strictRevocationCheck;
@property NEVPNIKEv2TLSVersion minimumTLSVersion;
@property NEVPNIKEv2TLSVersion maximumTLSVersion;
@end
