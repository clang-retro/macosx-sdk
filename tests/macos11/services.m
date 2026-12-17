/*
 * services.m: use the clean-room headers of MetalKit, LocalAuthentication,
 * UserNotifications, GameController, Core ML and Core Bluetooth of the
 * macOS 11 sysroot. The program makes one object of each framework and
 * prints a short report.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <MetalKit/MetalKit.h>
#import <LocalAuthentication/LocalAuthentication.h>
#import <UserNotifications/UserNotifications.h>
#import <GameController/GameController.h>
#import <CoreML/CoreML.h>
#import <CoreBluetooth/CoreBluetooth.h>
#include <stdio.h>

/* The delegate of the central manager. It prints the state. */
@interface Watcher : NSObject <CBCentralManagerDelegate, MTKViewDelegate>
@end

@implementation Watcher
/* Print the new state of the Bluetooth controller. */
- (void)centralManagerDidUpdateState:(CBCentralManager *)central
{
	printf("bluetooth state %ld\n", (long)central.state);
}
/* Accept a new drawable size. */
- (void)mtkView:(MTKView *)view drawableSizeWillChange:(CGSize)size
{
	(void)view;
	(void)size;
}
/* Clear the view to its clear color. */
- (void)drawInMTKView:(MTKView *)view
{
	(void)view.currentRenderPassDescriptor;
}
@end

/* Make a notification request that fires after one minute. */
static UNNotificationRequest *make_request(void)
{
	UNMutableNotificationContent *content = [UNMutableNotificationContent new];
	content.title = @"clang-retro";
	content.body = @"Hello from the macOS 11 sysroot.";
	content.sound = [UNNotificationSound defaultSound];
	UNTimeIntervalNotificationTrigger *trigger =
	    [UNTimeIntervalNotificationTrigger triggerWithTimeInterval:60 repeats:NO];
	return [UNNotificationRequest requestWithIdentifier:@"hello" content:content trigger:trigger];
}

/* Make a two-element multi-array and a feature provider for it. */
static int check_coreml(void)
{
	NSError *error = nil;
	MLMultiArray *array = [[MLMultiArray alloc] initWithShape:@[ @2 ]
	    dataType:MLMultiArrayDataTypeDouble error:&error];
	array[0] = @1.5;
	MLFeatureValue *value = [MLFeatureValue featureValueWithMultiArray:array];
	MLDictionaryFeatureProvider *input = [[MLDictionaryFeatureProvider alloc]
	    initWithDictionary:@{ @"x" : value } error:&error];
	return [input featureValueForName:@"x"].type == MLFeatureTypeMultiArray ? 0 : 1;
}

int main(void)
{
	@autoreleasepool {
		LAContext *context = [LAContext new];
		NSError *error = nil;
		BOOL bio = [context canEvaluatePolicy:LAPolicyDeviceOwnerAuthenticationWithBiometrics
		    error:&error];
		printf("biometrics %d\n", bio);

		printf("controllers %lu\n", (unsigned long)[GCController controllers].count);
		[[NSNotificationCenter defaultCenter] addObserverForName:GCControllerDidConnectNotification
		    object:nil queue:nil usingBlock:^(NSNotification *note) {
			GCController *pad = note.object;
			pad.extendedGamepad.buttonA.pressedChangedHandler =
			    ^(GCControllerButtonInput *button, float v, BOOL pressed) {
				(void)button;
				printf("A %d %.2f\n", pressed, v);
			};
		}];

		UNNotificationRequest *request = make_request();
		printf("request %s\n", request.identifier.UTF8String);

		Watcher *watcher = [Watcher new];
		CBCentralManager *central = [[CBCentralManager alloc] initWithDelegate:watcher
		    queue:nil];
		(void)central;
		CBUUID *battery = [CBUUID UUIDWithString:@"180F"];
		printf("uuid %s\n", battery.UUIDString.UTF8String);

		id <MTLDevice> device = MTLCreateSystemDefaultDevice();
		MTKView *view = [[MTKView alloc] initWithFrame:CGRectMake(0, 0, 64, 64) device:device];
		view.delegate = watcher;
		view.colorPixelFormat = MTLPixelFormatBGRA8Unorm;
		MTKTextureLoader *loader = [[MTKTextureLoader alloc] initWithDevice:device];
		(void)loader;
		(void)MTKTextureLoaderOptionSRGB;

		return check_coreml();
	}
}
