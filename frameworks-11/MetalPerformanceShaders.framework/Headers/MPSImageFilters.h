/*
 * MPSImageFilters.h: the image filters: convolution, blur, edge
 * detection, morphology, resampling, thresholds, conversion,
 * histograms, arithmetic and statistics.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Metal Performance Shaders documentation.
 */
#import <MetalPerformanceShaders/MPSImageKernel.h>

/* A convolution with a weight matrix. */
@interface MPSImageConvolution : MPSUnaryImageKernel
@property (readonly) NSUInteger kernelHeight;
@property (readonly) NSUInteger kernelWidth;
@property float bias;
- (instancetype)initWithDevice:(id <MTLDevice>)device kernelWidth:(NSUInteger)kernelWidth
		kernelHeight:(NSUInteger)kernelHeight weights:(const float *)kernelWeights;
@end

/* A Laplacian filter. */
@interface MPSImageLaplacian : MPSUnaryImageKernel
@property float bias;
@end

/* A box filter. */
@interface MPSImageBox : MPSUnaryImageKernel
@property (readonly) NSUInteger kernelHeight;
@property (readonly) NSUInteger kernelWidth;
- (instancetype)initWithDevice:(id <MTLDevice>)device kernelWidth:(NSUInteger)kernelWidth
		kernelHeight:(NSUInteger)kernelHeight;
@end

/* A tent filter. */
@interface MPSImageTent : MPSImageBox
@end

/* A Gaussian blur. */
@interface MPSImageGaussianBlur : MPSUnaryImageKernel
- (instancetype)initWithDevice:(id <MTLDevice>)device sigma:(float)sigma;
@property (readonly) float sigma;
@end

/* A Sobel edge filter. */
@interface MPSImageSobel : MPSUnaryImageKernel
- (instancetype)initWithDevice:(id <MTLDevice>)device linearGrayColorTransform:(const float *)transform;
@property (readonly) const float *colorTransform;
@end

/* A median filter. */
@interface MPSImageMedian : MPSUnaryImageKernel
@property (readonly) NSUInteger kernelDiameter;
- (instancetype)initWithDevice:(id <MTLDevice>)device kernelDiameter:(NSUInteger)kernelDiameter;
+ (NSUInteger)maxKernelDiameter;
+ (NSUInteger)minKernelDiameter;
@end

/* The maximum value in a rectangular area. */
@interface MPSImageAreaMax : MPSUnaryImageKernel
@property (readonly) NSUInteger kernelHeight;
@property (readonly) NSUInteger kernelWidth;
- (instancetype)initWithDevice:(id <MTLDevice>)device kernelWidth:(NSUInteger)kernelWidth
		kernelHeight:(NSUInteger)kernelHeight;
@end

/* The minimum value in a rectangular area. */
@interface MPSImageAreaMin : MPSImageAreaMax
@end

/* A dilation with a shaped probe. */
@interface MPSImageDilate : MPSUnaryImageKernel
@property (readonly) NSUInteger kernelHeight;
@property (readonly) NSUInteger kernelWidth;
- (instancetype)initWithDevice:(id <MTLDevice>)device kernelWidth:(NSUInteger)kernelWidth
		kernelHeight:(NSUInteger)kernelHeight values:(const float *)values;
@end

/* An erosion with a shaped probe. */
@interface MPSImageErode : MPSImageDilate
@end

/* A Lanczos resampling filter. */
@interface MPSImageLanczosScale : MPSUnaryImageKernel
@property (readonly) const MPSScaleTransform *scaleTransform;
- (void)setScaleTransform:(const MPSScaleTransform *)scaleTransform;
@end

/* A bilinear resampling filter. */
@interface MPSImageBilinearScale : MPSUnaryImageKernel
@property (readonly) const MPSScaleTransform *scaleTransform;
- (void)setScaleTransform:(const MPSScaleTransform *)scaleTransform;
@end

/* A binary threshold. */
@interface MPSImageThresholdBinary : MPSUnaryImageKernel
- (instancetype)initWithDevice:(id <MTLDevice>)device thresholdValue:(float)thresholdValue
		maximumValue:(float)maximumValue linearGrayColorTransform:(const float *)transform;
@property (readonly) float thresholdValue;
@property (readonly) float maximumValue;
@end

/* A threshold that sets the value to zero below the threshold. */
@interface MPSImageThresholdToZero : MPSUnaryImageKernel
- (instancetype)initWithDevice:(id <MTLDevice>)device thresholdValue:(float)thresholdValue
		linearGrayColorTransform:(const float *)transform;
@property (readonly) float thresholdValue;
@end

/* A conversion between color spaces and pixel formats. */
@interface MPSImageConversion : MPSUnaryImageKernel
@property (readonly) CGImageAlphaInfo sourceAlpha;
@property (readonly) CGImageAlphaInfo destinationAlpha;
- (instancetype)initWithDevice:(id <MTLDevice>)device srcAlpha:(CGImageAlphaInfo)srcAlpha
		destAlpha:(CGImageAlphaInfo)destAlpha backgroundColor:(CGFloat *)backgroundColor
		conversionInfo:(CGColorConversionInfoRef)conversionInfo;
@end

/* The properties of a histogram. */
typedef struct {
	NSUInteger numberOfHistogramEntries;
	BOOL histogramForAlpha;
	vector_float4 minPixelValue;
	vector_float4 maxPixelValue;
} MPSImageHistogramInfo;

/* A kernel that computes the histogram of an image. */
@interface MPSImageHistogram : MPSKernel
@property MTLRegion clipRectSource;
@property BOOL zeroHistogram;
@property (readonly) MPSImageHistogramInfo histogramInfo;
- (instancetype)initWithDevice:(id <MTLDevice>)device histogramInfo:(const MPSImageHistogramInfo *)histogramInfo;
- (void)encodeToCommandBuffer:(id <MTLCommandBuffer>)commandBuffer
		sourceTexture:(id <MTLTexture>)source histogram:(id <MTLBuffer>)histogram
		histogramOffset:(NSUInteger)histogramOffset;
- (size_t)histogramSizeForSourceFormat:(MTLPixelFormat)sourceFormat;
@end

/* The base class of the arithmetic kernels. */
@interface MPSImageArithmetic : MPSBinaryImageKernel
@property float primaryScale;
@property float secondaryScale;
@property float bias;
@end

/* primary + secondary. */
@interface MPSImageAdd : MPSImageArithmetic
@end

/* primary - secondary. */
@interface MPSImageSubtract : MPSImageArithmetic
@end

/* primary * secondary. */
@interface MPSImageMultiply : MPSImageArithmetic
@end

/* primary / secondary. */
@interface MPSImageDivide : MPSImageArithmetic
@end

/* The minimum and maximum value of an image. */
@interface MPSImageStatisticsMinAndMax : MPSUnaryImageKernel
@property MTLRegion clipRectSource;
@end

/* The mean of an image. */
@interface MPSImageStatisticsMean : MPSUnaryImageKernel
@property MTLRegion clipRectSource;
@end

/* The mean and the variance of an image. */
@interface MPSImageStatisticsMeanAndVariance : MPSUnaryImageKernel
@property MTLRegion clipRectSource;
@end

/* The transpose of an image. */
@interface MPSImageTranspose : MPSUnaryImageKernel
@end
