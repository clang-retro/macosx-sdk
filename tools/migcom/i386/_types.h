/* Host shim for building migcom on Linux: the 32-bit Darwin base types. */
#ifndef _BSD_I386__TYPES_H_
#define _BSD_I386__TYPES_H_
#include <stdint.h>
#include <stddef.h>
typedef int32_t __darwin_intptr_t;
typedef uint32_t __darwin_natural_t;
typedef int __darwin_ct_rune_t;
typedef uint32_t __darwin_size_t;
typedef int32_t __darwin_ptrdiff_t;
typedef int32_t __darwin_ssize_t;
typedef long __darwin_time_t;
#endif
