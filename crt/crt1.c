/*
 * __start: the C part of the start code of a program for Mac OS X 10.0 to
 * 10.4 (crt1.o). start (ppc.S, i386.S) calls it with argc, argv and envp.
 *
 * Before 10.5, the start code does these steps, in this order:
 *   1. Set NXArgc, NXArgv and environ, which libSystem reads by name.
 *   2. Call the Mach and the cthreads initializers of libSystem.
 *   3. Register the exception frames of the program for the unwinder of
 *      libgcc (__keymgr_dwarf2_register_sections).
 *   4. Make dyld call the static initializers of the program. dyld
 *      delays them for the main program until the start code asks.
 *   5. Initialize the Objective-C runtime when the program uses it.
 *   6. Register the static destructors of the program with atexit.
 *   7. Set __progname and call main. Call exit with its result.
 * Build with -DOSX_10_0 for 10.0, which has a flat namespace: there the
 * optional parts of steps 2 and 5 are common symbols that the static
 * linker binds to the libraries (ld64 -commons use_dylibs).
 */

typedef unsigned long ulong_t;

extern int main(int argc, char **argv, char **envp, char **apple);
extern void exit(int status) __attribute__((noreturn));
extern int atexit(void (*func)(void));
extern void __keymgr_dwarf2_register_sections(void);
extern void _dyld_func_lookup(const char *name, ulong_t *address);

extern int NXArgc;
extern char **NXArgv;
extern char **environ;
extern const char *__progname;

#ifdef OSX_10_0
/*
 * Common symbols. When a library defines one, the static linker binds
 * the program to that definition. The others are space in the program.
 * libSystem refers to the Mach callbacks by name.
 */
int (*mach_init_routine)(void);
int (*_cthread_init_routine)(void);
int _objcInit;
int _carbon_init;
int _cplus_init;
int receive_samples;
int catch_exception_raise;
int catch_exception_raise_state;
int catch_exception_raise_state_identity;
int clock_alarm_reply;
int do_mach_notify_dead_name;
int do_mach_notify_no_senders;
int do_mach_notify_port_deleted;
int do_mach_notify_send_once;
int do_seqnos_mach_notify_dead_name;
int do_seqnos_mach_notify_no_senders;
int do_seqnos_mach_notify_port_deleted;
int do_seqnos_mach_notify_send_once;
#else
extern int (*mach_init_routine)(void);
extern int (*_cthread_init_routine)(void);
#endif

/* Return the address of the dyld function NAME, or 0. */
static ulong_t dyld_function(const char *name)
{
	ulong_t address = 0;
	_dyld_func_lookup(name, &address);
	return address;
}

#ifndef OSX_10_0
/* Return 1 when the C string S holds the C string PART, else 0. */
static int contains(const char *s, const char *part)
{
	for (; *s; s++) {
		const char *a = s, *b = part;
		while (*a && *a == *b) {
			a++;
			b++;
		}
		if (*b == 0)
			return 1;
	}
	return 0;
}

/*
 * Call __objcInit in the loaded Objective-C runtime (libobjc), if the
 * program loaded it.
 */
static void init_objc(void)
{
	unsigned long (*image_count)(void) =
	    (unsigned long (*)(void))dyld_function("__dyld_image_count");
	const char *(*image_name)(unsigned long) =
	    (const char *(*)(unsigned long))dyld_function("__dyld_get_image_name");
	const void *(*image_header)(unsigned long) =
	    (const void *(*)(unsigned long))dyld_function("__dyld_get_image_header");
	void *(*lookup)(const void *, const char *, unsigned long) =
	    (void *(*)(const void *, const char *, unsigned long))
	    dyld_function("__dyld_NSLookupSymbolInImage");
	void *(*address_of)(void *) =
	    (void *(*)(void *))dyld_function("__dyld_NSAddressOfSymbol");
	unsigned long i, n;

	if (!image_count || !image_name || !image_header || !lookup || !address_of)
		return;
	n = image_count();
	for (i = 0; i < n; i++) {
		const char *name = image_name(i);
		void *sym;
		if (!name || !contains(name, "libobjc"))
			continue;
		/* 4: NSLOOKUPSYMBOLINIMAGE_OPTION_RETURN_ON_ERROR */
		sym = lookup(image_header(i), "__objcInit", 4);
		if (sym) {
			void (*objc_init)(void) = (void (*)(void))address_of(sym);
			if (objc_init)
				objc_init();
		}
		return;
	}
}
#endif

/* Return the part of PATH after its last "/". */
static const char *base_name(const char *path)
{
	const char *p, *last = path;
	for (p = path; *p; p++)
		if (*p == '/')
			last = p + 1;
	return last;
}

/* Initialize the process as described above, then run main. */
__attribute__((visibility("hidden"), noreturn))
void _start(int argc, char **argv, char **envp)
{
	char **apple;
	void (*func)(void);

	NXArgc = argc;
	NXArgv = argv;
	environ = envp;

	if (mach_init_routine)
		mach_init_routine();
	if (_cthread_init_routine)
		_cthread_init_routine();

	__keymgr_dwarf2_register_sections();

	func = (void (*)(void))dyld_function("__dyld_make_delayed_module_initializer_calls");
	if (func)
		func();

#ifdef OSX_10_0
	/* A common symbol that holds the first instruction of a function is
	 * not zero; one that the program holds is zero. */
	if (_objcInit)
		((void (*)(void)) & _objcInit)();
	if (_carbon_init)
		((void (*)(int, char **)) & _carbon_init)(argc, argv);
#else
	init_objc();
#endif

	func = (void (*)(void))dyld_function("__dyld_mod_term_funcs");
	if (func)
		atexit(func);

	__progname = argv[0] ? base_name(argv[0]) : "";

	for (apple = envp; *apple; apple++)
		;
	apple++;
	exit(main(argc, argv, envp, apple));
}
