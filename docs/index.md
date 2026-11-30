# Mac OS X SDK

This SDK lets clang build programs for Mac OS X 10.0 to 10.6,
without Apple's SDKs. All of its files are free to copy and change. The
headers that we wrote are under the Apache License 2.0 with LLVM
Exceptions, the license of LLVM. Our tools, stubs and start files are
under the GNU AGPL 3.0. The headers from Darwin keep the Apple Public
Source License or BSD license in each file (see
[NOTICE.md](../NOTICE.md)).

| Release | PowerPC | 32-bit Intel | 64-bit Intel |
|---------|---------|--------------|--------------|
| 10.0 to 10.3 | yes | no (there was no Intel release) | no |
| 10.4, 10.5 | yes | yes | no |
| 10.6 | no (10.6 does not run on PowerPC) | yes | yes |

The 10.6 sysroot has the C library, kernel, Mach, blocks and Grand
Central Dispatch headers of 10.6, and the framework headers of 10.5 with
the 64-bit changes of
[The 64-bit headers of 10.6](headers.md#the-64-bit-headers-of-106).

## Contents

- [Building a sysroot](building.md)
- [The export files](exports.md)
- [The stub libraries](stubs.md)
- [The start files](crt.md)
- [The headers](headers.md)
- [The Carbon headers](carbon.md)
- [Tests](tests.md)
- [Parity with the 10.4u SDK](parity.md)
- [The macOS 11 sysroot (x86_64, arm64)](macos11.md)

## What you need

- clang from clang-retro/llvm.
- ld64 and lipo for PowerPC Mac OS X. Build them with
  `scripts/build-cctools-ppc.sh` from clang-retro/dos-sdk. The tools
  have the names `powerpc-apple-darwin8-ld` and `powerpc-apple-darwin8-lipo`.
- Python 3.
