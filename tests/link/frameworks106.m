/*
 * frameworks106.m: use the interfaces of 10.6 and 10.7 of QuartzCore,
 * Quick Look, Core Audio, AudioUnit, Core Data, OSA Kit, Input Method
 * Kit and PreferencePanes, so that the program links against their
 * stubs.
 */
#import <QuartzCore/QuartzCore.h>
#import <QuickLook/QuickLook.h>
#import <CoreAudio/CoreAudio.h>
#import <AudioUnit/AudioUnit.h>
#import <CoreData/CoreData.h>
#import <OSAKit/OSAKit.h>
#import <InputMethodKit/InputMethodKit.h>
#import <PreferencePanes/PreferencePanes.h>
#import <SyncServices/SyncServices.h>
#import <CalendarStore/CalendarStore.h>
#import <InstantMessage/InstantMessage.h>
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1090
/* Mac OS X 10.9 does not have ServerNotification. */
#import <ServerNotification/ServerNotification.h>
#endif
#import <QTKit/QTKit.h>
#import <IOBluetooth/IOBluetooth.h>

/* Use the new classes and functions and read the new constants. */
int main(void)
{
	AudioComponentDescription desc = { 0, 0, 0, 0, 0 };
	NSString *names[] = {
		kCAFillRuleEvenOdd, kCAGradientLayerAxial, kCAEmitterLayerPoint, kCAValueFunctionRotateZ,
		kCAMediaTimingFunctionDefault, kCATransactionCompletionBlock, kCAFilterTrilinear,
		NSInferMappingModelAutomaticallyOption, OSAScriptErrorMessageKey,
		IMKCandidatesSendServerKeyEventFirst
	};

	(void)names;
	(void)[CAShapeLayer layer];
	(void)[CAReplicatorLayer layer];
	(void)[CATransformLayer layer];
	(void)[CAEmitterLayer layer];
	(void)[CAEmitterCell emitterCell];
	(void)[CAValueFunction functionWithName:kCAValueFunctionScale];
	(void)[NSExpressionDescription class];
	(void)[OSALanguageInstance class];
	(void)QLThumbnailCreate(NULL, NULL, CGSizeMake(64, 64), NULL);
	(void)kQLThumbnailPropertyExtensionKey;
	(void)AudioComponentCount(&desc);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	{
		NSString *names107[] = {
			kCAAnimationCubic, CIDetectorTypeFace, kCIActiveKeys,
			NSPersistentStoreUbiquitousContentNameKey, NSPrefPaneHelpMenuTitleKey
		};

		(void)names107;
		(void)[CIDetector class];
		(void)[CIFaceFeature class];
		(void)[NSIncrementalStore class];
		(void)[NSMergePolicy class];
		(void)[NSSaveChangesRequest class];
		(void)AudioUnitProcess(NULL, NULL, NULL, 0, NULL);
		(void)AudioComponentRegister(&desc, NULL, 0, NULL);
	}
#endif
	{
		/* The Sync Services, Calendar Store and AppKit names of 10.6. */
		NSString *names106[] = {
			ISyncChangePropertyValueIsDefaultKey,
			ISyncInvalidSchemaException,
			ISyncInvalidArgumentsException,
			CalCalendarTypeExchange,
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1070
			NSAccessibilityHorizontialUnitsAttribute,
#endif
		};

		(void)names106;
		(void)[IMAVControlBar sharedInstance];
		(void)[IMAVButton class];
		(void)[IMAVSlider class];
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1090
		(void)[NSServerNotificationCenter defaultCenter];
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 101200
		/* From 10.12, the QTKit headers declare only QTMovieModernizer. */
		(void)[QTCaptureDecompressedAudioOutput class];
#endif
		(void)[IOBluetoothDevicePair class];
	}
	return 0;
}
