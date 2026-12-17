/*
 * VNRequest.h: the base classes of the requests that Vision does on
 * an image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNTypes.h>
#import <ApplicationServices/ApplicationServices.h>

@class VNRequest;

/* The block that runs when a request is complete. */
typedef void (^VNRequestCompletionHandler)(VNRequest *request, NSError *error);

@interface VNRequest : NSObject <NSCopying>
- (instancetype)init;
- (instancetype)initWithCompletionHandler:(VNRequestCompletionHandler)completionHandler;
@property (nonatomic, assign) BOOL preferBackgroundProcessing;
@property (nonatomic, assign) BOOL usesCPUOnly;
@property (readonly, copy) NSArray *results;
@property (readonly, copy) VNRequestCompletionHandler completionHandler;
@property (readwrite, assign) NSUInteger revision;
@property (class, readonly, copy) NSIndexSet *supportedRevisions;
@property (class, readonly) NSUInteger defaultRevision;
@property (class, readonly) NSUInteger currentRevision;
@end

/* A request on an image, with a region of interest. */
@interface VNImageBasedRequest : VNRequest
/* The region of interest, in normalized coordinates. */
@property (readwrite, nonatomic, assign) CGRect regionOfInterest;
@end
