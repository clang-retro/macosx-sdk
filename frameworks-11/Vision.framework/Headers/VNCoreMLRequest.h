/*
 * VNCoreMLRequest.h: run a Core ML model on an image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNRequest.h>
#import <CoreML/CoreML.h>

/* A Core ML model that Vision can use. */
@interface VNCoreMLModel : NSObject
+ (instancetype)modelForMLModel:(MLModel *)model error:(NSError **)error;
- (instancetype)init UNAVAILABLE_ATTRIBUTE;
@end

/* The results are VNClassificationObservation,
 * VNRecognizedObjectObservation, VNPixelBufferObservation or
 * VNCoreMLFeatureValueObservation objects, as the model gives. */
@interface VNCoreMLRequest : VNImageBasedRequest
@property (readonly, nonatomic, retain) VNCoreMLModel *model;
@property (nonatomic, assign) VNImageCropAndScaleOption imageCropAndScaleOption;
- (instancetype)initWithModel:(VNCoreMLModel *)model;
- (instancetype)initWithModel:(VNCoreMLModel *)model
		completionHandler:(VNRequestCompletionHandler)completionHandler;
@end
