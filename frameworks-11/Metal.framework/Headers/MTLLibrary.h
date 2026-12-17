/*
 * MTLLibrary.h: compiled shader libraries and their functions
 * (macOS 10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal documentation.
 */
#ifndef MTLLibrary_h
#define MTLLibrary_h

#import <Metal/MTLTypes.h>

@protocol MTLDevice;

/* The kind of a shader function. */
enum {
	MTLFunctionTypeVertex = 1,
	MTLFunctionTypeFragment = 2,
	MTLFunctionTypeKernel = 3
};
typedef NSUInteger MTLFunctionType;

/* The versions of the Metal shading language. */
enum {
	MTLLanguageVersion1_1 = (1 << 16) + 1,
	MTLLanguageVersion1_2 = (1 << 16) + 2,
	MTLLanguageVersion2_0 = (2 << 16),
	MTLLanguageVersion2_1 = (2 << 16) + 1
};
typedef NSUInteger MTLLanguageVersion;

/* One function of a library. */
@protocol MTLFunction <NSObject>
@property (copy) NSString *label;
@property (readonly) id <MTLDevice> device;
@property (readonly) MTLFunctionType functionType;
@property (readonly) NSString *name;
@end

/* The options of a compilation from source. */
@interface MTLCompileOptions : NSObject <NSCopying>
@property (copy) NSDictionary *preprocessorMacros;
@property BOOL fastMathEnabled;
@property MTLLanguageVersion languageVersion;
@end

/* The error domain and codes of the library methods. */
MTL_EXTERN NSString *const MTLLibraryErrorDomain;
enum {
	MTLLibraryErrorUnsupported = 1,
	MTLLibraryErrorInternal = 2,
	MTLLibraryErrorCompileFailure = 3,
	MTLLibraryErrorCompileWarning = 4,
	MTLLibraryErrorFunctionNotFound = 5,
	MTLLibraryErrorFileNotFound = 6
};
typedef NSUInteger MTLLibraryError;

/* A set of compiled shader functions. */
@protocol MTLLibrary <NSObject>
@property (copy) NSString *label;
@property (readonly) id <MTLDevice> device;
@property (readonly) NSArray *functionNames;
/* Returns the function with NAME, or nil. */
- (id <MTLFunction>)newFunctionWithName:(NSString *)functionName;
@end

#endif
