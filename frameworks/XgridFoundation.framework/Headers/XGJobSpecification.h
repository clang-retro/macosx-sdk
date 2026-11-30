/*
 * XGJobSpecification.h: the keys of a job specification dictionary (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Xgrid Foundation documentation.
 */
#import <Foundation/Foundation.h>

extern NSString * const XGJobSpecificationApplicationIdentifierKey;
extern NSString * const XGJobSpecificationArgumentTypeKey;
extern NSString * const XGJobSpecificationArgumentsKey;
extern NSString * const XGJobSpecificationCommandKey;
extern NSString * const XGJobSpecificationDependsOnJobsKey;
extern NSString * const XGJobSpecificationDependsOnTasksKey;
extern NSString * const XGJobSpecificationEnvironmentKey;
extern NSString * const XGJobSpecificationFileDataKey;
extern NSString * const XGJobSpecificationGridIdentifierKey;
extern NSString * const XGJobSpecificationInputFileMapKey;
extern NSString * const XGJobSpecificationInputFilesKey;
extern NSString * const XGJobSpecificationInputStreamKey;
extern NSString * const XGJobSpecificationIsExecutableKey;
extern NSString * const XGJobSpecificationNameKey;
extern NSString * const XGJobSpecificationNotificationEmailKey;
extern NSString * const XGJobSpecificationPathIdentifierKey;
extern NSString * const XGJobSpecificationSchedulerParametersKey;
extern NSString * const XGJobSpecificationSubmissionIdentifierKey;
extern NSString * const XGJobSpecificationTaskPrototypeIdentifierKey;
extern NSString * const XGJobSpecificationTaskPrototypesKey;
extern NSString * const XGJobSpecificationTaskSpecificationsKey;
extern NSString * const XGJobSpecificationTypeKey;

/* The value of XGJobSpecificationTypeKey for a list of tasks. */
extern NSString * const XGJobSpecificationTypeTaskListValue;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Mac OS X 10.5 and later. */
extern NSString * const XGJobSpecificationARTArgumentsKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const XGJobSpecificationARTConditionsKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const XGJobSpecificationARTDataKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const XGJobSpecificationARTEqualKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const XGJobSpecificationARTMaximumKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const XGJobSpecificationARTMinimumKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const XGJobSpecificationARTSpecificationsKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const XGJobSpecificationSchedulerHintsKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
