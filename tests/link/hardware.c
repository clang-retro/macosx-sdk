/*
 * hardware.c: call some functions of the AppleTalk, DrawSprocket, Force
 * Feedback and TWAIN frameworks, so that the program links against their
 * stubs. HAVE_FF and HAVE_TWAIN select the frameworks that the release
 * has.
 */
#include <AppleTalk/AppleTalk.h>
#include <DrawSprocket/DrawSprocket.h>
#ifdef HAVE_FF
#include <ForceFeedback/ForceFeedback.h>
#endif
#ifdef HAVE_TWAIN
#include <TWAIN/TWAIN.h>
#endif

/* Return 0. The calls are made only when argc is large. */
int main(int argc, char **argv)
{
	at_nvestr_t zone;
	DSpContextReference context;

	(void)argv;
	if (argc < 100)
		return 0;
	zip_getmyzone(NULL, &zone);
	atp_close(-1);
	DSpStartup();
	DSpGetFirstContext(0, &context);
	DSpShutdown();
#ifdef HAVE_FF
	FFIsForceFeedback(0);
	FFReleaseDevice(NULL);
#endif
#ifdef HAVE_TWAIN
	DSM_Entry(NULL, NULL, DG_CONTROL, 0, 0, NULL);
#endif
	return 0;
}
