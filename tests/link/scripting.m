/*
 * scripting.m: compile an AppleScript with OSA Kit and make an Automator
 * action, so that the program links against the stubs of OSAKit,
 * Automator, InstantMessage, XgridFoundation and SyncServices (Mac OS X
 * 10.4 and later). Mac OS X 10.8 does not have XgridFoundation. The
 * program runs no script.
 */
#import <OSAKit/OSAKit.h>
#import <Automator/Automator.h>
#import <InstantMessage/InstantMessage.h>
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1080
#import <XgridFoundation/XgridFoundation.h>
#endif
#import <SyncServices/SyncServices.h>

/* An action that gives its input back. */
@interface TestAction : AMBundleAction
@end

@implementation TestAction
/* Return the input. */
- (id)runWithInput:(id)input fromAction:(AMAction *)anAction error:(NSDictionary **)errorInfo
{
	return input;
}
@end

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	OSAScript *script = [[OSAScript alloc] initWithSource:@"return 1" language:[OSALanguage defaultLanguage]];
	NSDictionary *error = nil;
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1080
	XGConnection *connection = [[XGConnection alloc] initWithHostname:@"localhost" portnumber:0];
#endif
	IMService *service = [IMService serviceWithName:@"AIM"];
	ISyncManager *manager = [ISyncManager sharedManager];

	(void)[script compileAndReturnError:&error];
	(void)[TestAction class];
	(void)[OSAScriptController class];
	(void)OSAScriptErrorMessage;
	(void)[service status];
	(void)[IMService myStatus];
	(void)IMPersonStatusChangedNotification;
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1080
	(void)[connection state];
	(void)[XGController class];
	(void)XGJobSpecificationCommandKey;
#endif
	(void)[manager isEnabled];
	(void)[ISyncChange changeWithType:ISyncChangeTypeDelete recordIdentifier:@"x" changes:nil];
	(void)ISyncRecordEntityNameKey;
	(void)[[manager clientWithIdentifier:@"x"] displayName];
	(void)[ISyncFilter filterMatchingAllFilters:[NSArray array]];
	(void)ISyncSessionRunLoopMode;
	(void)ISyncChangePropertyValueKey;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	(void)[AMWorkflow class];
	(void)[[IMAVManager sharedAVManager] state];
	(void)[ISyncSessionDriver sessionDriverWithDataSource:nil];
	(void)[ISyncRecordReference class];
	(void)ISyncErrorDomain;
	(void)ISyncSessionDriverChangeAccepted;
	(void)ISyncSessionClientAlreadySyncingError;
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1080
	[connection release];
#endif
	[script release];
	[pool release];
	return 0;
}
