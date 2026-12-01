/*
 * foundation105.m: use the Foundation APIs that came with Mac OS X 10.5
 * (fast enumeration, the CoreGraphics conversions, the Cocoa error codes
 * and the new NSString methods), so that the program links against the
 * stubs of Foundation and libobjc.
 */
#import <Foundation/Foundation.h>

/* Return the number of objects in ARRAY, counted with a "for ... in" loop. */
static NSUInteger count_objects(NSArray *array)
{
	NSUInteger n = 0;
	id object;

	for (object in array)
		n++;
	return n;
}

/* Return 0 when the 10.5 APIs give the expected results. */
int main(int argc, char **argv)
{
	NSAutoreleasePool *pool;
	NSString *s;
	NSRect r;
	NSPointerFunctions *functions;

	(void)argv;
	if (argc < 100)
		return 0;
	pool = [[NSAutoreleasePool alloc] init];
	s = [@"a-b" stringByReplacingOccurrencesOfString:@"-" withString:@"+"];
	if (count_objects([s componentsSeparatedByString:@"+"]) != 2)
		return 1;
	r = NSRectFromCGRect(CGRectMake(0, 0, 1, 1));
	if (!NSEqualRects(r, NSMakeRect(0, 0, 1, 1)))
		return 2;
	functions = [NSPointerFunctions pointerFunctionsWithOptions:NSPointerFunctionsStrongMemory];
	functions.usesStrongWriteBarrier = YES;
	if ([[NSNumber numberWithInteger:NSFileNoSuchFileError] integerValue] != 4)
		return 3;
	if ([s compare:@"A+B" options:NSCaseInsensitiveSearch | NSWidthInsensitiveSearch
	    range:NSMakeRange(0, [s length]) locale:nil] != NSOrderedSame)
		return 4;
	[pool release];
	return 0;
}
