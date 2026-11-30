/*
 * array.h: sorted arrays of pointers, of CUPS 1.2 and later (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CUPS API documentation.
 */
#ifndef _CUPS_ARRAY_H_
#  define _CUPS_ARRAY_H_

#  include <AvailabilityMacros.h>
#  include <stdlib.h>

#  if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#    ifdef __cplusplus
extern "C" {
#    endif /* __cplusplus */

typedef struct _cups_array_s cups_array_t;
typedef int (*cups_array_func_t)(void *first, void *second, void *data);
typedef int (*cups_ahash_func_t)(void *element, void *data);

extern int		cupsArrayAdd(cups_array_t *a, void *e);
extern void		cupsArrayClear(cups_array_t *a);
extern int		cupsArrayCount(cups_array_t *a);
extern void		*cupsArrayCurrent(cups_array_t *a);
extern void		cupsArrayDelete(cups_array_t *a);
extern cups_array_t	*cupsArrayDup(cups_array_t *a);
extern void		*cupsArrayFind(cups_array_t *a, void *e);
extern void		*cupsArrayFirst(cups_array_t *a);
extern int		cupsArrayGetIndex(cups_array_t *a);
extern int		cupsArrayGetInsert(cups_array_t *a);
extern void		*cupsArrayIndex(cups_array_t *a, int n);
extern int		cupsArrayInsert(cups_array_t *a, void *e);
extern void		*cupsArrayLast(cups_array_t *a);
extern cups_array_t	*cupsArrayNew(cups_array_func_t f, void *d);
extern cups_array_t	*cupsArrayNew2(cups_array_func_t f, void *d,
			               cups_ahash_func_t h, int hsize);
extern void		*cupsArrayNext(cups_array_t *a);
extern void		*cupsArrayPrev(cups_array_t *a);
extern int		cupsArrayRemove(cups_array_t *a, void *e);
extern void		*cupsArrayRestore(cups_array_t *a);
extern int		cupsArraySave(cups_array_t *a);
extern void		*cupsArrayUserData(cups_array_t *a);

#    ifdef __cplusplus
}
#    endif /* __cplusplus */
#  endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */
#endif /* !_CUPS_ARRAY_H_ */
