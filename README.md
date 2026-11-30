# macosx-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Mac OS X](https://clang-retro.github.io/assets/brand/badges/macosx.svg)](https://github.com/clang-retro/macosx-sdk)

A redistributable SDK for Mac OS X 10.0 to 10.6, for clang from
[clang-retro/llvm](https://github.com/clang-retro/llvm). It targets
PowerPC on 10.0 to 10.5, 32-bit Intel on 10.4 to 10.6, and 64-bit Intel
on 10.6 (64-bit headers are not complete yet).

All of its files can be passed on freely. It has:

- stub libraries, made from lists of the names and versions of the
  interfaces of each release (`exports/`),
- start files (`crt1.o`, `crt1.10.5.o`, `crt1.10.6.o`, `dylib1.o`,
  `bundle1.o`) that we wrote,
- the C library, kernel, Mach, Objective-C and CoreFoundation headers
  from the Darwin open source projects,
- Foundation, AppKit, ApplicationServices, Carbon, OpenGL and GLUT headers that
  we wrote, and OpenGL headers made from the Khronos OpenGL registry.

[NOTICE.md](NOTICE.md) gives the source and license of each part.

Programs link against the stubs and run with the libraries of the
system. `./build-sysroot.sh` makes one sysroot for each release in
`sysroots/`. Use it with `clang -isysroot sysroots/macosx10.4`.

`tools/make-macos11.py` also makes a sysroot for 64-bit macOS 11 and
later (x86_64 and arm64) from these files ([docs/macos11.md](docs/macos11.md)).

See [docs/index.md](docs/index.md) for the full documentation.
