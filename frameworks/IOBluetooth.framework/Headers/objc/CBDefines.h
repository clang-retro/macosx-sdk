/*
 * CBDefines.h: the export macros of the Core Bluetooth classes in
 * IOBluetooth (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#ifndef _IOBLUETOOTH_OBJC_CBDEFINES_H
#define _IOBLUETOOTH_OBJC_CBDEFINES_H

/* Declare an exported variable or function. */
#define CB_EXTERN extern __attribute__((visibility ("default")))

/* Mark an exported class. */
#define CB_EXTERN_CLASS __attribute__((visibility("default")))

#endif
