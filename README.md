# macosx-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Mac OS X](https://clang-retro.github.io/assets/brand/badges/macosx.svg)](https://github.com/clang-retro/macosx-sdk)

The Mac OS X SDK lets you make programs for Mac OS X 10.0 to macOS 10.15,
and for macOS 11 and later, with clang from
[clang-retro/llvm](https://github.com/clang-retro/llvm). It supports
PowerPC, 32-bit and 64-bit Intel, and Apple silicon. You set the oldest
release that a program supports. The program then operates on that
release and on all newer releases. Programs link with stub libraries. You can
redistribute all of the files.

Completeness: 95% ([per release](docs/completeness.md))

## Get started

- [Install the compiler and the SDK](docs/install.md). One command
  installs them on Linux. A Docker image is also available.
- [Link programs for Mac OS X](docs/building.md).
- [Make programs for macOS 11 and later](docs/macos11.md).
- [Start a CMake project](docs/cmake.md).

## Documentation

- [All documentation](docs/index.md)
- [Completeness](docs/completeness.md)

## License

The files that we wrote are under the Apache License v2.0 with LLVM
Exceptions, the license of the LLVM Project. The headers from Darwin and
other projects keep their own licenses. Refer to [LICENSE](LICENSE),
[NOTICE.md](NOTICE.md) and [docs/license.md](docs/license.md).
