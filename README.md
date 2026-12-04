# macosx-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Mac OS X](https://clang-retro.github.io/assets/brand/badges/macosx.svg)](https://github.com/clang-retro/macosx-sdk)

The Mac OS X SDK lets you make programs for Mac OS X 10.0 to 10.7 with
clang from [clang-retro/llvm](https://github.com/clang-retro/llvm). It
supports PowerPC on 10.0 to 10.5, 32-bit Intel on 10.4 to 10.7, and
64-bit Intel on 10.6 and 10.7. Programs link with stub libraries and operate with
the libraries of the system. You can redistribute all of its files.

Completeness: 99% ([per release](docs/completeness.md))

## Quick start

`./build-sysroot.sh` makes one sysroot for each release in `sysroots/`.
Then compile a program:

    clang -isysroot sysroots/macosx10.4 hello.c -o hello

`tools/make-macos11.py` also makes a sysroot for 64-bit macOS 11 and
later. Refer to [docs/macos11.md](docs/macos11.md).

## Documentation

Refer to [docs/index.md](docs/index.md).

## License

The files that we wrote are under the Apache License v2.0 with LLVM
Exceptions, the license of the LLVM Project. The headers from Darwin and
other projects keep their own licenses. Refer to [LICENSE](LICENSE),
[NOTICE.md](NOTICE.md) and [docs/license.md](docs/license.md).
