# Building a sysroot

Run this command:

    PATH=/path/to/cctools-ppc/bin:$PATH ./build-sysroot.sh

The script makes one sysroot for each release in `sysroots/`:
`sysroots/macosx10.0` to `sysroots/macosx10.5`. To make only some
sysroots, give the releases: `./build-sysroot.sh 10.4 10.5`.

Each sysroot has:

- `usr/lib`: the stub libraries, the symbolic links to them and the
  start files.
- `System/Library/Frameworks`: the stub frameworks.
- `usr/include`: the headers.

## Using a sysroot

Give the sysroot to clang with `-isysroot`. Use the same release in the
target:

    clang --target=powerpc-apple-macosx10.4 -isysroot sysroots/macosx10.4 hello.c -o hello
    clang --target=i386-apple-macosx10.4 -isysroot sysroots/macosx10.4 \
      -fuse-ld=$(command -v powerpc-apple-darwin8-ld) hello.c -o hello-i386

For 10.0 to 10.3, also install the compiler helpers
(`libclang_rt.ppc_osx.a`) in the resource directory of clang. Without
them, clang links `-lcc_dynamic`, which this SDK does not have.

A program that you link with the sysroot of a release runs on that
release and on the releases after it.
