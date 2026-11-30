/*
 * AutomatorErrors.h: the error domain and the error codes of Automator.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Automator documentation.
 */
#import <Foundation/Foundation.h>

#define AMAutomatorErrorDomain @"com.apple.Automator"
#define AMActionErrorKey @"AMActionErrorKey"

enum {
	AMWorkflowNewerVersionError = -100,
	AMWorkflowPropertyListInvalidError = -101,
	AMWorkflowNewerActionVersionError = -111,
	AMWorkflowOlderActionVersionError = -112,
	AMWorkflowActionsNotLoadedError = -113,
	AMWorkflowNoEnabledActionsError = -114,
	AMUserCanceledError = -128,
	AMNoSuchActionError = -200,
	AMActionNotLoadableError = -201,
	AMActionArchitectureMismatchError = -202,
	AMActionRuntimeMismatchError = -203,
	AMActionLoadError = -204,
	AMActionLinkError = -205,
	AMActionApplicationResourceError = -206,
	AMActionApplicationVersionResourceError = -207,
	AMActionFileResourceError = -208,
	AMActionLicenseResourceError = -209,
	AMActionRequiredActionResourceError = -210,
	AMActionInitializationError = -211,
	AMActionExecutionError = -212,
	AMActionExceptionError = -213,
	AMActionPropertyListInvalidError = -214,
	AMActionInsufficientDataError = -215,
	AMActionIsDeprecatedError = -216
};
