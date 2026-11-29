/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/AE/AppleEvents*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __APPLEEVENTS__
#define __APPLEEVENTS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct AEDesc AEDesc;
typedef struct AEKeyDesc AEKeyDesc;
typedef union AEArrayData AEArrayData;
typedef struct AE_hdlr AE_hdlr;
typedef struct AE_hdlr_selector AE_hdlr_selector;
typedef struct AE_hdlr_table_elt AE_hdlr_table_elt;
typedef struct AE_hdlr_table AE_hdlr_table;
typedef struct AE_zone_tables AE_zone_tables;
typedef struct AE_info_t AE_info_t;

typedef SInt32 AEEventClass;

typedef SInt32 AEEventID;

typedef SInt32 AEKeyword;

typedef ResType DescType;

struct AEDesc {
    DescType descriptorType;
    Handle dataHandle;
};

typedef AEDesc descriptor_t;

struct AEKeyDesc {
    AEKeyword descKey;
    AEDesc descContent;
};

typedef AEKeyDesc key_desc_t;

typedef AEDesc AEAddressDesc;

typedef AEDesc AEDescList;

typedef AEDescList AERecord;

typedef AERecord AppleEvent;

typedef SInt32 AESendMode;

enum {
    _kAEReplyMask = 3,
};

enum {
    kAENoReply = 1,
    kAEQueueReply = 2,
    kAEWaitReply = 3,
};

enum {
    _kAEInteractMask = 48,
};

enum {
    kAENeverInteract = 16,
    kAECanInteract = 32,
    kAEAlwaysInteract = 48,
};

enum {
    kAECanSwitchLayer = 64,
    kAEDontReconnect = 128,
};

typedef SInt16 AESendPriority;

typedef UInt8 AEEventSource;

typedef UInt8 AEInteractionAllowed;

typedef SInt8 AEArrayType;

enum {
    kAEInteractWithSelf = 0,
    kAEInteractWithLocal = 1,
    kAEInteractWithAll = 2,
};

enum {
    kAEUnknownSource = 0,
    kAEDirectCall = 1,
    kAESameProcess = 2,
    kAELocalProcess = 3,
    kAERemoteProcess = 4,
};

enum {
    kAEDataArray,
    kAEPackedArray,
    kAEHandleArray,
    kAEDescArray,
    kAEKeyDescArray,
};

enum {
    kAEIDoMinimum = 0,
    kAEIDoWhose = 1,
    kAEIDoMarking = 4,
    kAEPassSubDescs = 8,
    kAEResolveNestedLists = 16,
    kAEHandleSimpleRanges = 32,
    kAEUseRelativeIterators = 64,
};

enum {
    kAutoGenerateReturnID = -1,
    kAnyTransactionID = 0,
};

enum {
    kAENormalPriority = 0,
    kAEHighPriority = 1,
};

enum {
    kAEDefaultTimeout = -1,
    kNoTimeOut = -2,
};

union AEArrayData {
    SInt16 AEDataArray[1];
    SInt8 AEPackedArray[1];
    Handle AEHandleArray[1];
    AEDesc AEDescArray[1];
    AEKeyDesc AEKeyDescArray[1];
};

typedef AEArrayData *AEArrayDataPointer;

typedef ProcPtr IdleUPP;

typedef ProcPtr EventFilterUPP;

