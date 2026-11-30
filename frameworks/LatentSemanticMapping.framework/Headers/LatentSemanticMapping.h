/*
 * LatentSemanticMapping.h: the Latent Semantic Mapping framework (Mac OS
 * X 10.5 and later). It puts texts into categories by a statistical map
 * of the words of training texts.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Latent Semantic Mapping documentation.
 */
#ifndef __LATENTSEMANTICMAPPING__
#define __LATENTSEMANTICMAPPING__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A map, a text and the result of an evaluation. */
typedef struct __LSMMap *LSMMapRef;
typedef struct __LSMText *LSMTextRef;
typedef struct __LSMResult *LSMResultRef;

/* A category of a map. The first category is 1. */
typedef UInt32 LSMCategory;

/* The error codes. */
enum {
	kLSMMapOutOfState = -6640,
	kLSMMapNoSuchCategory = -6641,
	kLSMMapWriteError = -6642,
	kLSMMapBadPath = -6643,
	kLSMMapBadCluster = -6644,
	kLSMMapOverflow = -6645
};

/* The flags of LSMMapCreate. */
enum {
	kLSMMapPairs = 1,
	kLSMMapTriplets = 2,
	kLSMMapHashText = 256
};

/* The flags of LSMResultCreate. */
enum {
	kLSMResultBestWords = 1
};

/* The flags of LSMMapCreateFromURL. */
enum {
	kLSMMapDiscardCounts = 1,
	kLSMMapLoadMutable = 2
};

/* The flags of LSMTextAddWords. */
enum {
	kLSMTextPreserveCase = 1,
	kLSMTextPreserveAcronyms = 2,
	kLSMTextApplySpamHeuristics = 4
};

/* The flags of LSMMapCreateClusters. */
enum {
	kLSMClusterCategories = 0,
	kLSMClusterWords = 1,
	kLSMClusterTokens = 2,
	kLSMClusterKMeans = 0,
	kLSMClusterAgglomerative = 4
};

/* Maps. */
CFTypeID LSMMapGetTypeID(void);
LSMMapRef LSMMapCreate(CFAllocatorRef alloc, CFOptionFlags flags);
void LSMMapSetProperties(LSMMapRef mapref, CFDictionaryRef properties);
CFDictionaryRef LSMMapGetProperties(LSMMapRef mapref);
/* Put a compiled map back into the training state. */
OSStatus LSMMapStartTraining(LSMMapRef mapref);
LSMCategory LSMMapAddCategory(LSMMapRef mapref);
CFIndex LSMMapGetCategoryCount(LSMMapRef mapref);
OSStatus LSMMapSetStopWords(LSMMapRef mapref, LSMTextRef textref);
OSStatus LSMMapAddText(LSMMapRef mapref, LSMTextRef textref, LSMCategory category);
OSStatus LSMMapAddTextWithWeight(LSMMapRef mapref, LSMTextRef textref, LSMCategory category,
    float weight);
/* Compile the map for evaluation. */
OSStatus LSMMapCompile(LSMMapRef mapref);
CFArrayRef LSMMapCreateClusters(CFAllocatorRef alloc, LSMMapRef mapref, CFArrayRef subset,
    CFIndex numClusters, CFOptionFlags flags);
OSStatus LSMMapApplyClusters(LSMMapRef mapref, CFArrayRef clusters);
OSStatus LSMMapWriteToURL(LSMMapRef mapref, CFURLRef file, CFOptionFlags flags);
LSMMapRef LSMMapCreateFromURL(CFAllocatorRef alloc, CFURLRef file, CFOptionFlags flags);
/* Write a description of the map, or of textref in the map, for debugging. */
OSStatus LSMMapWriteToStream(LSMMapRef mapref, LSMTextRef textref, CFWriteStreamRef stream,
    CFOptionFlags options);

/* Results. */
CFTypeID LSMResultGetTypeID(void);
LSMResultRef LSMResultCreate(CFAllocatorRef alloc, LSMMapRef mapref, LSMTextRef textref,
    CFIndex numResults, CFOptionFlags flags);
CFIndex LSMResultGetCount(LSMResultRef result);
LSMCategory LSMResultGetCategory(LSMResultRef result, CFIndex n);
float LSMResultGetScore(LSMResultRef result, CFIndex n);
CFStringRef LSMResultCopyWord(LSMResultRef result, CFIndex n);
CFDataRef LSMResultCopyToken(LSMResultRef result, CFIndex n);
CFArrayRef LSMResultCopyWordCluster(LSMResultRef result, CFIndex n);
CFArrayRef LSMResultCopyTokenCluster(LSMResultRef result, CFIndex n);

/* Texts. */
CFTypeID LSMTextGetTypeID(void);
LSMTextRef LSMTextCreate(CFAllocatorRef alloc, LSMMapRef mapref);
OSStatus LSMTextAddWord(LSMTextRef textref, CFStringRef word);
OSStatus LSMTextAddWords(LSMTextRef textref, CFStringRef words, CFLocaleRef locale,
    CFOptionFlags flags);
OSStatus LSMTextAddToken(LSMTextRef textref, CFDataRef token);

#ifdef __cplusplus
}
#endif

#endif /* __LATENTSEMANTICMAPPING__ */
