/*
 * MLExport.h: the linkage macro of Core ML.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#ifndef MLExport_h
#define MLExport_h

#ifdef __cplusplus
#define ML_EXPORT extern "C"
#else
#define ML_EXPORT extern
#endif

#endif
