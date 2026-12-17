/*
 * apis1014.m: use the Foundation APIs of Mac OS X 10.9 and later that the
 * macOS 11 sysroot declares (NSURLSession). The program loads a file URL
 * with a data task and waits for the completion handler.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Foundation/Foundation.h>
#include <dispatch/dispatch.h>
#include <stdio.h>

/* Load URL with a data task of the shared session; return the byte count or -1. */
static long load(NSURL *url)
{
	__block long count = -1;
	dispatch_semaphore_t done = dispatch_semaphore_create(0);
	NSURLSessionConfiguration *config = [NSURLSessionConfiguration ephemeralSessionConfiguration];
	config.timeoutIntervalForRequest = 10.0;
	NSURLSession *session = [NSURLSession sessionWithConfiguration:config];
	NSURLSessionDataTask *task = [session dataTaskWithURL:url
	    completionHandler:^(NSData *data, NSURLResponse *response, NSError *error) {
		if (error == nil && response != nil)
			count = (long)[data length];
		dispatch_semaphore_signal(done);
	}];
	[task resume];
	dispatch_semaphore_wait(done, DISPATCH_TIME_FOREVER);
	[session finishTasksAndInvalidate];
	return count;
}

/* Load this program's own file and print the result. */
int main(int argc, char **argv)
{
	@autoreleasepool {
		NSString *path = [NSString stringWithUTF8String:argv[0]];
		long n = load([NSURL fileURLWithPath:path]);
		printf("%s: %ld bytes, unknown size is %lld\n", argc > 0 ? argv[0] : "apis1014",
		       n, (long long)NSURLSessionTransferSizeUnknown);
		return n > 0 ? 0 : 1;
	}
}
