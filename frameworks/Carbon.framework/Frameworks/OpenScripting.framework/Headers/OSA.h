/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OpenScripting/OSA*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __OSA__
#define __OSA__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<AE/AE.h>)
#include <AE/AE.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/AEInteraction.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


enum {
    kOSAComponentType = 'osa ',
    kOSAGenericScriptingComponentSubtype = 'scpt',
    kOSAFileType = 'osas',
    kOSASuite = 'ascr',
    kOSARecordedText = 'recd',
    kOSAScriptIsModified = 'modi',
    kOSAScriptIsTypeCompiledScript = 'cscr',
    kOSAScriptIsTypeScriptValue = 'valu',
    kOSAScriptIsTypeScriptContext = 'cntx',
    kOSAScriptBestType = 'best',
    kOSACanGetSource = 'gsrc',
    typeOSADialectInfo = 'difo',
    keyOSADialectName = 'dnam',
    keyOSADialectCode = 'dcod',
    keyOSADialectLangCode = 'dlcd',
    keyOSADialectScriptCode = 'dscd',
};

enum {
    kOSAScriptResourceType = kOSAGenericScriptingComponentSubtype,
    typeOSAGenericStorage = kOSAScriptResourceType,
};

typedef ComponentResult OSAError;

typedef UInt32 OSAID;

enum {
    kOSANullScript = 0,
    kOSANullMode = 0,
    kOSAModeNull = 0,
};

enum {
    kOSASupportsCompiling = 2,
    kOSASupportsGetSource = 4,
    kOSASupportsAECoercion = 8,
    kOSASupportsAESending = 16,
    kOSASupportsRecording = 32,
    kOSASupportsConvenience = 64,
    kOSASupportsDialects = 128,
    kOSASupportsEventHandling = 256,
};

enum {
    kOSAModePreventGetSource = 1,
    kOSAModeNeverInteract = kAENeverInteract,
    kOSAModeCanInteract = kAECanInteract,
    kOSAModeAlwaysInteract = kAEAlwaysInteract,
    kOSAModeDontReconnect = kAEDontReconnect,
    kOSAModeCantSwitchLayer = 64,
    kOSAModeDoRecord = 4096,
    kOSAModeCompileIntoContext = 2,
    kOSAModeAugmentContext = 4,
    kOSAModeDisplayForHumans = 8,
    kOSAModeDontStoreParent = 65536,
    kOSAModeDispatchToDirectObject = 131072,
    kOSAModeDontGetDataForArguments = 262144,
};

enum {
    kOSAErrorNumber = keyErrorNumber,
    kOSAErrorMessage = keyErrorString,
    kOSAErrorBriefMessage = 'errb',
    kOSAErrorApp = 'erap',
    kOSAErrorPartialResult = 'ptlr',
    kOSAErrorOffendingObject = 'erob',
    kOSAErrorExpectedType = 'errt',
    kOSAErrorRange = 'erng',
    typeOSAErrorRange = 'erng',
    keyOSASourceStart = 'srcs',
    keyOSASourceEnd = 'srce',
};

