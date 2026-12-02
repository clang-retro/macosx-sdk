/*
 * SKSearch.h: search one or more indexes of Search Kit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Search Kit documentation.
 */
#ifndef __SKSEARCH__
#define __SKSEARCH__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <SearchKit/SKIndex.h>

#ifdef __cplusplus
extern "C" {
#endif

/* An asynchronous search (10.4 and later). */
typedef struct __SKSearch *SKSearchRef;

extern CFTypeID SKSearchGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef UInt32 SKSearchOptions;
enum {
    kSKSearchOptionDefault = 0,
    kSKSearchOptionNoRelevanceScores = 1 << 0,
    kSKSearchOptionSpaceMeansOR = 1 << 1,
    kSKSearchOptionFindSimilar = 1 << 2
};

extern SKSearchRef SKSearchCreate(SKIndexRef inIndex, CFStringRef inQuery, SKSearchOptions inSearchOptions) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern void SKSearchCancel(SKSearchRef inSearch) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern Boolean SKSearchFindMatches(SKSearchRef inSearch, CFIndex inMaximumCount, SKDocumentID *outDocumentIDsArray, float *outScoresArray, CFTimeInterval maximumTime, CFIndex *outFoundCount) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Search groups and search results: the search interface of 10.3. */
typedef struct __SKSearchGroup *SKSearchGroupRef;
typedef struct __SKSearchResults *SKSearchResultsRef;

/* The kinds of search of SKSearchResultsCreateWithQuery. */
enum SKSearchType {
    kSKSearchRanked = 0,
    kSKSearchBooleanRanked = 1,
    kSKSearchRequiredRanked = 2,
    kSKSearchPrioritizedRanked = 3
};
typedef enum SKSearchType SKSearchType;

/* Return true to keep the document in the search results. */
typedef Boolean (*SKSearchResultsFilterCallBack)(SKIndexRef inIndex, SKDocumentRef inDocument, void *inContext);

extern SKSearchGroupRef SKSearchGroupCreate(CFArrayRef inArrayOfInIndexes) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFArrayRef SKSearchGroupCopyIndexes(SKSearchGroupRef inSearchGroup) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern SKSearchResultsRef SKSearchResultsCreateWithQuery(SKSearchGroupRef inSearchGroup, CFStringRef inQuery, SKSearchType inSearchType, CFIndex inMaxFoundDocuments, void *inContext, SKSearchResultsFilterCallBack inFilterCallBack) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern SKSearchResultsRef SKSearchResultsCreateWithDocuments(SKSearchGroupRef inSearchGroup, CFArrayRef inExampleDocuments, CFIndex inMaxFoundDocuments, void *inContext, SKSearchResultsFilterCallBack inFilterCallBack) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFIndex SKSearchResultsGetCount(SKSearchResultsRef inSearchResults) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFIndex SKSearchResultsGetInfoInRange(SKSearchResultsRef inSearchResults, CFRange inRange, SKDocumentRef *outDocumentsArray, SKIndexRef *outIndexesArray, float *outScoresArray) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern CFArrayRef SKSearchResultsCopyMatchingTerms(SKSearchResultsRef inSearchResults, CFIndex inItem) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Return the Core Foundation type identifiers of SKSearchGroupRef and
   of SKSearchResultsRef. The system
   exports these functions in 10.6 and later. */
extern CFTypeID SKSearchGroupGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFTypeID SKSearchResultsGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif /* __SKSEARCH__ */
