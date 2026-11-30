/*
 * QuartzFilter.h: a Quartz filter (a ColorSync filter): a set of color,
 * image and PDF changes that apply to a Quartz context.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quartz Filters documentation.
 */
#import <Foundation/Foundation.h>
#import <ApplicationServices/ApplicationServices.h>

@interface QuartzFilter : NSObject
{
@private
	void *_privateData;
}
+ (QuartzFilter *)quartzFilterWithURL:(NSURL *)aURL;
+ (QuartzFilter *)quartzFilterWithProperties:(NSDictionary *)properties;
+ (QuartzFilter *)quartzFilterWithOutputIntents:(NSArray *)outputIntents;
- (NSDictionary *)properties;
- (NSURL *)url;
- (NSString *)localizedName;
/* Apply the filter to a context, and remove it again. */
- (BOOL)applyToContext:(CGContextRef)aContext;
- (void)removeFromContext:(CGContextRef)aContext;
@end
