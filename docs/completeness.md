# Completeness

The completeness tells how much of the interface of Apple's SDK this SDK
has, for each release of Mac OS X. The README gives the total for all
releases.

## What we measure

The stub libraries have the full interface of each public framework and
library of the system (`exports/`). Thus the completeness measures the
headers.

For each release and each architecture, `tools/parity.py` does these
steps:

1. It reads the export file of the release and the architecture.
2. It collects the C functions, the variables and the Objective-C
   classes that each public framework and library exports.
3. It removes the private names. These are the names that Apple's SDK
   does not declare. For each release, a measurement of Apple's SDK
   gives them (refer to [Parity](parity.md#measured-private-names)).
4. It preprocesses the headers of each framework and library with clang,
   for the release and the architecture, and counts the names that the
   headers declare.

The completeness is:

    completeness = declared public names / all public names

The result is a whole percentage, rounded down.

- The completeness of a release adds the names of all of its
  architectures.
- The total adds the names of all releases and all architectures.

A program that uses only declared names builds with this SDK. The
measure does not examine types, constants, macros or structure sizes.
Other checks examine them (refer to [Tests](tests.md)).

## How to measure

You need clang from clang-retro/llvm and Python 3. You do not need a
built sysroot.

    python3 tools/completeness.py --clang path/to/clang
    python3 tools/completeness.py --clang path/to/clang --update

`--update` writes the table below and the total in `README.md`. Do this
step after you add or change headers.

For the names that are missing in one framework, use:

    python3 tools/parity.py --clang path/to/clang --release 10.7 --arch x86_64 --missing AppKit

## Headers of each release

The script uses the same headers as `build-sysroot.sh`:

- Mac OS X 10.0 to 10.5 use `include/` and `frameworks/`.
- Mac OS X 10.6 uses `include/`, then `include-10.6/` over it.
- Mac OS X 10.7 uses `include/`, then `include-10.6/` and
  `include-10.7/` over it. The headers of
  `headers/darwin-10.7.removed` are removed.

## Results

<!-- completeness table start -->
| Release | Architecture | Public names | Declared | Completeness |
| --- | --- | ---: | ---: | ---: |
| 10.0 | ppc | 15554 | 15552 | 99% |
| **10.0** | all | 15554 | 15552 | **99%** |
| 10.1 | ppc | 17024 | 17024 | 100% |
| **10.1** | all | 17024 | 17024 | **100%** |
| 10.2 | ppc | 21477 | 21477 | 100% |
| **10.2** | all | 21477 | 21477 | **100%** |
| 10.3 | ppc | 27884 | 27884 | 100% |
| **10.3** | all | 27884 | 27884 | **100%** |
| 10.4 | i386 | 33954 | 33811 | 99% |
| 10.4 | ppc | 34620 | 34475 | 99% |
| **10.4** | all | 68574 | 68286 | **99%** |
| 10.5 | i386 | 40373 | 40039 | 99% |
| 10.5 | ppc | 40384 | 40046 | 99% |
| **10.5** | all | 80757 | 80085 | **99%** |
| 10.6 | i386 | 43110 | 42782 | 99% |
| 10.6 | x86_64 | 35217 | 34948 | 99% |
| **10.6** | all | 78327 | 77730 | **99%** |
| 10.7 | i386 | 45594 | 45188 | 99% |
| 10.7 | x86_64 | 37563 | 37281 | 99% |
| **10.7** | all | 83157 | 82469 | **99%** |
| 10.8 | i386 | 44809 | 44122 | 98% |
| 10.8 | x86_64 | 36806 | 36277 | 98% |
| **10.8** | all | 81615 | 80399 | **98%** |
| 10.9 | i386 | 45183 | 43811 | 96% |
| 10.9 | x86_64 | 37769 | 36593 | 96% |
| **10.9** | all | 82952 | 80404 | **96%** |
| 10.10 | i386 | 45464 | 43112 | 94% |
| 10.10 | x86_64 | 38128 | 35984 | 94% |
| **10.10** | all | 83592 | 79096 | **94%** |
| 10.11 | i386 | 42746 | 40068 | 93% |
| 10.11 | x86_64 | 35740 | 33186 | 92% |
| **10.11** | all | 78486 | 73254 | **93%** |
| 10.12 | i386 | 44212 | 39687 | 89% |
| 10.12 | x86_64 | 37290 | 32937 | 88% |
| **10.12** | all | 81502 | 72624 | **89%** |
| 10.13 | i386 | 44437 | 39368 | 88% |
| 10.13 | x86_64 | 37692 | 32776 | 86% |
| **10.13** | all | 82129 | 72144 | **87%** |
| 10.14 | x86_64 | 37932 | 32792 | 86% |
| **10.14** | all | 37932 | 32792 | **86%** |
| 10.15 | x86_64 | 39198 | 32652 | 83% |
| **10.15** | all | 39198 | 32652 | **83%** |
| **All** | all | 960160 | 913872 | **95%** |
<!-- completeness table end -->
