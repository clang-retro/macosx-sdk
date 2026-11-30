/*
 * Start code for 64-bit Intel Mac OS X (10.6 and later). Only CRT1_106
 * is supported: it makes crt1.10.6.o. The dynamic linker of 10.6 binds
 * the symbols without glue, thus this file has no binding helper.
 */

#if !defined(CRT1_106)
#error x86_64.S makes only crt1.10.6.o
#endif

/*
 * start: the entry point of the program. The kernel starts the program
 * with %rsp pointing to argc, followed by the argv pointers, a null, the
 * envp pointers, a null and the "apple" pointers. start calls
 * main(argc, argv, envp, apple) and gives its result to exit.
 */
	.text
	.globl	start
	.align	2
start:
	pushq	$0		/* end the frame chain */
	movq	%rsp,%rbp
	andq	$-16,%rsp	/* align the stack to 16 bytes */
	movq	8(%rbp),%rdi	/* argc */
	leaq	16(%rbp),%rsi	/* argv */
	movl	%edi,%edx
	addl	$1,%edx
	shll	$3,%edx
	addq	%rsi,%rdx	/* envp */
	movq	%rdx,%rcx
1:	movq	(%rcx),%rax	/* find apple: the word after the null of envp */
	addq	$8,%rcx
	testq	%rax,%rax
	jne	1b
	call	_main
	movl	%eax,%edi
	call	_exit
	hlt

	.data
	.globl	_NXArgc
	.globl	_NXArgv
	.globl	_environ
	.globl	___progname
	.desc	_NXArgc, 0x10	/* REFERENCED_DYNAMICALLY */
	.desc	_NXArgv, 0x10
	.desc	_environ, 0x10
	.desc	___progname, 0x10
	.align	3
_NXArgc:
	.quad	0
_NXArgv:
	.quad	0
_environ:
	.quad	0
___progname:
	.quad	L_empty
	.cstring
L_empty:
	.asciz	""

/*
 * The dynamic linker of 10.6 finds the program variables in this
 * section and sets them before the initializers of libSystem run.
 */
	.section __DATA,__program_vars,regular
	.align	3
	.quad	__mh_execute_header
	.quad	_NXArgc
	.quad	_NXArgv
	.quad	_environ
	.quad	___progname
