/*
 * VNObservation.h: the results of the requests.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNTypes.h>
#import <ApplicationServices/ApplicationServices.h>
#import <QuartzCore/CoreVideo.h>
#import <CoreML/CoreML.h>
#include <simd/simd.h>

@class CIBarcodeDescriptor, VNFaceLandmarks2D;

/* The base class of all results. */
@interface VNObservation : NSObject <NSCopying, NSSecureCoding>
@property (readonly, copy) NSUUID *uuid;
@property (readonly) VNConfidence confidence;
@end

/* An object in the image, with its bounding box in normalized
 * coordinates. */
@interface VNDetectedObjectObservation : VNObservation
+ (instancetype)observationWithBoundingBox:(CGRect)boundingBox;
@property (readonly) CGRect boundingBox;
@end

/* A face, with its landmarks and its angles. */
@interface VNFaceObservation : VNDetectedObjectObservation
+ (instancetype)faceObservationWithRequestRevision:(NSUInteger)requestRevision
		boundingBox:(CGRect)boundingBox roll:(NSNumber *)roll yaw:(NSNumber *)yaw;
@property (readonly, retain) VNFaceLandmarks2D *landmarks;
@property (readonly, retain) NSNumber *roll;
@property (readonly, retain) NSNumber *yaw;
@end

/* A label and its confidence, from a classifier. */
@interface VNClassificationObservation : VNObservation
@property (readonly, copy) NSString *identifier;
@end

/* An object that a model found, with its labels (10.14). */
@interface VNRecognizedObjectObservation : VNDetectedObjectObservation
@property (readonly, copy) NSArray *labels;
@end

/* An output of a Core ML model that is not an image or a label. */
@interface VNCoreMLFeatureValueObservation : VNObservation
@property (readonly, copy) MLFeatureValue *featureValue;
@end

/* An image output of a request. */
@interface VNPixelBufferObservation : VNObservation
@property (readonly) CVPixelBufferRef pixelBuffer;
@end

/* A four-sided shape, with its corners in normalized coordinates. */
@interface VNRectangleObservation : VNDetectedObjectObservation
@property (readonly) CGPoint topLeft;
@property (readonly) CGPoint topRight;
@property (readonly) CGPoint bottomLeft;
@property (readonly) CGPoint bottomRight;
@end

/* A part of the image that has text, and the boxes of its characters. */
@interface VNTextObservation : VNRectangleObservation
@property (readonly, copy) NSArray *characterBoxes;
@end

/* A barcode, with its symbology and its message. */
@interface VNBarcodeObservation : VNRectangleObservation
@property (readonly, copy) VNBarcodeSymbology symbology;
@property (readonly, retain) CIBarcodeDescriptor *barcodeDescriptor;
@property (readonly, copy) NSString *payloadStringValue;
@end

/* The angle of the horizon. */
@interface VNHorizonObservation : VNObservation
@property (readonly) CGAffineTransform transform;
@property (readonly) CGFloat angle;
@end

/* The base class of the results of image registration. */
@interface VNImageAlignmentObservation : VNObservation
@end

/* A translation that aligns two images. */
@interface VNImageTranslationAlignmentObservation : VNImageAlignmentObservation
@property (readonly) CGAffineTransform alignmentTransform;
@end

/* A homography that aligns two images. */
@interface VNImageHomographicAlignmentObservation : VNImageAlignmentObservation
@property (readonly) matrix_float3x3 warpTransform;
@end
