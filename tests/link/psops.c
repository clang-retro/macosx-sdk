/*
 * psops.c: include the Display PostScript headers of AppKit and call
 * some operator functions, so that the program links against the stubs
 * of AppKit. The program does not run them: Mac OS X has no Display
 * PostScript server.
 */
#include <AppKit/psops.h>

/* Return 0. Call the functions only when the program has an argument. */
int main(int argc, char **argv)
{
	float x, y;
	int b;

	(void)argv;
	if (argc > 1) {
		PSgsave();
		PSmoveto(10.0f, 20.0f);
		PSrlineto(5.0f, 0.0f);
		PScurrentpoint(&x, &y);
		PSinfill(x, y, &b);
		PSstroke();
		PSgrestore();
		DPSgsave(DPSGetCurrentContext());
		DPSgrestore(DPSGetCurrentContext());
	}
	return 0;
}