typedef OSErr (*AEEventHandlerProcPtr)(const AppleEvent *evt, AppleEvent *reply, SInt32 refcon);
typedef AEEventHandlerProcPtr AEEventHandlerUPP;
extern AEEventHandlerUPP NewAEEventHandlerUPP(AEEventHandlerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeAEEventHandlerUPP(AEEventHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeAEEventHandlerUPP(const AppleEvent *evt, AppleEvent *reply, SInt32 refcon, AEEventHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*AECoercePtrProcPtr)(DescType data_type, Ptr data, Size data_size, DescType to_type, SInt32 refcon, AEDesc *desc_out);
typedef AECoercePtrProcPtr AECoercePtrUPP;
extern AECoercePtrUPP NewAECoercePtrUPP(AECoercePtrProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeAECoercePtrUPP(AECoercePtrUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeAECoercePtrUPP(DescType data_type, Ptr data, Size data_size, DescType to_type, SInt32 refcon, AEDesc *desc_out, AECoercePtrUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*AECoerceDescProcPtr)(AEDesc *desc, DescType to_type, SInt32 refcon, AEDesc *desc_out);
typedef AECoerceDescProcPtr AECoerceDescUPP;
extern AECoerceDescUPP NewAECoerceDescUPP(AECoerceDescProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeAECoerceDescUPP(AECoerceDescUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeAECoerceDescUPP(AEDesc *desc, DescType to_type, SInt32 refcon, AEDesc *desc_out, AECoerceDescUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct AE_hdlr {
    void *fn;
    SInt32 refcon;
};

typedef AE_hdlr AE_hdlr_t;

struct AE_hdlr_selector {
    SInt32 sel0;
    SInt32 sel1;
};

typedef AE_hdlr_selector AE_hdlr_selector_t;

struct AE_hdlr_table_elt {
    SInt32 pad_1;
    AE_hdlr_selector_t selector;
    AE_hdlr_t hdlr;
    SInt32 pad_2;
};

typedef AE_hdlr_table_elt AE_hdlr_table_elt_t;

struct AE_hdlr_table {
    SInt32 pad_1;
    SInt32 n_allocated_bytes;
    SInt32 n_elts;
    SInt32 pad_2[10];
    AE_hdlr_table_elt_t elts[0];
};

typedef AE_hdlr_table AE_hdlr_table_t;

typedef AE_hdlr_table_t *AE_hdlr_table_ptr;

typedef AE_hdlr_table_ptr *AE_hdlr_table_h;

struct AE_zone_tables {
    AE_hdlr_table_h event_hdlr_table;
    AE_hdlr_table_h coercion_hdlr_table;
    AE_hdlr_table_h special_hdlr_table;
    char pad_1[28];
    char unknown_appl_value[4];
    char pad_2[8];
    Handle unknown_sys_handle;
};

typedef AE_zone_tables AE_zone_tables_t;

typedef AE_zone_tables_t *AE_zone_tables_ptr;

typedef AE_zone_tables_ptr *AE_zone_tables_h;

struct AE_info_t {
    char pad_1[340];
    AE_zone_tables_h appl_zone_tables;
    char pad_2[36];
    AE_zone_tables_h system_zone_tables;
    char pad_3[212];
};

typedef AE_info_t *AE_info_ptr;

enum {
    invalidConnection = -609,
};

enum {
    errAEDuplicateKey = -1722,
    errAEKeyNotFound = -1723,
    errAEIndexOutOfRange = -1724,
};

enum {
    typeFSS = 'fss ',
    typeAEList = 'list',
    typeAERecord = 'reco',
    typeAppleEvent = 'aevt',
    typeProcessSerialNumber = 'psn ',
    typeNull = 'null',
    typeApplSignature = 'sign',
    typeType = 'type',
    typeEnumerated = 'enum',
    typeTrue = 'true',
    typeFalse = 'fals',
    typeSectionH = 'sect',
    typeWildCard = '****',
    typeAlias = 'alis',
    typeBoolean = 'bool',
    typeChar = 'TEXT',
    typeSInt16 = 'shor',
    typeSInt32 = 'long',
    typeUInt32 = 'magn',
    typeSInt64 = 'comp',
    typeIEEE32BitFloatingPoint = 'sing',
    typeIEEE64BitFloatingPoint = 'doub',
    type128BitFloatingPoint = 'ldbl',
    typeDecimalStruct = 'decm',
};

enum {
    keyAddressAttr = 'addr',
    keyEventClassAttr = 'evcl',
    keyEventIDAttr = 'evid',
    keyEventSourceAttr = 'esrc',
    keyInteractLevelAttr = 'inte',
    keyMissedKeywordAttr = 'miss',
    keyOptionalKeywordAttr = 'optk',
    keyOriginalAddressAttr = 'from',
    keyReturnIDAttr = 'rtid',
    keyTimeoutAttr = 'timo',
    keyTransactionIDAttr = 'tran',
    keyProcessSerialNumber = 'psn ',
    keyDirectObject = '----',
    keyErrorNumber = 'errn',
    keyErrorString = 'errs',
    keyAEVersion = 'vers',
    keyAERecorderCount = 'recr',
};

enum {
    kCoreEventClass = 'aevt',
    kAEOpenApplication = 'oapp',
    kAEOpenDocuments = 'odoc',
    kAEPrintDocuments = 'pdoc',
    kAEAnswer = 'ansr',
    kAEQuitApplication = 'quit',
    kAECoreSuite = 'core',
    kAEFinderEvents = 'FNDR',
    kSectionEventMsgClass = 'sect',
    keySelectProc = 'selh',
    keyPreDispatch = 'phac',
    keyAECompareProc = 'cmpr',
    keyAECountProc = 'cont',
    keyDisposeTokenProc = 'xtok',
    keyAEMarkTokenProc = 'mkid',
    keyAEMarkProc = 'mark',
    keyAEAdjustMarksProc = 'adjm',
    keyAEGetErrDescProc = 'indc',
    keyAEBlock = 'blck',
    keyAEUnblock = 'unbk',
    keyAENavigate = 'navt',
    formAbsolutePosition = 'indx',
    formRelativePosition = 'rele',
    formTest = 'test',
    formRange = 'rang',
    formPropertyID = 'prop',
    formName = 'name',
    formUniqueID = 'ID  ',
};

extern OSErr AEGetCoercionHandler(DescType from_type, DescType to_type, AECoerceDescUPP *hdlr_out, SInt32 *refcon_out, Boolean *from_type_is_desc_p_out, Boolean system_handler_p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AECreateDesc(DescType type, const void *data, Size data_size, AEDesc *desc_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEDisposeDesc(AEDesc *desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AECoerceDesc(AEDesc *desc, DescType result_type, AEDesc *desc_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEGetParamPtr(AERecord *record, AEKeyword keyword, DescType desired_type, DescType *type_out, Ptr data, Size max_size, Size *size_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEGetParamDesc(AERecord *record, AEKeyword keyword, DescType desired_type, AEDesc *desc_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEPutParamPtr(AERecord *record, AEKeyword keyword, DescType type, const void *data, Size data_size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEPutParamDesc(AERecord *record, AEKeyword keyword, AEDesc *desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AESizeOfParam(AERecord *record, AEKeyword keyword, DescType *type_out, Size *size_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEDuplicateDesc(AEDesc *src, AEDesc *dst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AECountItems(AEDescList *list, SInt32 *count_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEDeleteItem(AEDescList *list, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEDeleteParam(AERecord *record, AEKeyword keyword) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEInstallSpecialHandler(AEKeyword function_class, AEEventHandlerUPP hdlr, Boolean system_handler_p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AERemoveSpecialHandler(AEKeyword function_class, AEEventHandlerUPP hdlr, Boolean system_handler_p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEGetSpecialHandler(AEKeyword function_class, AEEventHandlerUPP *hdlr_out, Boolean system_handler_p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AECoercePtr(DescType data_type, Ptr data, Size data_size, DescType result_type, AEDesc *desc_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEGetEventHandler(AEEventClass event_class, AEEventID event_id, AEEventHandlerUPP *hdlr, SInt32 *refcon, Boolean system_handler_p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AERemoveEventHandler(AEEventClass event_class, AEEventID event_id, AEEventHandlerUPP hdlr, Boolean system_handler_p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEPutDesc(AEDescList *list, SInt32 index, AEDesc *desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEPutAttributePtr(AppleEvent *evt, AEKeyword keyword, DescType type, const void *data, Size size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEPutAttributeDesc(AppleEvent *evt, AEKeyword keyword, AEDesc *desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEGetNthPtr(AEDescList *list, SInt32 index, DescType desired_type, AEKeyword *keyword_out, DescType *type_out, void *data, SInt32 max_size, SInt32 *size_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEGetAttributePtr(AppleEvent *evt, AEKeyword keyword, DescType desired_type, DescType *type_out, void *data, Size max_size, Size *size_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEGetArray(AEDescList *list, AEArrayType array_type, AEArrayDataPointer array_ptr, Size max_size, DescType *return_item_type, Size *return_item_size, SInt32 *return_item_count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AECreateAppleEvent(AEEventClass event_class, AEEventID event_id, AEAddressDesc *target, SInt16 return_id, SInt32 transaction_id, AppleEvent *evt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEInstallCoercionHandler(DescType from_type, DescType to_type, AECoerceDescUPP hdlr, SInt32 refcon, Boolean from_type_is_desc_p, Boolean system_handler_p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEInstallEventHandler(AEEventClass event_class, AEEventID event_id, AEEventHandlerUPP hdlr, SInt32 refcon, Boolean system_handler_p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AERemoveCoercionHandler(DescType from_type, DescType to_type, AECoerceDescUPP hdlr, Boolean system_handler_p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEPutArray(AEDescList *list, AEArrayType type, AEArrayDataPointer array_data, DescType item_type, Size item_size, SInt32 item_count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AECreateList(Ptr list_elt_prefix, Size list_elt_prefix_size, Boolean is_record_p, AEDescList *list_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEGetAttributeDesc(AppleEvent *evt, AEKeyword keyword, DescType desired_type, AEDesc *desc_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AESizeOfAttribute(AppleEvent *evt, AEKeyword keyword, DescType *type_out, Size *size_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEGetNthDesc(AEDescList *list, SInt32 index, DescType desired_type, AEKeyword *keyword_out, AEDesc *desc_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AESizeOfNthItem(AEDescList *list, SInt32 index, DescType *type_out, Size *size_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEPutPtr(AEDescList *list, SInt32 index, DescType type, const void *data, Size data_size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEManagerInfo(AEKeyword keyword, SInt32 *resultp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEDisposeToken(AEDesc *theToken) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEResolve(AEDesc *objectSpecifier, SInt16 callbackFlags, AEDesc *theToken) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AERemoveObjectAccessor(DescType desiredClass, DescType containerType, ProcPtr theAccessor, Boolean isSysHandler) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEInstallObjectAccessor(DescType desiredClass, DescType containerType, ProcPtr theAccessor, SInt32 refcon, Boolean isSysHandler) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEGetObjectAccessor(DescType desiredClass, DescType containerType, ProcPtr *theAccessor, SInt32 *accessorRefcon, Boolean isSysHandler) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AECallObjectAccessor(DescType desiredClass, AEDesc *containerToken, DescType containerClass, DescType keyForm, AEDesc *keyData, AEDesc *theToken) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AESetObjectCallbacks(ProcPtr myCompareProc, ProcPtr myCountProc, ProcPtr myDisposeTokenProc, ProcPtr myGetMarkTokenProc, ProcPtr myMarkProc, ProcPtr myAdjustMarksProc, ProcPtr myGetErrDescProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef IdleUPP AEIdleUPP;

typedef EventFilterUPP AEFilterUPP;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __APPLEEVENTS__ */
