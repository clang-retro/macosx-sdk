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
   does not declare. For 10.5 to 10.7, a measurement of Apple's SDK
   gives them (refer to [Parity](parity.md#measured-private-names)).
   For 10.0 to 10.4, patterns give them (refer to
   [Parity](parity.md#private-names)).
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
| 10.0 | ppc | 21032 | 14979 | 71% |
| **10.0** | all | 21032 | 14979 | **71%** |
| 10.1 | ppc | 19720 | 16135 | 81% |
| **10.1** | all | 19720 | 16135 | **81%** |
| 10.2 | ppc | 24272 | 20899 | 86% |
| **10.2** | all | 24272 | 20899 | **86%** |
| 10.3 | ppc | 30768 | 26507 | 86% |
| **10.3** | all | 30768 | 26507 | **86%** |
| 10.4 | i386 | 36362 | 32400 | 89% |
| 10.4 | ppc | 37448 | 33014 | 88% |
| **10.4** | all | 73810 | 65414 | **88%** |
| 10.5 | i386 | 40347 | 39252 | 97% |
| 10.5 | ppc | 40358 | 39246 | 97% |
| **10.5** | all | 80705 | 78498 | **97%** |
| 10.6 | i386 | 43325 | 39458 | 91% |
| 10.6 | x86_64 | 35425 | 31998 | 90% |
| **10.6** | all | 78750 | 71456 | **90%** |
| 10.7 | i386 | 45817 | 40546 | 88% |
| 10.7 | x86_64 | 37797 | 33045 | 87% |
| **10.7** | all | 83614 | 73591 | **88%** |
| **All** | all | 412671 | 367479 | **89%** |
<!-- completeness table end -->
