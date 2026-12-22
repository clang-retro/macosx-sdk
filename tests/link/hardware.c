/*
 * hardware.c: call some functions of the AppleTalk, DrawSprocket, Force
 * Feedback and TWAIN frameworks, so that the program links against their
 * stubs. HAVE_FF and HAVE_TWAIN select the frameworks that the release
 * has. NO_APPLETALK leaves out AppleTalk (10.9 and later), and
 * NO_DRAWSPROCKET leaves out DrawSprocket (10.14 and later).
 */
#ifndef NO_APPLETALK
#include <AppleTalk/AppleTalk.h>
#endif
#ifndef NO_DRAWSPROCKET
#include <DrawSprocket/DrawSprocket.h>
#endif
#ifdef HAVE_FF
#include <ForceFeedback/ForceFeedback.h>
#endif
#ifdef HAVE_TWAIN
#include <TWAIN/TWAIN.h>
#endif

/* Return 0. The calls are made only when argc is large. */
int main(int argc, char **argv)
{
	(void)argv;
	if (argc < 100)
		return 0;
#if !__LP64__
	/* AppleTalk and DrawSprocket are not in the x86_64 libraries of
	 * Mac OS X 10.6. */
	{
#ifndef NO_APPLETALK
		at_nvestr_t zone;
#endif
		DSpContextReference context;

#ifndef NO_APPLETALK
		zip_getmyzone(NULL, &zone);
		atp_close(-1);
#endif
		DSpStartup();
		DSpGetFirstContext(0, &context);
		DSpShutdown();
	}
#endif
#ifdef HAVE_FF
	FFIsForceFeedback(0);
	FFReleaseDevice(NULL);
#endif
#ifdef HAVE_TWAIN
	DSM_Entry(NULL, NULL, DG_CONTROL, 0, 0, NULL);
#endif
	return 0;
}
