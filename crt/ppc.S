/*
 * Start code and dynamic linker glue for 32-bit PowerPC Mac OS X.
 *
 * Make one object with one of these macros:
 *   CRT1      the start code of a program for 10.0 to 10.4 (crt1.o).
 *             It calls __start (crt1.c).
 *   CRT1_105  the start code of a program for 10.5 (crt1.10.5.o).
 *   DYLIB     the glue of a dynamic library (dylib1.o, dylib1.10.5.o).
 *   BUNDLE    the glue of a bundle (bundle1.o).
 * With CRT1, also set OSX_10_0 for 10.0.
 *
 * The glue has three parts:
 *   - the __DATA,__dyld section. dyld writes the address of its lazy
 *     binding entry point into word 0 and the address of its function
 *     lookup entry point into word 1 when it loads the image.
 *   - dyld_stub_binding_helper. The lazy pointers of the image point to
 *     it until dyld binds them. On entry, r11 holds the address of the
 *     lazy pointer. It puts the address of the Mach-O header of the
 *     image into r12 and jumps to the lazy binding entry point of dyld.
 *   - __dyld_func_lookup(name, address). It jumps to the function lookup
 *     entry point of dyld.
 */

#if defined(CRT1) || defined(CRT1_105)
#define MH_HEADER __mh_execute_header
#elif defined(DYLIB)
#define MH_HEADER __mh_dylib_header
#else
#define MH_HEADER __mh_bundle_header
#endif

#if defined(CRT1) || defined(CRT1_105)
/*
 * start: the entry point of the program. The kernel starts the program
 * with r1 pointing to argc, followed by the argv pointers, a null, the
 * envp pointers, a null and the "apple" pointers.
 */
	.text
	.globl	start
	.align	2
start:
	mr	r26,r1		/* r26 = address of argc */
	subi	r1,r1,4
	clrrwi	r1,r1,5		/* align the stack to 32 bytes */
	li	r0,0
	stw	r0,0(r1)	/* end the back chain */
	stwu	r1,-64(r1)
	lwz	r3,0(r26)	/* r3 = argc */
	addi	r4,r26,4	/* r4 = argv */
	addi	r27,r3,1
	slwi	r27,r27,2
	add	r5,r4,r27	/* r5 = envp */
#if defined(CRT1_105)
	mr	r6,r5		/* r6 = apple: the word after the null of envp */
1:	lwz	r0,0(r6)
	addi	r6,r6,4
	cmpwi	r0,0
	bne	1b
	bl	_main
	b	_exit
#else
	bl	__start
	trap
#endif
#endif

/*
 * dyld_stub_binding_helper: see above. It keeps LR, r11 and the
 * argument registers.
 */
	.text
	.private_extern dyld_stub_binding_helper
	.align	2
dyld_stub_binding_helper:
	mflr	r0
	bcl	20,31,L_helper_base
L_helper_base:
	mflr	r12
	mtlr	r0
	mr	r0,r12
	addis	r12,r12,ha16(dyld_lazy_symbol_binding_entry_point-L_helper_base)
	lwz	r12,lo16(dyld_lazy_symbol_binding_entry_point-L_helper_base)(r12)
	mtctr	r12
	mr	r12,r0
	addis	r12,r12,ha16(dyld__mach_header-L_helper_base)
	lwz	r12,lo16(dyld__mach_header-L_helper_base)(r12)
	bctr

/*
 * __dyld_func_lookup(const char *name, void **address): ask dyld for the
 * address of one of its functions.
 */
	.private_extern __dyld_func_lookup
	.align	2
__dyld_func_lookup:
	mflr	r0
	bcl	20,31,L_lookup_base
L_lookup_base:
	mflr	r11
	mtlr	r0
	addis	r11,r11,ha16(dyld_func_lookup_pointer-L_lookup_base)
	lwz	r11,lo16(dyld_func_lookup_pointer-L_lookup_base)(r11)
	mtctr	r11
	bctr

	.data
	.align	2
dyld__mach_header:
	.long	MH_HEADER

#if defined(CRT1) || defined(CRT1_105)
/* The program variables. libSystem reads them by name before 10.5. */
	.globl	_NXArgc
	.globl	_NXArgv
	.globl	_environ
	.globl	___progname
	.desc	_NXArgc, 0x10	/* REFERENCED_DYNAMICALLY */
	.desc	_NXArgv, 0x10
	.desc	_environ, 0x10
	.desc	___progname, 0x10
	.align	2
_NXArgc:
	.long	0
_NXArgv:
	.long	0
_environ:
	.long	0
___progname:
	.long	L_empty
	.cstring
L_empty:
	.asciz	""
#endif

	.section __DATA,__dyld,regular
	.align	2
dyld_lazy_symbol_binding_entry_point:
#if defined(CRT1_105) || (defined(DYLIB) && defined(OSX_10_5))
	.long	0x8fe01000
dyld_func_lookup_pointer:
	.long	0x8fe01008
#else
	.long	0
dyld_func_lookup_pointer:
	.long	0
#endif
#if defined(CRT1_105)
	/* The program variables of 10.5 (struct ProgramVars). */
	.long	__mh_execute_header
	.long	_NXArgc
	.long	_NXArgv
	.long	_environ
	.long	___progname
#elif defined(CRT1) && defined(OSX_10_0)
	/* The debug words of the 10.0 dyld, then the address of the helper. */
	.long	0
	.long	0
	.long	0
	.long	dyld_stub_binding_helper
	.long	0
#endif
