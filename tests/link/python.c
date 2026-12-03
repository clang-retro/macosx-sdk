/*
 * python.c: embed the Python interpreter of Python.framework (Python
 * 2.3 on 10.3 and 10.4, 2.5 on 10.5, 2.6 on 10.6 and 2.7 on 10.7), so
 * that the program links against the stub of Python.framework.
 */
#include <Python/Python.h>

/* Run one line of Python, and convert a number between C and Python. */
int main(void)
{
	PyObject *n;
	long v;

	Py_Initialize();
	PyRun_SimpleString("print 'hello'");
	n = PyInt_FromLong(42);
	v = PyInt_AsLong(n);
	Py_DECREF(n);
	Py_Finalize();
	return v == 42 ? 0 : 1;
}
