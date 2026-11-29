/*
 * NSOperation.h: operations and operation queues (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

@class NSArray, NSException, NSInvocation, NSSet;

/* The priorities of an operation in its queue. */
enum {
	NSOperationQueuePriorityVeryLow = -8,
	NSOperationQueuePriorityLow = -4,
	NSOperationQueuePriorityNormal = 0,
	NSOperationQueuePriorityHigh = 4,
	NSOperationQueuePriorityVeryHigh = 8
};
typedef NSInteger NSOperationQueuePriority;

/* A unit of work. Subclasses put the work in -main. */
@interface NSOperation : NSObject {
@private
	id _retro_private;
	void *_retro_reserved;
}
- (id)init;
- (void)start;
- (void)main;
- (BOOL)isCancelled;
- (void)cancel;
- (BOOL)isExecuting;
- (BOOL)isFinished;
- (BOOL)isConcurrent;
- (BOOL)isReady;
- (void)addDependency:(NSOperation *)op;
- (void)removeDependency:(NSOperation *)op;
- (NSArray *)dependencies;
- (NSOperationQueuePriority)queuePriority;
- (void)setQueuePriority:(NSOperationQueuePriority)p;
@end

/* An operation that sends an invocation. */
@interface NSInvocationOperation : NSOperation {
@private
	id _retro_inv;
	id _retro_exception;
	void *_retro_reserved2;
}
- (id)initWithTarget:(id)target selector:(SEL)sel object:(id)arg;
- (id)initWithInvocation:(NSInvocation *)inv;
- (NSInvocation *)invocation;
- (id)result;
@end

FOUNDATION_EXPORT NSString * const NSInvocationOperationVoidResultException;
FOUNDATION_EXPORT NSString * const NSInvocationOperationCancelledException;

/* The default maximum of operations that a queue runs at one time. */
enum {
	NSOperationQueueDefaultMaxConcurrentOperationCount = -1
};

/* A queue that runs operations. */
@interface NSOperationQueue : NSObject {
@private
	id _retro_private;
	void *_retro_reserved;
}
- (void)addOperation:(NSOperation *)op;
- (NSArray *)operations;
- (NSInteger)maxConcurrentOperationCount;
- (void)setMaxConcurrentOperationCount:(NSInteger)cnt;
- (void)setSuspended:(BOOL)b;
- (BOOL)isSuspended;
- (void)cancelAllOperations;
- (void)waitUntilAllOperationsAreFinished;
@end

#endif