typedef OSErr (*OSACreateAppleEventProcPtr)(AEEventClass theAEEventClass, AEEventID theAEEventID, const AEAddressDesc *target, short returnID, long transactionID, AppleEvent *result, long refCon);
typedef OSACreateAppleEventProcPtr OSACreateAppleEventUPP;
extern OSACreateAppleEventUPP NewOSACreateAppleEventUPP(OSACreateAppleEventProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeOSACreateAppleEventUPP(OSACreateAppleEventUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeOSACreateAppleEventUPP(AEEventClass theAEEventClass, AEEventID theAEEventID, const AEAddressDesc *target, short returnID, long transactionID, AppleEvent *result, long refCon, OSACreateAppleEventUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*OSASendProcPtr)(const AppleEvent *theAppleEvent, AppleEvent *reply, AESendMode sendMode, AESendPriority sendPriority, long timeOutInTicks, AEIdleUPP idleProc, AEFilterUPP filterProc, long refCon);
typedef OSASendProcPtr OSASendUPP;
extern OSASendUPP NewOSASendUPP(OSASendProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeOSASendUPP(OSASendUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeOSASendUPP(const AppleEvent *theAppleEvent, AppleEvent *reply, AESendMode sendMode, AESendPriority sendPriority, long timeOutInTicks, AEIdleUPP idleProc, AEFilterUPP filterProc, long refCon, OSASendUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*OSAActiveProcPtr)(long refCon);
typedef OSAActiveProcPtr OSAActiveUPP;
extern OSAActiveUPP NewOSAActiveUPP(OSAActiveProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeOSAActiveUPP(OSAActiveUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeOSAActiveUPP(long refCon, OSAActiveUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSALoad(ComponentInstance scriptingComponent, const AEDesc *scriptData, SInt32 modeFlags, OSAID *resultingScriptID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAStore(ComponentInstance scriptingComponent, OSAID scriptID, DescType desiredType, SInt32 modeFlags, AEDesc *resultingScriptData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAExecute(ComponentInstance scriptingComponent, OSAID compiledScriptID, OSAID contextID, SInt32 modeFlags, OSAID *resultingScriptValueID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADisplay(ComponentInstance scriptingComponent, OSAID scriptValueID, DescType desiredType, SInt32 modeFlags, AEDesc *resultingText) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAScriptError(ComponentInstance scriptingComponent, OSType selector, DescType desiredType, AEDesc *resultingErrorDescription) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADispose(ComponentInstance scriptingComponent, OSAID scriptID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSASetScriptInfo(ComponentInstance scriptingComponent, OSAID scriptID, OSType selector, long value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetScriptInfo(ComponentInstance scriptingComponent, OSAID scriptID, OSType selector, long *result) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSASetActiveProc(ComponentInstance scriptingComponent, OSAActiveUPP activeProc, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetActiveProc(ComponentInstance scriptingComponent, OSAActiveUPP *activeProc, long *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAScriptingComponentName(ComponentInstance scriptingComponent, AEDesc *resultingScriptingComponentName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSACompile(ComponentInstance scriptingComponent, const AEDesc *sourceData, SInt32 modeFlags, OSAID *previousAndResultingScriptID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSACopyID(ComponentInstance scriptingComponent, OSAID fromID, OSAID *toID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetSource(ComponentInstance scriptingComponent, OSAID scriptID, DescType desiredType, AEDesc *resultingSourceData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSACoerceFromDesc(ComponentInstance scriptingComponent, const AEDesc *scriptData, SInt32 modeFlags, OSAID *resultingScriptID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSACoerceToDesc(ComponentInstance scriptingComponent, OSAID scriptID, DescType desiredType, SInt32 modeFlags, AEDesc *result) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSASetSendProc(ComponentInstance scriptingComponent, OSASendUPP sendProc, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetSendProc(ComponentInstance scriptingComponent, OSASendUPP *sendProc, long *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSASetCreateProc(ComponentInstance scriptingComponent, OSACreateAppleEventUPP createProc, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetCreateProc(ComponentInstance scriptingComponent, OSACreateAppleEventUPP *createProc, long *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSASetDefaultTarget(ComponentInstance scriptingComponent, const AEAddressDesc *target) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAStartRecording(ComponentInstance scriptingComponent, OSAID *compiledScriptToModifyID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAStopRecording(ComponentInstance scriptingComponent, OSAID compiledScriptID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSALoadExecute(ComponentInstance scriptingComponent, const AEDesc *scriptData, OSAID contextID, SInt32 modeFlags, OSAID *resultingScriptValueID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSACompileExecute(ComponentInstance scriptingComponent, const AEDesc *sourceData, OSAID contextID, SInt32 modeFlags, OSAID *resultingScriptValueID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADoScript(ComponentInstance scriptingComponent, const AEDesc *sourceData, OSAID contextID, DescType desiredType, SInt32 modeFlags, AEDesc *resultingText) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSASetCurrentDialect(ComponentInstance scriptingComponent, short dialectCode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetCurrentDialect(ComponentInstance scriptingComponent, short *resultingDialectCode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAAvailableDialects(ComponentInstance scriptingComponent, AEDesc *resultingDialectInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetDialectInfo(ComponentInstance scriptingComponent, short dialectCode, OSType selector, AEDesc *resultingDialectInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAAvailableDialectCodeList(ComponentInstance scriptingComponent, AEDesc *resultingDialectCodeList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSASetResumeDispatchProc(ComponentInstance scriptingComponent, AEEventHandlerUPP resumeDispatchProc, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetResumeDispatchProc(ComponentInstance scriptingComponent, AEEventHandlerUPP *resumeDispatchProc, long *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAExecuteEvent(ComponentInstance scriptingComponent, const AppleEvent *theAppleEvent, OSAID contextID, SInt32 modeFlags, OSAID *resultingScriptValueID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSADoEvent(ComponentInstance scriptingComponent, const AppleEvent *theAppleEvent, OSAID contextID, SInt32 modeFlags, AppleEvent *reply) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAMakeContext(ComponentInstance scriptingComponent, const AEDesc *contextName, OSAID parentContext, OSAID *resultingContextID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetHandler(ComponentInstance scriptingComponent, SInt32 modeFlags, OSAID contextID, const AEDesc *handlerName, OSAID *resultingCompiledScriptID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSASetHandler(ComponentInstance scriptingComponent, SInt32 modeFlags, OSAID contextID, const AEDesc *handlerName, OSAID compiledScriptID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetHandlerNames(ComponentInstance scriptingComponent, SInt32 modeFlags, OSAID contextID, AEDescList *resultingHandlerNames) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetProperty(ComponentInstance scriptingComponent, SInt32 modeFlags, OSAID contextID, const AEDesc *variableName, OSAID *resultingScriptValueID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSASetProperty(ComponentInstance scriptingComponent, SInt32 modeFlags, OSAID contextID, const AEDesc *variableName, OSAID scriptValueID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetPropertyNames(ComponentInstance scriptingComponent, SInt32 modeFlags, OSAID contextID, AEDescList *resultingPropertyNames) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetAppTerminology(ComponentInstance scriptingComponent, SInt32 modeFlags, FSSpec *fileSpec, short terminologyID, Boolean *didLaunch, AEDesc *terminologyList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSAGetSysTerminology(ComponentInstance scriptingComponent, SInt32 modeFlags, short terminologyID, AEDesc *terminologyList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError OSACopyScriptingDefinition(const FSRef *ref, SInt32 modeFlags, CFDataRef *sdef) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSAError OSALoadFile(ComponentInstance scriptingComponent, const FSRef *scriptFile, Boolean *storable, SInt32 modeFlags, OSAID *resultingScriptID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSAError OSAStoreFile(ComponentInstance scriptingComponent, OSAID scriptID, DescType desiredType, SInt32 modeFlags, const FSRef *scriptFile) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSAError OSALoadExecuteFile(ComponentInstance scriptingComponent, const FSRef *scriptFile, OSAID contextID, SInt32 modeFlags, OSAID *resultingScriptValueID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSAError OSADoScriptFile(ComponentInstance scriptingComponent, const FSRef *scriptFile, OSAID contextID, DescType desiredType, SInt32 modeFlags, AEDesc *resultingText) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSAError OSACopyScriptingDefinitionFromURL(CFURLRef url, SInt32 modeFlags, CFDataRef *sdef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSAError OSACopySourceString(ComponentInstance scriptingComponent, OSAID scriptID, SInt32 modeFlags, CFAttributedStringRef *result) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSAError OSACopyDisplayString(ComponentInstance scriptingComponent, OSAID scriptID, SInt32 modeFlags, CFAttributedStringRef *result) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern OSAError OSACopyScript(ComponentInstance scriptingComponent, OSAID fromID, OSAID *toID) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern OSAError OSAGetScriptDataFromURL(CFURLRef scriptURL, Boolean *storable, SInt32 modeFlags, AEDesc *resultingScriptData) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern OSAError OSALoadScriptData(ComponentInstance scriptingComponent, const AEDesc *scriptData, CFURLRef fromURL, SInt32 modeFlags, OSAID *resultingScriptID) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __OSA__ */
