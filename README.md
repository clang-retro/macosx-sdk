# macosx-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Mac OS X](https://clang-retro.github.io/assets/brand/badges/macosx.svg)](https://github.com/clang-retro/macosx-sdk)

The Mac OS X SDK lets you make programs for Mac OS X 10.0 to macOS 10.15 with
clang from [clang-retro/llvm](https://github.com/clang-retro/llvm). It
supports PowerPC on 10.0 to 10.5, 32-bit Intel on 10.4 to 10.13, and
64-bit Intel on 10.6 to 10.15. It also makes one sysroot for each
release of macOS 11 to 27, on Apple silicon (arm64) and 64-bit Intel
(x86_64) ([macOS 11 and later](docs/macos11.md)). You set the oldest
release that a program supports, and it operates on that release and
all newer ones. Programs link with stub libraries and
operate with the libraries of the system. You can redistribute all of
its files.

Completeness: 95% ([per release](docs/completeness.md))

## Quick start

Install the compiler and the Mac OS X sysroots with one command
(Linux x86_64):

```sh
curl -fsSL https://clang-retro.github.io/install.sh | sh -s -- macosx
export PATH="$HOME/.local/opt/clang-retro/bin:$PATH"
clang --target=powerpc-apple-macosx10.4 -isysroot ~/.local/opt/clang-retro/sysroots/macosx10.4/MacOSX10.4.sdk -c hello.c
```

Or use the Docker image (any host that runs Docker):

```sh
docker run --rm -v "$PWD:/src" ghcr.io/clang-retro/macosx clang --target=powerpc-apple-macosx10.4 -isysroot /opt/clang-retro/sysroots/macosx10.4/MacOSX10.4.sdk -c hello.c
```

For macOS 11 and later, give the oldest release that the program
supports. The program operates on that release and all newer ones:

```sh
clang --config=macos11.cfg -mmacos-version-min=13.0 hello.c -o hello
```

For Mac OS X, the toolchain does not have a linker. To link a program, use Apple's `ld64` from cctools. Refer to [Building](docs/building.md).

Refer to [Installing](docs/install.md) for all of the options, and to
[Building](docs/building.md) to build the sysroot yourself.

To start a CMake project, use the [CMake template](https://github.com/clang-retro/cmake-template):

```sh
cmake -B build -DCLANG_RETRO_TARGET=macos11 -DCMAKE_OSX_DEPLOYMENT_TARGET=13.0
cmake --build build
```

Refer to [Start a CMake project](docs/cmake.md).

## Documentation

Refer to [docs/index.md](docs/index.md) and
[Installing](docs/install.md).

## License

The files that we wrote are under the Apache License v2.0 with LLVM
Exceptions, the license of the LLVM Project. The headers from Darwin and
other projects keep their own licenses. Refer to [LICENSE](LICENSE),
[NOTICE.md](NOTICE.md) and [docs/license.md](docs/license.md).
