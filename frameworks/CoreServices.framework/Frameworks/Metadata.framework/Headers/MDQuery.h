/*
 * MDQuery.h: metadata queries. A query finds the items whose attributes
 * match a query string, and can stay live to report changes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Spotlight documentation.
 */
#ifndef __MDQUERY__
#define __MDQUERY__

#include <stddef.h>
#include <Metadata/MDItem.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060 && (!defined(__has_include) || __has_include(<dispatch/dispatch.h>))
#include <dispatch/dispatch.h>
#endif

MD_BEGIN_C_DECLS

typedef struct __MDQuery *MDQueryRef;

/* The flags of MDQueryExecute. */
enum {
    kMDQuerySynchronous = 1,
    kMDQueryWantsUpdates = 4
};
typedef CFOptionFlags MDQueryOptionFlags;

MD_EXPORT CFTypeID MDQueryGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

MD_EXPORT MDQueryRef MDQueryCreate(CFAllocatorRef allocator, CFStringRef queryString, CFArrayRef valueListAttrs, CFArrayRef sortingAttrs) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT MDQueryRef MDQueryCreateSubset(CFAllocatorRef allocator, MDQueryRef query, CFStringRef queryString, CFArrayRef valueListAttrs, CFArrayRef sortingAttrs) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT CFStringRef MDQueryCopyQueryString(MDQueryRef query) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT CFArrayRef MDQueryCopyValueListAttributes(MDQueryRef query) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT CFArrayRef MDQueryCopySortingAttributes(MDQueryRef query) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* How many results a query collects, and how long it waits, before it
   sends a notification: for the first results, while it gathers, and
   for the live updates. The times are in milliseconds. */
typedef struct {
    size_t first_max_num;
    size_t first_max_ms;
    size_t progress_max_num;
    size_t progress_max_ms;
    size_t update_max_num;
    size_t update_max_ms;
} MDQueryBatchingParams;

MD_EXPORT MDQueryBatchingParams MDQueryGetBatchingParameters(MDQueryRef query) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT void MDQuerySetBatchingParameters(MDQueryRef query, MDQueryBatchingParams params) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Make the object that the query keeps for a result item, or for an
   attribute value. */
typedef const void *(*MDQueryCreateResultFunction)(MDQueryRef query, MDItemRef item, void *context);
typedef const void *(*MDQueryCreateValueFunction)(MDQueryRef query, CFStringRef attrName, CFTypeRef attrValue, void *context);

MD_EXPORT void MDQuerySetCreateResultFunction(MDQueryRef query, MDQueryCreateResultFunction func, void *context, const CFArrayCallBacks *cb) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT void MDQuerySetCreateValueFunction(MDQueryRef query, MDQueryCreateValueFunction func, void *context, const CFArrayCallBacks *cb) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

MD_EXPORT Boolean MDQueryExecute(MDQueryRef query, CFOptionFlags optionFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT void MDQueryStop(MDQueryRef query) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT void MDQueryDisableUpdates(MDQueryRef query) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT void MDQueryEnableUpdates(MDQueryRef query) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT Boolean MDQueryIsGatheringComplete(MDQueryRef query) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

MD_EXPORT CFIndex MDQueryGetResultCount(MDQueryRef query) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT const void *MDQueryGetResultAtIndex(MDQueryRef query, CFIndex idx) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT CFIndex MDQueryGetIndexOfResult(MDQueryRef query, const void *result) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT void *MDQueryGetAttributeValueOfResultAtIndex(MDQueryRef query, CFStringRef name, CFIndex idx) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT CFArrayRef MDQueryCopyValuesOfAttribute(MDQueryRef query, CFStringRef name) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT CFIndex MDQueryGetCountOfResultsWithAttributeValue(MDQueryRef query, CFStringRef name, CFTypeRef value) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Compare the sorting attribute values of two results. */
typedef CFComparisonResult (*MDQuerySortComparatorFunction)(const CFTypeRef attrs1[], const CFTypeRef attrs2[], void *context);

MD_EXPORT void MDQuerySetSortComparator(MDQueryRef query, MDQuerySortComparatorFunction comparator, void *context) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* SCOPEDIRECTORIES holds paths and the kMDQueryScope values. */
MD_EXPORT void MDQuerySetSearchScope(MDQueryRef query, CFArrayRef scopeDirectories, OptionBits scopeOptions) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
MD_EXPORT void MDQuerySetMaxCount(MDQueryRef query, CFIndex size) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The notifications of a query (posted to the local notification center). */
MD_EXPORT const CFStringRef kMDQueryProgressNotification AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT const CFStringRef kMDQueryDidFinishNotification AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT const CFStringRef kMDQueryDidUpdateNotification AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* The keys of the user info of kMDQueryDidUpdateNotification. */
MD_EXPORT const CFStringRef kMDQueryUpdateAddedItems AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT const CFStringRef kMDQueryUpdateChangedItems AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT const CFStringRef kMDQueryUpdateRemovedItems AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* The relevance of a result: an attribute for the sorting attributes. */
MD_EXPORT const CFStringRef kMDQueryResultContentRelevance AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* The search scopes. */
MD_EXPORT const CFStringRef kMDQueryScopeHome AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT const CFStringRef kMDQueryScopeComputer AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
MD_EXPORT const CFStringRef kMDQueryScopeNetwork AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The scopes of the indexed volumes only (10.6). */
MD_EXPORT const CFStringRef kMDQueryScopeComputerIndexed AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
MD_EXPORT const CFStringRef kMDQueryScopeNetworkIndexed AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
MD_EXPORT const CFStringRef kMDQueryScopeAllIndexed AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

#if defined(DISPATCH_API_VERSION)
/* Send the notifications of QUERY on the dispatch queue QUEUE, and not
   on the run loop (10.6). */
MD_EXPORT void MDQuerySetDispatchQueue(MDQueryRef query, dispatch_queue_t queue) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if defined(__BLOCKS__)
/* Sort the results of QUERY with COMPARATOR. The arguments are the
   values of the sort attributes of two results (10.6). */
MD_EXPORT void MDQuerySetSortComparatorBlock(MDQueryRef query, CFComparisonResult (^comparator)(const CFTypeRef attrs1[], const CFTypeRef attrs2[])) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif
#endif

MD_END_C_DECLS

#endif /* __MDQUERY__ */
