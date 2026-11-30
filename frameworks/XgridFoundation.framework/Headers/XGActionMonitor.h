/*
 * XGActionMonitor.h: the object that follows the result of an action on a resource (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Xgrid Foundation documentation.
 */
#import <Foundation/Foundation.h>

/* The keys of the results of the output actions. */
extern NSString * const XGActionMonitorResultsOutputStreamsKey;
extern NSString * const XGActionMonitorResultsOutputFilesKey;

/* The outcomes of an action. */
typedef enum {
	XGActionMonitorOutcomeNone = 0,
	XGActionMonitorOutcomeSuccess,
	XGActionMonitorOutcomeFailure
} XGActionMonitorOutcome;

@interface XGActionMonitor : NSObject
{
@private
	id _actionMonitorInternal;
}
- (NSString *)action;
- (XGActionMonitorOutcome)outcome;
- (NSError *)error;
- (NSDictionary *)results;
@end
