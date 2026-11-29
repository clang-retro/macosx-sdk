/*
 * Processes.h: the Process Manager (part of HIServices).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Process Manager documentation.
 */
#ifndef __PROCESSES__
#define __PROCESSES__

#include <CarbonCore/MacTypes.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The number that the Process Manager gives a process. */
struct ProcessSerialNumber {
	UInt32 highLongOfPSN;
	UInt32 lowLongOfPSN;
};
typedef struct ProcessSerialNumber ProcessSerialNumber;
typedef ProcessSerialNumber *ProcessSerialNumberPtr;

/* Special values of lowLongOfPSN, with a highLongOfPSN of 0. */
enum {
	kNoProcess = 0,
	kSystemProcess = 1,
	kCurrentProcess = 2
};

/* The values of TransformProcessType. */
typedef UInt32 ProcessApplicationTransformState;
enum {
	kProcessTransformToForegroundApplication = 1
};

extern OSErr GetCurrentProcess(ProcessSerialNumber *PSN);
extern OSErr GetFrontProcess(ProcessSerialNumber *PSN);
extern OSErr GetNextProcess(ProcessSerialNumber *PSN);
extern OSErr SetFrontProcess(const ProcessSerialNumber *PSN);
extern OSErr SameProcess(const ProcessSerialNumber *PSN1, const ProcessSerialNumber *PSN2, Boolean *result);
extern OSErr WakeUpProcess(const ProcessSerialNumber *PSN);
extern OSStatus GetProcessPID(const ProcessSerialNumber *psn, int *pid);
extern OSStatus GetProcessForPID(int pid, ProcessSerialNumber *psn);
extern OSStatus TransformProcessType(const ProcessSerialNumber *psn,
				     ProcessApplicationTransformState transformState) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
