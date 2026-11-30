/*
 * ISyncUIHelper.h: the protocol of the schema helper that tells the
 * conflict resolver how to show records (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Sync Services documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/*
 * The schema names the class of its helper. The conflict resolver calls
 * the methods that the helper implements.
 */
@protocol ISyncUIHelper <NSObject>
@optional
/* Return a short text that identifies the record. */
- (NSAttributedString *)attributedStringForIdentityPropertiesWithNames:(NSArray *)propertyNames inRecord:(NSDictionary *)record;
/* Return the text of some properties of a record, for a comparison with another record. */
- (NSAttributedString *)attributedStringForPropertiesWithNames:(NSArray *)propertyNames inRecord:(NSDictionary *)record comparisonRecord:(NSDictionary *)comparisonRecord firstLineAttributes:(NSDictionary *)firstLineAttributes secondLineAttributes:(NSDictionary *)secondLineAttributes;
@end

#endif
