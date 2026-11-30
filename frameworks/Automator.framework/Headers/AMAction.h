/*
 * AMAction.h: the base class of Automator actions (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Automator documentation.
 */
#import <Foundation/Foundation.h>

@interface AMAction : NSObject
{
@private
	NSMutableDictionary *_definition;
	NSMutableDictionary *_argumentsWorkspace;
	BOOL _isStopped;
	id _future;
	id _hostApplication;
	id _reserved;
	id _reserved2;
	id _reserved3;
	id _reserved4;
	void *_retro_AMAction_reserved[6];
}
- (id)initWithDefinition:(NSDictionary *)dict fromArchive:(BOOL)archived;
- (NSMutableDictionary *)definition;
- (id)runWithInput:(id)input fromAction:(AMAction *)anAction error:(NSDictionary **)errorInfo;

/* Life cycle in the workflow. */
- (void)writeToDictionary:(NSMutableDictionary *)dictionary;
- (void)opened;
- (void)activated;
- (void)closed;
- (void)updateParameters;
- (void)parametersUpdated;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (id)initWithContentsOfURL:(NSURL *)fileURL error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)name AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)ignoresInput AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)selectedInputType AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setSelectedInputType:(NSString *)inputType AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)selectedOutputType AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setSelectedOutputType:(NSString *)outputType AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (float)progressValue AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setProgressValue:(float)value AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)runAsynchronouslyWithInput:(id)input AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)willFinishRunning AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)didFinishRunningWithError:(NSDictionary *)errorInfo AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)output AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)stop AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)reset AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isStopped AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
