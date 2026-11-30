/*
 * agl.c: include the AGL headers and call some of their functions, so
 * that the program links against the stubs of AGL (Mac OS X 10.0 and
 * later). The block that tests MAC_OS_X_VERSION_MIN_REQUIRED uses the
 * pixel buffers of 10.3.
 */
#include <AGL/agl.h>
#include <AGL/aglRenderers.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	GLint attribs[] = {AGL_RGBA, AGL_DOUBLEBUFFER, AGL_DEPTH_SIZE, 16, AGL_NONE};
	GLint major = 0, minor = 0;
	AGLPixelFormat pix;
	AGLContext ctx;

	aglGetVersion(&major, &minor);
	pix = aglChoosePixelFormat(NULL, 0, attribs);
	if (pix == NULL)
		return aglGetError() == AGL_NO_ERROR ? 0 : (aglErrorString(aglGetError()) == NULL);
	ctx = aglCreateContext(pix, NULL);
	aglDestroyPixelFormat(pix);
	if (ctx == NULL)
		return 0;
	aglSetCurrentContext(ctx);
	aglSwapBuffers(ctx);
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
	{
		AGLPbuffer pb;
		if (aglCreatePBuffer(64, 64, GL_TEXTURE_2D, GL_RGBA, 0, &pb))
			aglDestroyPBuffer(pb);
	}
#endif
	aglSetCurrentContext(NULL);
	aglDestroyContext(ctx);
	return 0;
}
