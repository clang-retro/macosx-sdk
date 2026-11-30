/*
 * CATextLayer.h: a layer that draws a string (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* A text layer. The string is an NSString or an NSAttributedString. */
@interface CATextLayer : CALayer {
@private
	struct CATextLayerPrivate *_state;
}
- (id)string;
- (void)setString:(id)s;
- (CFTypeRef)font;
- (void)setFont:(CFTypeRef)f;
- (CGFloat)fontSize;
- (void)setFontSize:(CGFloat)s;
- (CGColorRef)foregroundColor;
- (void)setForegroundColor:(CGColorRef)c;
- (BOOL)isWrapped;
- (void)setWrapped:(BOOL)flag;
- (NSString *)truncationMode;
- (void)setTruncationMode:(NSString *)m;
- (NSString *)alignmentMode;
- (void)setAlignmentMode:(NSString *)m;
@end

/* The values of truncationMode and alignmentMode. */
CA_EXTERN NSString *const kCATruncationNone AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCATruncationStart AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCATruncationEnd AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCATruncationMiddle AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAAlignmentNatural AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAAlignmentLeft AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAAlignmentRight AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAAlignmentCenter AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN NSString *const kCAAlignmentJustified AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#endif
