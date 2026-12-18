# The start files

The start files are in `crt/`. `crt/build.sh RELEASE SYSROOT` builds
them into `SYSROOT/usr/lib`.

| File | Release | Use |
|------|---------|-----|
| `crt1.o` | all | Start code of a program for 10.0 to 10.4. |
| `crt1.10.5.o` | 10.5 and later | Start code of a program for 10.5. |
| `crt1.10.6.o` | 10.6 and later | Start code of a program for 10.6 and later (i386 and x86_64). |
| `dylib1.o`, `dylib1.10.5.o` | all, 10.5 | Glue of a dynamic library. |
| `bundle1.o` | all | Glue of a bundle. |

clang selects the file from the target release. In the 10.6 and later sysroots,
the files for older targets have only the i386 part, so a 64-bit
program must target 10.6 or later.

## Start code for 10.6

`crt1.10.6.o` (`crt/i386.S` and `crt/x86_64.S` with `CRT1_106`) has
no dyld glue: the dyld of 10.6 binds symbols without help from the
program. `start` finds argc, argv, envp and the "apple" strings, calls
`main` and gives its result to `exit`. The program variables (the
Mach-O header and the addresses of `NXArgc`, `NXArgv`, `environ` and
`__progname`) are in the `__DATA,__program_vars` section, where the
dyld of 10.6 finds them, as in Csu-79 of the Darwin sources.

## The dyld glue

Each file has the glue that dyld needs before 10.6:

- The `__DATA,__dyld` section. dyld writes the address of its lazy
  binding entry point into word 0, and the address of its function
  lookup entry point into word 1.
- `dyld_stub_binding_helper`. Each lazy pointer points to it until
  dyld binds the pointer. It gives dyld the address of the lazy pointer
  and the address of the Mach-O header of the image.
- `__dyld_func_lookup`. It calls the function lookup entry point of dyld.

For 10.0, the section also has the debug words of the 10.0 dyld and the
address of `dyld_stub_binding_helper` (7 words). For 10.5, it also has
the program variables (`struct ProgramVars`): the Mach-O header and the
addresses of `NXArgc`, `NXArgv`, `environ` and `__progname`.

## Start code before 10.5

`start` (`crt/ppc.S`, `crt/i386.S`) finds argc, argv and envp on the
stack and calls `__start` (`crt/crt1.c`). `__start` does these steps:

1. It sets `NXArgc`, `NXArgv` and `environ`. libSystem reads them by name.
2. It calls the Mach and cthreads initializers of libSystem.
3. It registers the exception frames of the program for libgcc.
4. It asks dyld to call the static initializers of the program.
5. It initializes the Objective-C runtime when the program loaded it.
6. It registers the static destructors of the program with `atexit`.
7. It sets `__progname`, calls `main` and calls `exit` with the result.

For 10.0, the optional initializers are common symbols. clang gives
ld64 `-commons use_dylibs` for 10.0, so ld64 binds these symbols to the
libraries that define them. The other common symbols are the Mach
callbacks, which the 10.0 libSystem finds by name in the program.

For 10.1 to 10.4, step 5 finds libobjc in the loaded images and calls
its `__objcInit`.

## Start code for 10.5

dyld calls the static initializers and gives the program variables to
libSystem. `start` only finds the arguments and calls `main` and `exit`.
