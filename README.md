# macosx-sdk

A redistributable SDK for 32-bit Mac OS X 10.0 to 10.5, for clang from
[clang-retro/llvm](https://github.com/clang-retro/llvm). It targets
PowerPC on all releases and Intel on 10.4 and 10.5.

The SDK has no files from Apple. It has:

- stub libraries, made from lists of the names and versions of the
  interfaces of each release (`exports/`),
- start files (`crt1.o`, `dylib1.o`, `bundle1.o`) that we wrote,
- headers (work in progress).

Programs link against the stubs and run with the libraries of the
system. `./build-sysroot.sh` makes one sysroot for each release in
`sysroots/`. Use it with `clang -isysroot sysroots/macosx10.4`.

See [docs/index.md](docs/index.md) for the full documentation.
