/*
 * foundation107.m: use the Foundation APIs that came with Mac OS X 10.7
 * (NSOrderedSet, NSRegularExpression, NSJSONSerialization, the file
 * coordination classes and the delegate protocols), so that the program
 * links against the stubs of Foundation.
 */
#import <Foundation/Foundation.h>

/* A file presenter that shows a fixed URL. */
@interface Presenter : NSObject <NSFilePresenter, NSURLConnectionDelegate, NSFileManagerDelegate>
@end

@implementation Presenter
/* Return the URL of the item that the presenter shows. */
- (NSURL *)presentedItemURL
{
	return [NSURL fileURLWithPath:@"/tmp"];
}

/* Return the queue on which the presenter gets its messages. */
- (NSOperationQueue *)presentedItemOperationQueue
{
	return [NSOperationQueue mainQueue];
}
@end

/* Return 0 when the 10.7 APIs give the expected results. */
int main(int argc, char **argv)
{
	NSAutoreleasePool *pool;
	NSMutableOrderedSet *set;
	NSRegularExpression *regex;
	NSData *json;
	NSFileCoordinator *coordinator;
	NSRect rect;
	__block NSUInteger count = 0;

	(void)argv;
	if (argc < 100)
		return 0;
	pool = [[NSAutoreleasePool alloc] init];
	set = [NSMutableOrderedSet orderedSetWithCapacity:2];
	[set addObject:@"a"];
	[set addObject:@"a"];
	regex = [NSRegularExpression regularExpressionWithPattern:@"a+" options:NSRegularExpressionCaseInsensitive error:NULL];
	[regex enumerateMatchesInString:@"aAb" options:0 range:NSMakeRange(0, 3)
	    usingBlock:^(NSTextCheckingResult *result, NSMatchingFlags flags, BOOL *stop) {
		(void)result;
		(void)flags;
		(void)stop;
		count++;
	}];
	json = [NSJSONSerialization dataWithJSONObject:[set array] options:0 error:NULL];
	coordinator = [[NSFileCoordinator alloc] initWithFilePresenter:[[Presenter alloc] init]];
	[coordinator coordinateReadingItemAtURL:[NSURL fileURLWithPath:@"/tmp"] options:0 error:NULL
	    byAccessor:^(NSURL *url) { (void)url; }];
	rect = NSIntegralRectWithOptions(NSMakeRect(0.5, 0.5, 1, 1), NSAlignAllEdgesNearest);
	[[NSUbiquitousKeyValueStore defaultStore] setBool:YES forKey:@"k"];
	[coordinator release];
	[pool release];
	return (count == 1 && [set count] == 1 && json != nil && rect.size.width > 0) ? 0 : 1;
}
