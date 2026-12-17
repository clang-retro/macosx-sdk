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
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#if NS_BLOCKS_AVAILABLE
- (void (^)(void))completionBlock;
- (void)setCompletionBlock:(void (^)(void))block;
#endif
- (void)setThreadPriority:(double)threadPriority;
- (double)threadPriority;
- (void)waitUntilFinished;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
/* The quality of service and the name of the operation (10.10). */
- (NSQualityOfService)qualityOfService;
- (void)setQualityOfService:(NSQualityOfService)qos;
- (NSString *)name;
- (void)setName:(NSString *)name;
#endif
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

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060 && NS_BLOCKS_AVAILABLE
/* An operation that runs one or more blocks. */
@interface NSBlockOperation : NSOperation {
@private
	id _retro_block;
	void *_retro_blockReserved;
}
+ (id)blockOperationWithBlock:(void (^)(void))block;
- (void)addExecutionBlock:(void (^)(void))block;
- (NSArray *)executionBlocks;
@end
#endif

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
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (id)currentQueue;
+ (id)mainQueue;
#if NS_BLOCKS_AVAILABLE
- (void)addOperationWithBlock:(void (^)(void))block;
#endif
- (void)addOperations:(NSArray *)operations waitUntilFinished:(BOOL)flag;
- (NSString *)name;
- (NSUInteger)operationCount;
- (void)setName:(NSString *)name;
#endif
@end

#endif
