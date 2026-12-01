/*
 * NSTask.h: run another program as a child process.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSString, NSArray, NSDictionary;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The reasons why a task ends. */
enum {
	NSTaskTerminationReasonExit = 1,
	NSTaskTerminationReasonUncaughtSignal = 2
};
typedef NSInteger NSTaskTerminationReason;
#endif

/* A child process: its program, its arguments, its environment and its files. */
@interface NSTask : NSObject
- (id)init;
- (void)setLaunchPath:(NSString *)path;
- (void)setArguments:(NSArray *)arguments;
- (void)setEnvironment:(NSDictionary *)dict;
- (void)setCurrentDirectoryPath:(NSString *)path;
- (void)setStandardInput:(id)input;
- (void)setStandardOutput:(id)output;
- (void)setStandardError:(id)error;
- (NSString *)launchPath;
- (NSArray *)arguments;
- (NSDictionary *)environment;
- (NSString *)currentDirectoryPath;
- (id)standardInput;
- (id)standardOutput;
- (id)standardError;
- (void)launch;
- (void)interrupt;
- (void)terminate;
- (BOOL)suspend;
- (BOOL)resume;
- (int)processIdentifier;
- (BOOL)isRunning;
- (int)terminationStatus;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070 && NS_BLOCKS_AVAILABLE
@property (copy) void (^terminationHandler)(NSTask *);
#endif
@end

@interface NSTask (NSTaskConveniences)
+ (NSTask *)launchedTaskWithLaunchPath:(NSString *)path arguments:(NSArray *)arguments;
- (void)waitUntilExit;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (NSTaskTerminationReason)terminationReason;
#endif
@end

FOUNDATION_EXPORT NSString * const NSTaskDidTerminateNotification;

