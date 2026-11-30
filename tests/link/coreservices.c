/*
 * coreservices.c: include the umbrella header of Core Services and call
 * some functions of Search Kit (10.3), Metadata (10.4), the Web Services
 * Core, the system sounds, Open Transport, the AVL trees, the folder
 * notifications, FSEvents (10.5) and Dictionary Services (10.5), so that
 * the program links against the stubs of each release from 10.2.
 */
#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

/* The AVL trees and Open Transport are not in the x86_64 libraries of
 * Mac OS X 10.6. */
#if !__LP64__
/* Compare two items of the AVL tree: the items are SInt32 values. */
static SInt32 compare(AVLTreePtr tree, const void *i1, const void *i2, AVLNodeType type)
{
	(void)tree;
	(void)type;
	return *(const SInt32 *)i1 - *(const SInt32 *)i2;
}

/* Return the size of an item of the AVL tree. */
static UInt32 itemsize(AVLTreePtr tree, const void *item)
{
	(void)tree;
	(void)item;
	return sizeof(SInt32);
}
#endif

/* The exports of 10.4 for Intel have no WebServicesCore framework. */
#if defined(__i386__) && MAC_OS_X_VERSION_MIN_REQUIRED < 1050
#define HAVE_WS 0
#else
#define HAVE_WS 1
#endif

/* Functions that the program does not call, but must link. */
static void *volatile linked[] = {
	(void *)SystemSoundPlay, (void *)KCAddCallback, (void *)FNSubscribe,
#if !__LP64__
	(void *)OTOpenEndpointInContext,
#endif
#if HAVE_WS
	(void *)WSMethodInvocationInvoke,
#endif
};

/* Return 0 when every call gives the expected result. */
int main(void)
{
#if !__LP64__
	AVLTreePtr tree = NULL;
	AVLCompareItemsUPP cmp = NewAVLCompareItemsUPP(compare);
	AVLItemSizeUPP size = NewAVLItemSizeUPP(itemsize);
#endif
	SInt32 item = 7;
	UInt32 count = 0;
	SInt8 byte = 1;
#if HAVE_WS
	CFURLRef url;
	WSMethodInvocationRef inv;
#endif

	(void)linked;
#if !__LP64__
	if (AVLInit(0, cmp, size, NULL, NULL, &tree) == noErr) {
		AVLInsert(tree, &item);
		AVLCount(tree, &count);
		AVLDispose(&tree, kLeftToRight);
	}
	DisposeAVLCompareItemsUPP(cmp);
	DisposeAVLItemSizeUPP(size);
	if (OTAtomicAdd8(2, &byte) != 3)
		return 1;
#else
	(void)item;
	(void)count;
	(void)byte;
#endif

#if HAVE_WS
	url = CFURLCreateWithString(NULL, CFSTR("http://localhost/RPC2"), NULL);
	inv = WSMethodInvocationCreate(url, CFSTR("test.method"), kWSXMLRPCProtocol);
	if (inv != NULL)
		CFRelease(inv);
	if (url != NULL)
		CFRelease(url);
#endif

#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
	{
		CFMutableDataRef data = CFDataCreateMutable(NULL, 0);
		SKIndexRef index = SKIndexCreateWithMutableData(data, CFSTR("test"), kSKIndexInverted, NULL);
		if (index != NULL)
			CFRelease(index);
		CFRelease(data);
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		MDQueryRef query = MDQueryCreate(NULL, CFSTR("kMDItemFSName == 'x'"), NULL, NULL);
		SKSummaryRef summary = SKSummaryCreateWithString(CFSTR("One sentence. Two sentences."));
		if (query != NULL)
			CFRelease(query);
		if (summary != NULL)
			CFRelease(summary);
		if (kMDItemTitle == NULL)
			return 2;
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	{
		CFRange r = DCSGetTermRangeInString(NULL, CFSTR("hello world"), 0);
		(void)r;
		(void)FSEventsGetCurrentEventId();
	}
#endif
	return count == 1 ? 0 : 3;
}
