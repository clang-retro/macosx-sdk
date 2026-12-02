/*
 * tcltk.c: include the Tcl headers (and the Tk headers with tkMacOSX.h
 * when HAVE_TK is defined) and call some of their functions, so that the
 * program links against the stubs of Tcl and Tk.
 */
#include <tcl.h>
#ifdef HAVE_TK
#include <tk.h>
#if TK_MAJOR_VERSION == 8 && TK_MINOR_VERSION >= 5
/* tkMacOSX.h of Tk 8.5 uses TkRegion of the private header tkInt.h. */
typedef struct TkRegion_ *TkRegion;
#endif
#include <tkMacOSX.h>
#endif

/* Return 0 when the Tcl interpreter gives the expected result. */
int main(void)
{
	Tcl_Interp *interp = Tcl_CreateInterp();
	int ok;

	if (Tcl_Eval(interp, "expr {6 * 7}") != TCL_OK)
		return 1;
	ok = Tcl_GetStringResult(interp)[0] == '4';
#ifdef HAVE_TK
	if (ok && Tk_MainWindow(interp) != NULL)
		return 2;
	if (ok && Tk_MacOSXIsAppInFront())
		Tk_MacOSXTkOwnsCursor(1);
#endif
	Tcl_DeleteInterp(interp);
	return ok ? 0 : 3;
}
