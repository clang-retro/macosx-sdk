/*
 * SKSummary.h: make a summary of a text: find its most important
 * sentences and paragraphs (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Search Kit documentation.
 */
#ifndef __SKSUMMARY__
#define __SKSUMMARY__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct __SKSummary *SKSummaryRef;

extern SKSummaryRef SKSummaryCreateWithString(CFStringRef inString) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern CFIndex SKSummaryGetSentenceCount(SKSummaryRef summary) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern CFIndex SKSummaryGetParagraphCount(SKSummaryRef summary) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern CFStringRef SKSummaryCopySentenceAtIndex(SKSummaryRef summary, CFIndex i) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern CFStringRef SKSummaryCopyParagraphAtIndex(SKSummaryRef summary, CFIndex i) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern CFStringRef SKSummaryCopySentenceSummaryString(SKSummaryRef summary, CFIndex numSentences) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern CFStringRef SKSummaryCopyParagraphSummaryString(SKSummaryRef summary, CFIndex numParagraphs) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern CFIndex SKSummaryGetSentenceSummaryInfo(SKSummaryRef summary, CFIndex numSentencesInSummary, CFIndex *outRankOrderOfSentences, CFIndex *outSentenceIndexOfSentences, CFIndex *outParagraphIndexOfSentences) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern CFIndex SKSummaryGetParagraphSummaryInfo(SKSummaryRef summary, CFIndex numParagraphsInSummary, CFIndex *outRankOrderOfParagraphs, CFIndex *outParagraphIndexOfParagraphs) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Return the Core Foundation type identifier of SKSummaryRef. The system
   exports this function in 10.6 and later. */
extern CFTypeID SKSummaryGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif /* __SKSUMMARY__ */
