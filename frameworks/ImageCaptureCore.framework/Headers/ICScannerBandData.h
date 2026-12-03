/*
 * ICScannerBandData.h: a band of a scan in memory (Mac OS X 10.7 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture Core documentation.
 */
#ifndef _IMAGECAPTURECORE_ICSCANNERBANDDATA_H
#define _IMAGECAPTURECORE_ICSCANNERBANDDATA_H

#import <ImageCaptureCore/ICScannerFunctionalUnits.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* A band of a scan. */
@interface ICScannerBandData : NSObject {
@private
	id _retro_ICScannerBandData_reserved[1];
}
/* The size of the full image in pixels. */
@property(readonly) NSUInteger fullImageWidth;
@property(readonly) NSUInteger fullImageHeight;
/* The format of the pixels. */
@property(readonly) NSUInteger bitsPerPixel;
@property(readonly) NSUInteger bitsPerComponent;
@property(readonly) NSUInteger numComponents;
@property(readonly, getter=isBigEndian) BOOL bigEndian;
@property(readonly) ICScannerPixelDataType pixelDataType;
/* The path of the ColorSync profile. */
@property(readonly, retain) NSString *colorSyncProfilePath;
/* The bytes of a row, the first row and the rows of the band. */
@property(readonly) NSUInteger bytesPerRow;
@property(readonly) NSUInteger dataStartRow;
@property(readonly) NSUInteger dataNumRows;
/* The size and the bytes of the band. */
@property(readonly) NSUInteger dataSize;
@property(readonly, retain) NSData *dataBuffer;
@end

#endif

#endif /* _IMAGECAPTURECORE_ICSCANNERBANDDATA_H */
