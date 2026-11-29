/*
 * NSHFSFileTypes.h: convert between HFS file types and the file type
 * strings of Cocoa.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObjCRuntime.h>
#include <CoreFoundation/CFBase.h>

@class NSString;

/* A file type string for an HFS type code, such as @"'TEXT'". */
FOUNDATION_EXPORT NSString *NSFileTypeForHFSTypeCode(OSType hfsFileTypeCode);
/* The HFS type code of a file type string, or 0. */
FOUNDATION_EXPORT OSType NSHFSTypeCodeFromFileType(NSString *fileTypeString);
/* The HFS type of the file at a path, as a file type string. */
FOUNDATION_EXPORT NSString *NSHFSTypeOfFile(NSString *fullFilePath);
