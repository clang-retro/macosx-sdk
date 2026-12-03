/*
 * NSProcessInfo.h: facts about the process that runs the program.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSDate.h>

@class NSArray, NSString, NSDictionary;

/* The values of -operatingSystem. */
enum {
	NSWindowsNTOperatingSystem = 1,
	NSWindows95OperatingSystem,
	NSSolarisOperatingSystem,
	NSHPUXOperatingSystem,
	NSMACHOperatingSystem,
	NSSunOSOperatingSystem,
	NSOSF1OperatingSystem
};

/* The one object that tells about the process (+processInfo). */
@interface NSProcessInfo : NSObject {
@private
	NSDictionary *environment;
	NSArray *arguments;
	NSString *hostName;
	NSString *name;
	void *reserved;
}
+ (NSProcessInfo *)processInfo;
- (NSDictionary *)environment;
- (NSArray *)arguments;
- (NSString *)hostName;
- (NSString *)processName;
- (int)processIdentifier;
- (void)setProcessName:(NSString *)newName;
- (NSString *)globallyUniqueString;
- (unsigned int)operatingSystem;
- (NSString *)operatingSystemName;
- (NSString *)operatingSystemVersionString AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (unsigned long long)physicalMemory AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (unsigned int)processorCount AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (unsigned int)activeProcessorCount AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (void)disableSuddenTermination;
- (void)enableSuddenTermination;
- (NSTimeInterval)systemUptime;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (void)disableAutomaticTermination:(NSString *)reason;
- (void)enableAutomaticTermination:(NSString *)reason;
- (void)setAutomaticTerminationSupportEnabled:(BOOL)flag;
- (BOOL)automaticTerminationSupportEnabled;
#endif
@end
