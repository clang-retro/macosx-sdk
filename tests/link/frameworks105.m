/*
 * frameworks105.m: call the frameworks that Mac OS X 10.5 added
 * (CalendarStore, QuickLook, ScriptingBridge, JavaScriptCore,
 * LatentSemanticMapping and PubSub), and the Core Video keys of 10.5, so
 * that the program links against their stubs. The program changes no
 * calendar and sends no Apple event.
 */
#import <CalendarStore/CalendarStore.h>
#import <QuickLook/QuickLook.h>
#import <ScriptingBridge/ScriptingBridge.h>
#import <JavaScriptCore/JavaScriptCore.h>
#import <LatentSemanticMapping/LatentSemanticMapping.h>
#import <PubSub/PubSub.h>
#import <CoreVideo/CoreVideo.h>

/* Evaluate "1 + 2" with JavaScriptCore and return the result. */
static double evaluate(void)
{
	JSGlobalContextRef ctx = JSGlobalContextCreate(NULL);
	JSStringRef script = JSStringCreateWithUTF8CString("1 + 2");
	JSValueRef exception = NULL;
	JSValueRef value = JSEvaluateScript(ctx, script, NULL, NULL, 1, &exception);
	double result = value != NULL ? JSValueToNumber(ctx, value, &exception) : 0.0;

	JSStringRelease(script);
	JSGarbageCollect(ctx);
	JSGlobalContextRelease(ctx);
	return result;
}

/* Train a map with two categories and return the number of categories. */
static CFIndex train(void)
{
	LSMMapRef map = LSMMapCreate(kCFAllocatorDefault, 0);
	LSMTextRef text = LSMTextCreate(kCFAllocatorDefault, map);
	LSMCategory category = LSMMapAddCategory(map);
	CFIndex count;

	(void)LSMMapAddCategory(map);
	(void)LSMTextAddWords(text, CFSTR("one two three"), NULL, kLSMTextPreserveCase);
	(void)LSMMapAddText(map, text, category);
	(void)LSMMapCompile(map);
	count = LSMMapGetCategoryCount(map);
	CFRelease(text);
	CFRelease(map);
	return count;
}

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	CalCalendarStore *store = [CalCalendarStore defaultCalendarStore];
	NSDate *now = [NSDate date];
	NSPredicate *predicate = [CalCalendarStore eventPredicateWithStartDate:now
	    endDate:[now addTimeInterval:3600] calendars:[store calendars]];
	CGImageRef thumbnail;
	SBApplication *finder;
	PSClient *client;

	(void)[store eventsWithPredicate:predicate];
	(void)[CalEvent event];
	(void)[[CalRecurrenceEnd recurrenceEndWithOccurrenceCount:3] occurrenceCount];
	(void)CalCalendarsChangedNotification;
	(void)CalCalendarStoreErrorDomain;
	(void)CalAlarmActionSound;
	(void)CalDefaultRecurrenceInterval;

	thumbnail = QLThumbnailImageCreate(kCFAllocatorDefault,
	    (CFURLRef)[NSURL fileURLWithPath:@"/tmp/none.pdf"], CGSizeMake(64, 64), NULL);
	if (thumbnail != NULL)
		CGImageRelease(thumbnail);
	(void)QLThumbnailRequestGetTypeID();
	(void)QLPreviewRequestGetTypeID();
	(void)kQLThumbnailOptionIconModeKey;
	(void)kQLPreviewPropertyDisplayNameKey;

	finder = [SBApplication applicationWithBundleIdentifier:@"com.apple.finder"];
	(void)[finder isRunning];
	(void)[SBElementArray class];

	client = [PSClient applicationClient];
	(void)[client feeds];
	(void)PSFeedEntriesChangedNotification;
	(void)PSErrorDomain;


	(void)kCVImageBufferChromaLocationTopFieldKey;
	(void)kCVImageBufferColorPrimariesKey;
	(void)kCVOpenGLTextureCacheChromaSamplingModeKey;

	if (evaluate() != 3.0)
		return 1;
	if (train() != 2)
		return 2;
	[pool release];
	return 0;
}
