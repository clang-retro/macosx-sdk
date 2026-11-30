/*
 * Start code and dynamic linker glue for 32-bit Intel Mac OS X (10.4 to
 * 10.6). The macros are the same as in ppc.S. CRT1_106 makes
 * crt1.10.6.o: the start code and the program variables only, because
 * the dynamic linker of 10.6 binds the symbols without glue.
 *
 * dyld_stub_binding_helper: on entry, the stack holds the address of the
 * lazy pointer. The helper pushes the address of the Mach-O header of the
 * image and jumps to the lazy binding entry point of dyld.
 */

#if defined(CRT1) || defined(CRT1_105) || defined(CRT1_106)
#define MH_HEADER __mh_execute_header
#elif defined(DYLIB)
#define MH_HEADER __mh_dylib_header
#else
#define MH_HEADER __mh_bundle_header
#endif

#if defined(CRT1) || defined(CRT1_105) || defined(CRT1_106)
/*
 * start: the entry point of the program. The kernel starts the program
 * with %esp pointing to argc, followed by the argv pointers, a null, the
 * envp pointers, a null and the "apple" pointers.
 */
	.text
	.globl	start
	.align	2
start:
	pushl	$0		/* end the frame chain */
	movl	%esp,%ebp
	andl	$-16,%esp	/* align the stack to 16 bytes */
	subl	$16,%esp
	movl	4(%ebp),%ebx	/* argc */
	movl	%ebx,0(%esp)
	leal	8(%ebp),%ecx	/* argv */
	movl	%ecx,4(%esp)
	addl	$1,%ebx
	shll	$2,%ebx
	addl	%ecx,%ebx	/* envp */
	movl	%ebx,8(%esp)
#if defined(CRT1_105) || defined(CRT1_106)
1:	movl	(%ebx),%eax	/* find apple: the word after the null of envp */
	addl	$4,%ebx
	testl	%eax,%eax
	jne	1b
	movl	%ebx,12(%esp)
	call	_main
	movl	%eax,0(%esp)
	call	_exit
#else
	call	__start
#endif
	hlt
#endif

#if !defined(CRT1_106)
	.text
	.private_extern dyld_stub_binding_helper
	.align	2
dyld_stub_binding_helper:
	call	L_helper_base
L_helper_base:
	popl	%eax
	pushl	dyld__mach_header-L_helper_base(%eax)
	movl	dyld_lazy_symbol_binding_entry_point-L_helper_base(%eax),%eax
	jmpl	*%eax

/* __dyld_func_lookup(const char *name, void **address) */
	.private_extern __dyld_func_lookup
	.align	2
__dyld_func_lookup:
	call	L_lookup_base
L_lookup_base:
	popl	%eax
	movl	dyld_func_lookup_pointer-L_lookup_base(%eax),%eax
	jmpl	*%eax

	.data
	.align	2
dyld__mach_header:
	.long	MH_HEADER
#endif

#if defined(CRT1) || defined(CRT1_105) || defined(CRT1_106)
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

#if defined(CRT1_106)
/*
 * The dynamic linker of 10.6 finds the program variables in this
 * section and sets them before the initializers of libSystem run.
 */
	.section __DATA,__program_vars,regular
	.align	2
	.long	__mh_execute_header
	.long	_NXArgc
	.long	_NXArgv
	.long	_environ
	.long	___progname
#else
	.section __DATA,__dyld,regular
	.align	2
dyld_lazy_symbol_binding_entry_point:
	.long	0x8fe01000
dyld_func_lookup_pointer:
	.long	0x8fe01008
#if defined(CRT1_105)
	.long	__mh_execute_header
	.long	_NXArgc
	.long	_NXArgv
	.long	_environ
	.long	___progname
#endif
#endif
