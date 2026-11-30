/*
 * DRBurn.h: a burn of a layout of tracks to a device (Objective-C).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#import <Foundation/Foundation.h>
#import <DiscRecording/DRCoreBurn.h>

@class DRDevice;

/* A burn. The layout is a DRTrack, an array of tracks (one session) or
   an array of arrays of tracks (several sessions). */
@interface DRBurn : NSObject {
	void *_retro_DRBurn_reserved[1];
}
+ (DRBurn *)burnForDevice:(DRDevice *)device;
- (id)initWithDevice:(DRDevice *)device;
- (void)writeLayout:(id)layout;
- (NSDictionary *)status;
- (void)abort;
- (NSDictionary *)properties;
- (void)setProperties:(NSDictionary *)properties;
- (DRDevice *)device;
@end

/* Short ways to read and change the properties. */
@interface DRBurn (PropertyConvenienceMethods)
- (float)requestedBurnSpeed;
- (void)setRequestedBurnSpeed:(float)speed;
- (BOOL)appendable;
- (void)setAppendable:(BOOL)appendable;
- (BOOL)verifyDisc;
- (void)setVerifyDisc:(BOOL)verify;
- (NSString *)completionAction;
- (void)setCompletionAction:(NSString *)action;
@end

/* The notification, property keys and values of a burn. */
extern NSString *const DRBurnAppendableKey;
extern NSString *const DRBurnCompletionActionEject;
extern NSString *const DRBurnCompletionActionKey;
extern NSString *const DRBurnCompletionActionMount;
extern NSString *const DRBurnKey;
extern NSString *const DRBurnRequestedSpeedKey;
extern NSString *const DRBurnStatusChangedNotification;
extern NSString *const DRBurnTestingKey;
extern NSString *const DRBurnUnderrunProtectionKey;
extern NSString *const DRBurnVerifyDiscKey;
extern NSString *const DRSynchronousBehaviorKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern NSString *const DRBurnFailureActionEject;
extern NSString *const DRBurnFailureActionKey;
extern NSString *const DRBurnFailureActionNone;
extern NSString *const DRBurnOverwriteDiscKey;
extern NSString *const DRBurnStrategyCDRaw;
extern NSString *const DRBurnStrategyCDSAO;
extern NSString *const DRBurnStrategyCDTAO;
extern NSString *const DRBurnStrategyDVDDAO;
extern NSString *const DRBurnStrategyIsRequiredKey;
extern NSString *const DRBurnStrategyKey;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern NSString *const DRBurnDoubleLayerL0DataZoneBlocksKey;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern NSString *const DRBurnStrategyBDDAO;
#endif
