/*
 * VNDetectBarcodesRequest.h: find and read barcodes in an image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNRequest.h>

/* The results are VNBarcodeObservation objects. */
@interface VNDetectBarcodesRequest : VNImageBasedRequest
@property (class, nonatomic, readonly, copy) NSArray *supportedSymbologies;
@property (readwrite, nonatomic, copy) NSArray *symbologies;
@end
