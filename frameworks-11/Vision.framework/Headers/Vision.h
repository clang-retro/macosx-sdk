/*
 * Vision.h: the umbrella header of Vision (macOS 10.13 and later).
 * Vision finds faces, rectangles, barcodes, text and the horizon in
 * images, tracks objects in video, aligns images, and runs Core ML
 * models on images.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNDefines.h>
#import <Vision/VNTypes.h>
#import <Vision/VNError.h>
#import <Vision/VNUtils.h>
#import <Vision/VNFaceLandmarks.h>
#import <Vision/VNObservation.h>
#import <Vision/VNRequest.h>
#import <Vision/VNDetectFaceRectanglesRequest.h>
#import <Vision/VNDetectFaceLandmarksRequest.h>
#import <Vision/VNDetectRectanglesRequest.h>
#import <Vision/VNDetectBarcodesRequest.h>
#import <Vision/VNDetectTextRectanglesRequest.h>
#import <Vision/VNDetectHorizonRequest.h>
#import <Vision/VNCoreMLRequest.h>
#import <Vision/VNTrackingRequest.h>
#import <Vision/VNTargetedImageRequest.h>
#import <Vision/VNImageRegistrationRequest.h>
#import <Vision/VNRequestHandler.h>
