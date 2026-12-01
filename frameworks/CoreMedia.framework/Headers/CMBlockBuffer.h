/*
 * CMBlockBuffer.h: a buffer of data bytes that can refer to memory
 * blocks and to other block buffers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media documentation.
 */
#ifndef CMBLOCKBUFFER_H
#define CMBLOCKBUFFER_H

#include <CoreMedia/CMBase.h>

#if defined(__cplusplus)
extern "C" {
#endif

#pragma pack(push, 4)

/* The error codes of the block buffer functions. */
enum {
	kCMBlockBufferNoErr = 0,
	kCMBlockBufferStructureAllocationFailedErr = -12700,
	kCMBlockBufferBlockAllocationFailedErr = -12701,
	kCMBlockBufferBadCustomBlockSourceErr = -12702,
	kCMBlockBufferBadOffsetParameterErr = -12703,
	kCMBlockBufferBadLengthParameterErr = -12704,
	kCMBlockBufferBadPointerParameterErr = -12705,
	kCMBlockBufferEmptyBBufErr = -12706,
	kCMBlockBufferUnallocatedBlockErr = -12707,
	kCMBlockBufferInsufficientSpaceErr = -12708
};

/* The flags of the functions that make or change a block buffer. */
enum {
	kCMBlockBufferAssureMemoryNowFlag = (1L << 0),
	kCMBlockBufferAlwaysCopyDataFlag = (1L << 1),
	kCMBlockBufferDontOptimizeDepthFlag = (1L << 2),
	kCMBlockBufferPermitEmptyReferenceFlag = (1L << 3)
};
typedef uint32_t CMBlockBufferFlags;

/* A reference to a block buffer. */
typedef struct OpaqueCMBlockBuffer *CMBlockBufferRef;

/* The callbacks that allocate and release the memory of a custom block. */
typedef struct {
	uint32_t version;
	void *(*AllocateBlock)(void *refcon, size_t sizeInBytes);
	void (*FreeBlock)(void *refcon, void *doomedMemoryBlock, size_t sizeInBytes);
	void *refCon;
} CMBlockBufferCustomBlockSource;

enum {
	kCMBlockBufferCustomBlockSourceVersion = 0
};

/* Make an empty block buffer. */
CM_EXPORT OSStatus CMBlockBufferCreateEmpty(CFAllocatorRef structureAllocator, uint32_t subBlockCapacity,
                                            CMBlockBufferFlags flags, CMBlockBufferRef *newBBufOut) CM_AVAILABLE_10_7;

/* Make a block buffer that refers to a memory block. */
CM_EXPORT OSStatus CMBlockBufferCreateWithMemoryBlock(CFAllocatorRef structureAllocator, void *memoryBlock,
                                                      size_t blockLength, CFAllocatorRef blockAllocator,
                                                      const CMBlockBufferCustomBlockSource *customBlockSource,
                                                      size_t offsetToData, size_t dataLength,
                                                      CMBlockBufferFlags flags,
                                                      CMBlockBufferRef *newBBufOut) CM_AVAILABLE_10_7;

/* Make a block buffer that refers to a range of another block buffer. */
CM_EXPORT OSStatus CMBlockBufferCreateWithBufferReference(CFAllocatorRef structureAllocator,
                                                          CMBlockBufferRef targetBuffer, size_t offsetToData,
                                                          size_t dataLength, CMBlockBufferFlags flags,
                                                          CMBlockBufferRef *newBBufOut) CM_AVAILABLE_10_7;

/* Make a block buffer with one contiguous copy of a range of another block buffer. */
CM_EXPORT OSStatus CMBlockBufferCreateContiguous(CFAllocatorRef structureAllocator, CMBlockBufferRef sourceBuffer,
                                                 CFAllocatorRef blockAllocator,
                                                 const CMBlockBufferCustomBlockSource *customBlockSource,
                                                 size_t offsetToData, size_t dataLength, CMBlockBufferFlags flags,
                                                 CMBlockBufferRef *newBBufOut) CM_AVAILABLE_10_7;

/* Return the Core Foundation type ID of block buffers. */
CM_EXPORT CFTypeID CMBlockBufferGetTypeID(void) CM_AVAILABLE_10_7;

/* Add a memory block to the end of a block buffer. */
CM_EXPORT OSStatus CMBlockBufferAppendMemoryBlock(CMBlockBufferRef theBuffer, void *memoryBlock,
                                                  size_t blockLength, CFAllocatorRef blockAllocator,
                                                  const CMBlockBufferCustomBlockSource *customBlockSource,
                                                  size_t offsetToData, size_t dataLength,
                                                  CMBlockBufferFlags flags) CM_AVAILABLE_10_7;

/* Add a reference to a range of another block buffer to the end of a block buffer. */
CM_EXPORT OSStatus CMBlockBufferAppendBufferReference(CMBlockBufferRef theBuffer, CMBlockBufferRef targetBBuf,
                                                      size_t offsetToData, size_t dataLength,
                                                      CMBlockBufferFlags flags) CM_AVAILABLE_10_7;

/* Allocate the memory blocks that a block buffer does not have yet. */
CM_EXPORT OSStatus CMBlockBufferAssureBlockMemory(CMBlockBufferRef theBuffer) CM_AVAILABLE_10_7;

/* Get a pointer to a range of data bytes; copy the bytes to TEMPORARYBLOCK if they are not contiguous. */
CM_EXPORT OSStatus CMBlockBufferAccessDataBytes(CMBlockBufferRef theBuffer, size_t offset, size_t length,
                                                void *temporaryBlock, char **returnedPointer) CM_AVAILABLE_10_7;

/* Copy a range of data bytes to a memory area. */
CM_EXPORT OSStatus CMBlockBufferCopyDataBytes(CMBlockBufferRef theSourceBuffer, size_t offsetToData,
                                              size_t dataLength, void *destination) CM_AVAILABLE_10_7;

/* Copy bytes from a memory area into a range of a block buffer. */
CM_EXPORT OSStatus CMBlockBufferReplaceDataBytes(const void *sourceBytes, CMBlockBufferRef destinationBuffer,
                                                 size_t offsetIntoDestination,
                                                 size_t dataLength) CM_AVAILABLE_10_7;

/* Set a range of a block buffer to one byte value. */
CM_EXPORT OSStatus CMBlockBufferFillDataBytes(char fillByte, CMBlockBufferRef destinationBuffer,
                                              size_t offsetIntoDestination, size_t dataLength) CM_AVAILABLE_10_7;

/* Get a pointer to the data at an offset, and the length of the contiguous data there. */
CM_EXPORT OSStatus CMBlockBufferGetDataPointer(CMBlockBufferRef theBuffer, size_t offset, size_t *lengthAtOffset,
                                               size_t *totalLength, char **dataPointer) CM_AVAILABLE_10_7;

/* Return the total number of data bytes of a block buffer. */
CM_EXPORT size_t CMBlockBufferGetDataLength(CMBlockBufferRef theBuffer) CM_AVAILABLE_10_7;

/* Return true when a range of a block buffer is in one contiguous memory area. */
CM_EXPORT Boolean CMBlockBufferIsRangeContiguous(CMBlockBufferRef theBuffer, size_t offset,
                                                 size_t length) CM_AVAILABLE_10_7;

/* Return true when a block buffer has no data. */
CM_EXPORT Boolean CMBlockBufferIsEmpty(CMBlockBufferRef theBuffer) CM_AVAILABLE_10_7;

#pragma pack(pop)

#if defined(__cplusplus)
}
#endif

#endif /* CMBLOCKBUFFER_H */
