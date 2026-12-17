/*
 * VNTypes.h: the common types of Vision.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#ifndef VNTypes_h
#define VNTypes_h

#import <Vision/VNDefines.h>

/* A confidence, from 0 (no confidence) to 1 (full confidence). */
typedef float VNConfidence;

/* The aspect ratio of a rectangle: its short side over its long side. */
typedef float VNAspectRatio;

/* An angle, in degrees. */
typedef float VNDegrees;

/* The kind of a barcode. */
typedef NSString *VNBarcodeSymbology;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyAztec;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyCode39;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyCode39Checksum;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyCode39FullASCII;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyCode39FullASCIIChecksum;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyCode93;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyCode93i;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyCode128;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyDataMatrix;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyEAN8;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyEAN13;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyI2of5;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyI2of5Checksum;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyITF14;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyPDF417;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyQR;
VN_EXPORT VNBarcodeSymbology const VNBarcodeSymbologyUPCE;

/* How a request scales and crops the image for a Core ML model. */
enum {
	VNImageCropAndScaleOptionCenterCrop = 0,
	VNImageCropAndScaleOptionScaleFit = 1,
	VNImageCropAndScaleOptionScaleFill = 2
};
typedef NSUInteger VNImageCropAndScaleOption;

/* How precisely a tracking request works. */
enum {
	VNRequestTrackingLevelAccurate = 0,
	VNRequestTrackingLevelFast = 1
};
typedef NSUInteger VNRequestTrackingLevel;

#endif
