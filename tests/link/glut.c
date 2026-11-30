/*
 * glut.c: include the GLUT, GLE (tube.h) and sphere map (glsmap.h)
 * headers and call some of their functions, so that the program links
 * against the stub of GLUT. The block that tests
 * MAC_OS_X_VERSION_MIN_REQUIRED uses a function of Mac OS X 10.3.
 */
#include <stddef.h>
#include <AvailabilityMacros.h>
#include <GLUT/glut.h>
#include <GLUT/tube.h>
#include <GLUT/glsmap.h>

/* Return 0 when the calls succeed. */
int main(void)
{
	SphereMap *smap;
	float st[2], rvec[3] = { 0.0f, 0.0f, 1.0f };

	gleSetJoinStyle(TUBE_JN_ROUND | TUBE_NORM_EDGE);
	gleSetNumSlices(20);
	if (gleGetNumSlices() != 20)
		return 1;
	smap = smapCreateSphereMap(NULL);
	if (smap != NULL) {
		smapSetFlags(smap, SMAP_GENERATE_MIPMAPS);
		smapSetNearFar(smap, 1.0f, 100.0f);
		smapDestroySphereMap(smap);
	}
	(void)smapRvecToSt(rvec, st);
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
	if (glutGet(GLUT_WINDOW_WIDTH) < 0)
		glutSurfaceTexture(GL_TEXTURE_2D, GL_RGBA, 0);
#endif
	return 0;
}
