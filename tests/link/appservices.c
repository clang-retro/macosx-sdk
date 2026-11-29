/*
 * appservices.c: include the Carbon headers of ApplicationServices (QD,
 * AE, LaunchServices, HIServices, ATS, ColorSync, PrintCore and
 * SpeechSynthesis) and call some of their functions, so that the
 * program links against the stubs. It uses only functions of Mac OS X
 * 10.0, so that it links for each release.
 */
#include <ApplicationServices/ApplicationServices.h>

/* Return 0 when every call gives the expected result. */
int main(void)
{
	AEDesc desc;
	SInt32 value = 42;
	RgnHandle rgn;
	Rect r;
	CGrafPtr port;
	FSRef app;
	NumVersion v;
	PMPrintSession session;
	CMProfileRef prof;

	if (AECreateDesc(typeSInt32, &value, sizeof value, &desc) != noErr)
		return 1;
	AEDisposeDesc(&desc);
	rgn = NewRgn();
	SetRectRgn(rgn, 0, 0, 10, 20);
	GetRegionBounds(rgn, &r);
	DisposeRgn(rgn);
	if (r.bottom != 20 || r.right != 10)
		return 2;
	port = CreateNewPort();
	GetPortBounds(port, &r);
	DisposePort(port);
	(void)LSGetApplicationForInfo(kLSUnknownType, kLSUnknownCreator, CFSTR("txt"),
	                              kLSRolesAll, &app, NULL);
	v = SpeechManagerVersion();
	(void)v;
	(void)ATSGetGeneration();
	(void)FMGetGeneration();
	if (CMGetSystemProfile(&prof) == noErr)
		CMCloseProfile(prof);
	if (PMCreateSession(&session) == noErr)
		PMRelease(session);
#ifdef __PROCESSES__
	{
		ProcessSerialNumber psn;
		if (GetCurrentProcess(&psn) != noErr)
			return 3;
	}
#endif
	return 0;
}
