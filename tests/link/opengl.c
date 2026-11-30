/*
 * opengl.c: include the OpenGL headers and call functions of CGL, OpenGL,
 * the extensions and GLU, so that the program links against the stubs
 * of the OpenGL framework. The blocks that test
 * MAC_OS_X_VERSION_MIN_REQUIRED call the functions of OpenGL 2.0
 * (10.4) and of 10.5.
 */
#include <stddef.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <OpenGL/glu.h>

/* Return 0 when a context can be made, 1 when no renderer is there. */
int main(void)
{
	CGLPixelFormatAttribute attribs[] = { kCGLPFAAccelerated, 0 };
	CGLPixelFormatObj pix = NULL;
	CGLContextObj ctx = NULL;
	GLint npix = 0;

	if (CGLChoosePixelFormat(attribs, &pix, &npix) != kCGLNoError || pix == NULL)
		return 1;
	if (CGLCreateContext(pix, NULL, &ctx) != kCGLNoError)
		return 1;
	CGLSetCurrentContext(ctx);
	CGLUpdateContext(ctx);
	glMatrixMode(GL_PROJECTION);
	gluPerspective(45.0, 1.0, 0.1, 10.0);
	glClear(GL_COLOR_BUFFER_BIT);
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		static const GLchar *src = "void main() { gl_FragColor = vec4(1.0); }";
		GLuint shader = glCreateShader(GL_FRAGMENT_SHADER);
		GLuint program = glCreateProgram();
		glShaderSource(shader, 1, &src, NULL);
		glCompileShader(shader);
		glAttachShader(program, shader);
		glLinkProgram(program);
		glUseProgram(program);
		glUniform1f(glGetUniformLocation(program, "x"), 1.0f);
		glFlushRenderAPPLE();
		glDeleteProgram(program);
		glDeleteShader(shader);
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	{
		GLuint fbo = 0;
		glGenFramebuffersEXT(1, &fbo);
		glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, fbo);
		glUniformMatrix2x3fv(0, 1, GL_FALSE, NULL);
		glDeleteFramebuffersEXT(1, &fbo);
		CGLRetainContext(ctx);
		CGLReleaseContext(ctx);
		(void)CGLGetPixelFormat(ctx);
	}
#endif
	glFlush();
	CGLSetCurrentContext(NULL);
	CGLDestroyContext(ctx);
	CGLDestroyPixelFormat(pix);
	return 0;
}
