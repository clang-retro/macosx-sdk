/*
 * foundation106.m: use the Foundation APIs that came with Mac OS X 10.6
 * (blocks, NSCache, the resource keys of NSURL and the delegate
 * protocols), so that the program links against the stubs of Foundation.
 */
#import <Foundation/Foundation.h>

/* A delegate of a cache that does nothing. */
@interface Delegate : NSObject <NSCacheDelegate, NSXMLParserDelegate>
@end

@implementation Delegate
/* Accept the eviction of OBJ from CACHE. */
- (void)cache:(NSCache *)cache willEvictObject:(id)obj
{
	(void)cache;
	(void)obj;
}
@end

/* Return 0 when the 10.6 APIs give the expected results. */
int main(int argc, char **argv)
{
	NSAutoreleasePool *pool;
	NSArray *array;
	NSCache *cache;
	NSURL *url;
	id value = nil;
	__block NSUInteger sum = 0;

	(void)argv;
	if (argc < 100)
		return 0;
	pool = [[NSAutoreleasePool alloc] init];
	array = [NSArray arrayWithObjects:@"b", @"a", nil];
	[array enumerateObjectsUsingBlock:^(id obj, NSUInteger idx, BOOL *stop) {
		(void)obj;
		(void)stop;
		sum += idx;
	}];
	array = [array sortedArrayUsingComparator:^NSComparisonResult(id a, id b) {
		return [a compare:b];
	}];
	cache = [[NSCache alloc] init];
	[cache setDelegate:[[Delegate alloc] init]];
	[cache setObject:array forKey:@"k" cost:1];
	url = [NSURL fileURLWithPath:@"/tmp"];
	[url getResourceValue:&value forKey:NSURLIsDirectoryKey error:NULL];
	[[NSOperationQueue mainQueue] addOperationWithBlock:^{ sum++; }];
	[cache release];
	[pool release];
	return sum == 1 ? 0 : 1;
}
