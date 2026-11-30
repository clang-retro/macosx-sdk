/*
 * XGResource.h: the controller, grids and jobs of Xgrid (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Xgrid Foundation documentation.
 */
#import <Foundation/Foundation.h>

@class XGActionMonitor;
@class XGConnection;
@class XGController;
@class XGFile;
@class XGGrid;
@class XGJob;

/* The states of a resource. */
typedef enum {
	XGResourceStateUninitialized = 0,
	XGResourceStateUnavailable,
	XGResourceStateConnecting,
	XGResourceStateUnauthorized,
	XGResourceStateAvailable,
	XGResourceStateOffline,
	XGResourceStateWorking,
	XGResourceStatePending,
	XGResourceStateStarting,
	XGResourceStateStaging,
	XGResourceStateRunning,
	XGResourceStateSuspended,
	XGResourceStatePaused,
	XGResourceStateCanceled,
	XGResourceStateFailed,
	XGResourceStateFinished
} XGResourceState;

/* The base class of the controller, grids and jobs. */
@interface XGResource : NSObject
{
@private
	id _resourceInternal;
}
- (XGController *)controller;
- (NSString *)identifier;
- (XGResourceState)state;
- (NSString *)name;
- (BOOL)isUpdating;
- (BOOL)isUpdated;
- (XGActionMonitor *)performDeleteAction;
@end

/* The keys of the controller for key-value observing. */
extern NSString * const XGControllerKeyGrids;
extern NSString * const XGControllerKeyJobs;
extern NSString * const XGControllerKeyAgents;
extern NSString * const XGControllerKeyActiveCPUPower;
extern NSString * const XGControllerKeyActiveProcessorCount;
extern NSString * const XGControllerKeyTotalCPUPower;
extern NSString * const XGControllerKeyTotalProcessorCount;

/* Posted before a controller is deallocated. */
extern NSString * const XGControllerWillDeallocNotification;

@interface XGController : XGResource
{
@private
	id _controllerInternal;
}
- (id)initWithConnection:(XGConnection *)connection;
- (NSArray *)grids;
- (XGGrid *)gridForIdentifier:(NSString *)gridIdentifier;
- (XGGrid *)defaultGrid;
- (XGActionMonitor *)performSubmitJobActionWithJobSpecification:(NSDictionary *)jobSpecification gridIdentifier:(NSString *)gridIdentifier;
@end

@interface XGGrid : XGResource
{
@private
	id _gridInternal;
}
- (NSArray *)jobs;
- (XGJob *)jobForIdentifier:(NSString *)jobIdentifier;
- (BOOL)isDefault;
@end

@interface XGJob : XGResource
{
@private
	id _jobInternal;
}
- (XGGrid *)grid;
- (NSString *)applicationIdentifier;
- (id)applicationInfo;
- (NSDate *)dateSubmitted;
- (NSDate *)dateStarted;
- (NSDate *)dateStopped;
- (double)percentDone;
- (int)taskCount;
- (int)completedTaskCount;
- (float)activeCPUPower;
- (XGActionMonitor *)performStopAction;
- (XGActionMonitor *)performSuspendAction;
- (XGActionMonitor *)performResumeAction;
- (XGActionMonitor *)performRestartAction;
- (XGActionMonitor *)performGetOutputStreamsActionForTask:(NSString *)taskIdentifier;
- (XGActionMonitor *)performGetOutputFilesActionForTask:(NSString *)taskIdentifier;
@end
