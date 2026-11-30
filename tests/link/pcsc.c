/*
 * pcsc.c: include the PCSC headers and open a PC/SC context, so that the
 * program links against the stubs of PCSC (Mac OS X 10.2 and later).
 */
#include <stddef.h>
#include <PCSC/winscard.h>
#include <PCSC/musclecard.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	SCARDCONTEXT context;

	if (SCardEstablishContext(SCARD_SCOPE_SYSTEM, NULL, NULL, &context) == SCARD_S_SUCCESS) {
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
		(void)SCardIsValidContext(context);
#endif
		SCardReleaseContext(context);
	}
	return 0;
}
