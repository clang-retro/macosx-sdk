/*
 * carbon.c: include the Carbon headers of Core Services (CarbonCore and
 * OSServices) and call some of their functions, so that the program
 * links against the stubs. It uses only functions of Mac OS X 10.0, so
 * that it links for each release. It also links the exception handler
 * (MachineExceptions.h) and the NSL Manager (NSLCore.h). Mac OS X 10.7
 * does not have the NSL Manager (NSL_10_6 is 0 there).
 */
#include <CoreServices/CoreServices.h>

#if !__LP64__ && MAC_OS_X_VERSION_MIN_REQUIRED < 1070
#define NSL_10_6 1
#else
#define NSL_10_6 0
#endif

#if !__LP64__
/* Do nothing; the program only needs a completion routine to make a UPP. */
static void completion(ParmBlkPtr pb)
{
	(void)pb;
}

#endif

#if NSL_10_6
/* Do nothing; the program only needs a routine to make an NSL UPP. */
static void notify(NSLClientAsyncInfo *info)
{
	(void)info;
}
#endif

#if !__LP64__
/* Functions that the program does not call, but must link. */
static void *volatile linked[] = {
	(void *)InstallExceptionHandler,
#if NSL_10_6
	(void *)NSLOpenNavigationAPI, (void *)NSLPrepareRequest,
	(void *)NSLStartServicesLookup,
#endif
};
#endif

/* Return 0 when every call gives the expected result. */
int main(void)
{
	SInt32 response = 0;
	Handle h;
	FSRef ref;
	UInt8 path[1024];
	Boolean isDir = false, equal = false;
	SInt32 order = 0;
	UniChar a[] = { 'a', 'b' }, b[] = { 'A', 'B' };
	Nanoseconds ns;
#if !__LP64__
	IOCompletionUPP upp;
#endif

	if (Gestalt(gestaltSystemVersion, &response) != noErr)
		return 1;
	h = NewHandle(16);
	if (h == NULL || GetHandleSize(h) != 16)
		return 2;
	DisposeHandle(h);
	if (FSPathMakeRef((const UInt8 *)"/", &ref, &isDir) != noErr || !isDir)
		return 3;
	if (FSRefMakePath(&ref, path, sizeof path) != noErr)
		return 4;
	UCCompareTextDefault(kUCCollateStandardOptions | kUCCollateCaseInsensitiveMask,
	                     a, 2, b, 2, &equal, &order);
	ns = AbsoluteToNanoseconds(UpTime());
	(void)ns;
#if !__LP64__
	/* The File Manager UPPs and NSL are not in the x86_64 libraries of
	 * Mac OS X 10.6. */
	upp = NewIOCompletionUPP(completion);
	DisposeIOCompletionUPP(upp);
#if NSL_10_6
	DisposeNSLClientNotifyUPP(NewNSLClientNotifyUPP(notify));
	(void)NSLLibraryVersion();
#endif
	(void)linked;
#endif
	(void)sizeof(ExceptionInformation);
	return S64Compare(S64Add(S64Set(1), S64Set(2)), S64Set(3)) == 0 && equal ? 0 : 5;
}
