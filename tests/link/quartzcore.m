/*
 * quartzcore.m: include the Quartz Core umbrella header in Objective-C
 * and use the Core Image classes and constants (10.4 and later) and,
 * for 10.5, Core Animation, so that the program links against the
 * stubs of the Quartz Core framework.
 */
#import <Foundation/Foundation.h>
#import <QuartzCore/QuartzCore.h>

/* Return 0 when the filter gives an output image. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	CIImage *image = [CIImage imageWithColor:[CIColor colorWithRed:1.0f green:0.5f blue:0.0f]];
	CIFilter *filter = [CIFilter filterWithName:@"CIGaussianBlur"];
	CIVector *v = [CIVector vectorWithX:1.0f Y:2.0f];
	NSArray *names = [CIFilter filterNamesInCategory:kCICategoryBlur];
	int status = 0;

	[filter setDefaults];
	[filter setValue:image forKey:@"inputImage"];
	if ([filter valueForKey:@"outputImage"] == nil)
		status = 1;
	(void)[CIFilterShape shapeWithRect:CGRectMake(0, 0, 8, 8)];
	(void)[CIImageAccumulator imageAccumulatorWithExtent:CGRectMake(0, 0, 8, 8) format:kCIFormatARGB8];
	(void)[CISampler samplerWithImage:image];
	(void)[CIKernel kernelsWithString:@"kernel vec4 k(sampler s) { return sample(s, samplerCoord(s)); }"];
	[CIPlugIn loadAllPlugIns];
	(void)[CIContext contextWithCGContext:NULL options:[NSDictionary dictionaryWithObject:kCIAttributeTypeAngle
	                                                                              forKey:kCIAttributeType]];
	(void)v;
	(void)names;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	{
		CALayer *layer = [CALayer layer];
		CABasicAnimation *anim = [CABasicAnimation animationWithKeyPath:@"opacity"];
		CATransform3D t = CATransform3DMakeRotation(0.5f, 0, 0, 1);

		[anim setTimingFunction:[CAMediaTimingFunction functionWithName:kCAMediaTimingFunctionEaseIn]];
		[layer setContentsGravity:kCAGravityResizeAspect];
		[layer setTransform:CATransform3DConcat(t, CATransform3DIdentity)];
		[layer addAnimation:anim forKey:@"fade"];
		[CATransaction begin];
		[CATransaction setValue:[NSNumber numberWithBool:YES] forKey:kCATransactionDisableActions];
		[layer addSublayer:[CATextLayer layer]];
		[layer setLayoutManager:[CAConstraintLayoutManager layoutManager]];
		[CATransaction commit];
		if (CACurrentMediaTime() < 0 || !CATransform3DIsAffine(t))
			status = 2;
		(void)[CIFilterGenerator filterGenerator];
	}
#endif
	[pool release];
	return status;
}
