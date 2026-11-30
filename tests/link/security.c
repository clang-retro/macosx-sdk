/*
 * security.c: include the Security headers that are not in Security.h
 * (AuthSession.h, SecAsn1Coder.h and the ASN.1 template headers) and the
 * Libinfo headers of NIS, the alias, bootparams and printer databases and
 * DNSServiceDiscovery. Call some of their functions, so that the program
 * links against the stubs of Security and libSystem.
 */
#include <Security/Security.h>
#include <Security/AuthSession.h>
#include <Security/SecAsn1Coder.h>
#include <Security/asn1Templates.h>
#include <Security/X509Templates.h>
#include <Security/certExtensionTemplates.h>
#include <Security/csrTemplates.h>
#include <Security/keyTemplates.h>
#include <Security/nameTemplates.h>
#include <Security/ocspTemplates.h>
#include <Security/osKeyTemplates.h>
#include <aliasdb.h>
#include <bootparams.h>
#include <printerdb.h>
#include <rpc/rpc.h>
#include <rpcsvc/yp_prot.h>
#include <rpcsvc/ypclnt.h>
#include <DNSServiceDiscovery/DNSServiceDiscovery.h>

/* Return 0 when every call gives the expected result. */
int main(void)
{
	SecuritySessionId session;
	SessionAttributeBits bits;
	SecAsn1CoderRef coder;
	char *domain;
	int fails = 0;

	if (SessionGetInfo(callerSecuritySession, &session, &bits) != noErr)
		fails++;
	if (SecAsn1CoderCreate(&coder) == noErr)
		SecAsn1CoderRelease(coder);
	else
		fails++;
	if (kSecAsn1IntegerTemplate[0].kind == 0 || kSecAsn1SignedCertTemplate[0].kind == 0)
		fails++;
	if (yp_get_default_domain(&domain) != 0)
		domain = NULL;
	prdb_end();
	alias_endent();
	bootparams_endent();
	return fails;
}
