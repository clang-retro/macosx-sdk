/*
 * gaps104.c: call the functions of Mac OS X 10.4 that the headers of
 * this SDK declared last (byte-range locks, UnsignedFixedMulDiv, the DVD
 * button functions and ATLU_DestroyThreadMemory), so that the program
 * links against the stubs of CoreServices, DVDPlayback and vecLib.
 */
#include <CoreServices/CoreServices.h>
#include <DVDPlayback/DVDPlayback.h>
#include <vecLib/cblas.h>

/* Return 0. The calls are made only when argc is large. */
int main(int argc, char **argv)
{
	FSRangeLockParam pb;
	UInt32 n = 0;
	CGRect rect;

	(void)argv;
	if (argc < 100)
		return 0;
	PBXLockRangeSync(&pb);
	PBXUnlockRangeSync(&pb);
	n = UnsignedFixedMulDiv(n, n, n);
	DVDGetButtoninfo(&n, &n, &n, &n, &n);
	DVDGetButtonPosition(0, &rect, &n);
	DVDGetGPRMValue(0, &n);
	ATLU_DestroyThreadMemory();
	return 0;
}
