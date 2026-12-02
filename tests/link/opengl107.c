/*
 * opengl107.c: use the OpenGL 3.2 core profile of gl3.h and the CGL
 * functions of Mac OS X 10.6 and 10.7, so that the program links
 * against the stubs of OpenGL.
 */
#include <OpenGL/OpenGL.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#include <OpenGL/gl3.h>
#else
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#endif

/* Read a library option and, on 10.7, make a vertex array object and a fence. */
int main(void)
{
	GLint cache = 0;

	(void)CGLGetGlobalOption(kCGLGOFormatCacheSize, &cache);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	{
		GLuint vao = 0;
		GLsync fence;

		glGenVertexArrays(1, &vao);
		glBindVertexArray(vao);
		fence = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
		(void)glClientWaitSync(fence, GL_SYNC_FLUSH_COMMANDS_BIT, 1000);
		glDeleteSync(fence);
		glDeleteVertexArrays(1, &vao);
	}
#else
	glClampColorARB(GL_CLAMP_VERTEX_COLOR_ARB, GL_FALSE);
#endif
	return 0;
}
