/*
 * Block.h: copy and release blocks (Mac OS X 10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Blocks interface of Mac OS X 10.6 and the
 * block ABI that clang documents (clang/docs/Block-ABI-Apple.rst).
 * libSystem has the functions.
 */
#ifndef _Block_H_
#define _Block_H_

#if !defined(BLOCK_EXPORT)
#   if defined(__cplusplus)
#       define BLOCK_EXPORT extern "C"
#   else
#       define BLOCK_EXPORT extern
#   endif
#endif

#include <Availability.h>
#include <TargetConditionals.h>

#if __cplusplus
extern "C" {
#endif

/* Copy a block to the heap, or add a reference to a heap block. Each
   copy must be released with Block_release. */
BLOCK_EXPORT void *_Block_copy(const void *aBlock)
    __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_2);

/* Remove a reference to a heap block. The last release frees it. */
BLOCK_EXPORT void _Block_release(const void *aBlock)
    __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_3_2);

#if __cplusplus
}
#endif

/* The type-safe forms: Block_copy returns the type of its argument. */
#define Block_copy(...) ((__typeof(__VA_ARGS__))_Block_copy((const void *)(__VA_ARGS__)))
#define Block_release(...) _Block_release((const void *)(__VA_ARGS__))

#endif /* _Block_H_ */
