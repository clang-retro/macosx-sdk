/*
 * early101.c: call functions that only the headers of Mac OS X 10.1
 * declare (the KerberosSupport and KerberosPreferences frameworks, and
 * the internal functions of PCSC), so that the program links against
 * the Kerberos and PCSC stubs.
 */
#include <Kerberos/Kerberos.h>
#include <PCSC/winscard.h>
#include <PCSC/debuglog.h>
#include <PCSC/sys_generic.h>
#include <PCSC/winscard_msg.h>

/* Return 0. The calls are made only when argc is large. */
int main(int argc, char **argv)
{
	FSSpec src, dst;
	mach_port_t port;

	if (argc < 100)
		return 0;
	FSpDirectoryCopy(&src, &dst, NULL, NULL, 0, true, NULL);
	mach_server_init(argv[0], NULL, NULL);
	mach_lookup_server(argv[0], &port);
	KPInitializeWithDefaultKerberosLibraryPreferences(&src);
	dprintf("%s", argv[0]);
	DebugLogA(argv[0]);
	SYS_Sleep(0);
	SHMClientLock();
	WrapSHMWrite(SCARD_CONNECT, 0, 0, 0, NULL);
	return 0;
}
