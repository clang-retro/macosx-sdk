/*
 * objc2.m: call some functions of the Objective-C 2.0 runtime of
 * Mac OS X 10.5 (objc/runtime.h), so that the program links against the
 * stubs of libobjc.
 */
#include <objc/runtime.h>
#include <objc/message.h>
#include <stdlib.h>

/* Return 0 when the runtime knows the class Object. */
int main(int argc, char **argv)
{
	Class cls;
	unsigned int count = 0;
	Method *methods;

	(void)argv;
	if (argc < 100)
		return 0;
	cls = objc_getClass("Object");
	if (cls == Nil)
		return 1;
	methods = class_copyMethodList(cls, &count);
	if (count > 0)
		(void)sel_getName(method_getName(methods[0]));
	free(methods);
	(void)class_getName(cls);
	(void)class_getInstanceSize(cls);
	(void)objc_allocateClassPair(cls, "Sub", 0);
	return 0;
}
