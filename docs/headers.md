# The headers

The headers come from two sources:

- The Darwin open source projects of Mac OS X 10.4 (Apple Public Source
  License and BSD licenses). These give the C library, the kernel, Mach,
  the Objective-C runtime and CoreFoundation headers.
- Headers that we wrote. These give Foundation and the small files in
  `headers/own/`.

The generated headers are in `include/` and
`frameworks/CoreFoundation.framework/Headers/`. They are kept in the
repository, so you do not need the Darwin sources to build a sysroot.

## Making the headers again

Do these steps:

1. Get the Darwin sources:

       tools/fetch-sources.sh build/src

   The script clones each tag of `headers/sources` from
   <https://github.com/apple-oss-distributions>.

2. Build MIG (the Mach interface generator):

       tools/build-migcom.sh build/src/bootstrap_cmds-60 build/src/xnu-792.25.20 build/migcom

3. Install the headers:

       python3 tools/install-headers.py build/src include

`clang` must be on `PATH`. The script uses it as the C preprocessor
for MIG.

## The files that control the headers

| File | Contents |
|------|----------|
| `headers/sources` | The Darwin projects and their tags. |
| `headers/darwin.manifest` | One row for each header: the destination in `include/`, the source file, and the change to make (`copy`, `striplibc` or `xnu`). |
| `headers/mig.list` | The Mach interface headers to make with MIG, and the `.defs` file of each. |
| `headers/own/` | Headers that we wrote. The script copies them into `include/`. |

The changes are these:

- `copy`: the file is not changed.
- `striplibc`: the `//Begin-Libc` to `//End-Libc` blocks are removed,
  as the Libc build does.
- `xnu`: the kernel-only and private blocks are removed with
  `tools/unifdef.py`, as the xnu build does. The script removes only
  blocks with simple conditions, as the `unifdef` of Darwin did.

A changed file starts with a notice that gives the change and its date.
The Apple Public Source License tells us to do this.

## Foundation

The Foundation headers in `frameworks/Foundation.framework/Headers/`
were written for this SDK from the published Foundation programming
interface. No text was taken from Apple's headers. They hold the common
classes: `NSObject`, `NSString`, `NSArray`, `NSDictionary`, `NSSet`,
`NSValue`, `NSNumber`, `NSData`, `NSDate`, `NSNull`, `NSException`,
`NSAutoreleasePool` and `NSEnumerator`.

`NS_DURING` puts an `NSHandler2` record on the stack. The record starts
with a `jmp_buf`. Foundation reads the exception from the word after the
`jmp_buf`, so do not change the start of the record.

Foundation of 10.0 to 10.4 uses `unsigned int` for counts and indexes.
`NSInteger` and `NSUInteger` (from 10.5) are `int` and `unsigned int` on
all releases.
