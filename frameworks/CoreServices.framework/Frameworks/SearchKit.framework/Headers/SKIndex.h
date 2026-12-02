/*
 * SKIndex.h: the indexes of Search Kit: make, open and change an index,
 * and get the documents and terms that it holds.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Search Kit documentation.
 */
#ifndef __SKINDEX__
#define __SKINDEX__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <SearchKit/SKDocument.h>
#include <SearchKit/SKAnalysis.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct __SKIndex *SKIndexRef;
typedef struct __SKIndexDocumentIterator *SKIndexDocumentIteratorRef;

/* The kinds of index. */
enum SKIndexType {
    kSKIndexUnknown = 0,
    kSKIndexInverted = 1,
    kSKIndexVector = 2,
    kSKIndexInvertedVector = 3
};
typedef enum SKIndexType SKIndexType;

/* The state of a document in an index. */
enum SKDocumentIndexState {
    kSKDocumentStateNotIndexed = 0,
    kSKDocumentStateIndexed = 1,
    kSKDocumentStateAddPending = 2,
    kSKDocumentStateDeletePending = 3
};
typedef enum SKDocumentIndexState SKDocumentIndexState;

/* The number that an index gives to a document. */
typedef CFIndex SKDocumentID;

extern SKIndexRef SKIndexCreateWithURL(CFURLRef inURL, CFStringRef inIndexName, SKIndexType inIndexType, CFDictionaryRef inAnalysisProperties) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern SKIndexRef SKIndexOpenWithURL(CFURLRef inURL, CFStringRef inIndexName, Boolean inWriteAccess) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern SKIndexRef SKIndexCreateWithMutableData(CFMutableDataRef inData, CFStringRef inIndexName, SKIndexType inIndexType, CFDictionaryRef inAnalysisProperties) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern SKIndexRef SKIndexOpenWithData(CFDataRef inData, CFStringRef inIndexName) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern SKIndexRef SKIndexOpenWithMutableData(CFMutableDataRef inData, CFStringRef inIndexName) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern Boolean SKIndexFlush(SKIndexRef inIndex) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void SKIndexSetMaximumBytesBeforeFlush(SKIndexRef inIndex, CFIndex inBytesForUpdate) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFIndex SKIndexGetMaximumBytesBeforeFlush(SKIndexRef inIndex) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern Boolean SKIndexCompact(SKIndexRef inIndex) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern SKIndexType SKIndexGetIndexType(SKIndexRef inIndex) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFDictionaryRef SKIndexGetAnalysisProperties(SKIndexRef inIndex) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFIndex SKIndexGetDocumentCount(SKIndexRef inIndex) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void SKIndexClose(SKIndexRef inIndex) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean SKIndexAddDocumentWithText(SKIndexRef inIndex, SKDocumentRef inDocument, CFStringRef inDocumentText, Boolean inCanReplace) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern Boolean SKIndexAddDocument(SKIndexRef inIndex, SKDocumentRef inDocument, CFStringRef inMIMETypeHint, Boolean inCanReplace) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void SKIndexSetDocumentProperties(SKIndexRef inIndex, SKDocumentRef inDocument, CFDictionaryRef inProperties) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern Boolean SKIndexRemoveDocument(SKIndexRef inIndex, SKDocumentRef inDocument) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFDictionaryRef SKIndexCopyDocumentProperties(SKIndexRef inIndex, SKDocumentRef inDocument) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern SKDocumentIndexState SKIndexGetDocumentState(SKIndexRef inIndex, SKDocumentRef inDocument) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern SKDocumentID SKIndexGetDocumentID(SKIndexRef inIndex, SKDocumentRef inDocument) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern SKDocumentRef SKIndexCopyDocumentForDocumentID(SKIndexRef inIndex, SKDocumentID inDocumentID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern Boolean SKIndexRenameDocument(SKIndexRef inIndex, SKDocumentRef inDocument, CFStringRef inNewName) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern Boolean SKIndexMoveDocument(SKIndexRef inIndex, SKDocumentRef inDocument, SKDocumentRef inNewParent) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Iterate over the child documents of a document. */
extern SKIndexDocumentIteratorRef SKIndexDocumentIteratorCreate(SKIndexRef inIndex, SKDocumentRef inParentDocument) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern SKDocumentRef SKIndexDocumentIteratorCopyNext(SKIndexDocumentIteratorRef inIterator) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* The terms of the index. */
extern SKDocumentID SKIndexGetMaximumDocumentID(SKIndexRef inIndex) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFIndex SKIndexGetDocumentTermCount(SKIndexRef inIndex, SKDocumentID inDocumentID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFArrayRef SKIndexCopyTermIDArrayForDocumentID(SKIndexRef inIndex, SKDocumentID inDocumentID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFIndex SKIndexGetDocumentTermFrequency(SKIndexRef inIndex, SKDocumentID inDocumentID, CFIndex inTermID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFIndex SKIndexGetMaximumTermID(SKIndexRef inIndex) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFIndex SKIndexGetTermDocumentCount(SKIndexRef inIndex, CFIndex inTermID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFArrayRef SKIndexCopyDocumentIDArrayForTermID(SKIndexRef inIndex, CFIndex inTermID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFStringRef SKIndexCopyTermStringForTermID(SKIndexRef inIndex, CFIndex inTermID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFIndex SKIndexGetTermIDForTermString(SKIndexRef inIndex, CFStringRef inTermString) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Get the URLs, the documents or the names and parents of many documents. */
extern void SKIndexCopyDocumentURLsForDocumentIDs(SKIndexRef inIndex, CFIndex inCount, SKDocumentID *inDocumentIDsArray, CFURLRef *outDocumentURLsArray) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern void SKIndexCopyDocumentRefsForDocumentIDs(SKIndexRef inIndex, CFIndex inCount, SKDocumentID *inDocumentIDsArray, SKDocumentRef *outDocumentRefsArray) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern void SKIndexCopyInfoForDocumentIDs(SKIndexRef inIndex, CFIndex inCount, SKDocumentID *inDocumentIDsArray, CFStringRef *outNamesArray, SKDocumentID *outParentIDsArray) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Load the text extractor plug-ins of the system (PDF, HTML, RTF and others). */
extern void SKLoadDefaultExtractorPlugIns(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Return the Core Foundation type identifiers of SKIndexRef and of
   SKIndexDocumentIteratorRef. The system
   exports these functions in 10.6 and later. */
extern CFTypeID SKIndexGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFTypeID SKIndexDocumentIteratorGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif /* __SKINDEX__ */
