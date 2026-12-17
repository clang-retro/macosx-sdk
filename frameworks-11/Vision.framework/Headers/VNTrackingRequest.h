/*
 * VNTrackingRequest.h: track an object or a rectangle through a
 * sequence of images.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNRequest.h>

@class VNDetectedObjectObservation, VNRectangleObservation;

/* The base class of the tracking requests. */
@interface VNTrackingRequest : VNImageBasedRequest
@property (readwrite, nonatomic, retain) VNDetectedObjectObservation *inputObservation;
@property (readwrite, nonatomic, assign) VNRequestTrackingLevel trackingLevel;
@property (readwrite, nonatomic, assign, getter=isLastFrame) BOOL lastFrame;
@end

/* Track an object. The results are VNDetectedObjectObservation objects. */
@interface VNTrackObjectRequest : VNTrackingRequest
- (instancetype)initWithDetectedObjectObservation:(VNDetectedObjectObservation *)observation;
- (instancetype)initWithDetectedObjectObservation:(VNDetectedObjectObservation *)observation
		completionHandler:(VNRequestCompletionHandler)completionHandler;
@end

/* Track a rectangle. The results are VNRectangleObservation objects. */
@interface VNTrackRectangleRequest : VNTrackingRequest
- (instancetype)initWithRectangleObservation:(VNRectangleObservation *)observation;
- (instancetype)initWithRectangleObservation:(VNRectangleObservation *)observation
		completionHandler:(VNRequestCompletionHandler)completionHandler;
@end
