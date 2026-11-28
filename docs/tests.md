# Tests

`tests/qemu-run.sh RELEASE IMAGE DIR` runs `DIR/run.sh` on Mac OS X for
PowerPC in QEMU and prints its output. IMAGE is a guest disk image with
the test runner of clang-retro/dos-sdk (see `macosx/README.md` there).

These results were found with the sysroots of this SDK:

| Release | Result |
|---------|--------|
| 10.0 | A C program with a static constructor runs. |
| 10.4 | A C program with a static constructor runs. |
| 10.5 | A C program with a static constructor runs. |

There is no QEMU guest for Intel Mac OS X. The Intel files are only
checked with links.
