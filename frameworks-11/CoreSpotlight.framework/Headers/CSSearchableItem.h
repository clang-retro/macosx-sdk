/*
 * CSSearchableItem.h: an item of the index.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Spotlight documentation.
 */
#import <CoreSpotlight/CSBase.h>

@class CSSearchableItemAttributeSet;

/* The activity type and the userInfo key of a user activity that opens
 * an item from Spotlight. */
CORESPOTLIGHT_EXPORT NSString * const CSSearchableItemActionType;
CORESPOTLIGHT_EXPORT NSString * const CSSearchableItemActivityIdentifier;
/* The activity type of a search that continues in the app. */
CORESPOTLIGHT_EXPORT NSString * const CSQueryContinuationActionType;
CORESPOTLIGHT_EXPORT NSString * const CSSearchQueryString;

@interface CSSearchableItem : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithUniqueIdentifier:(NSString *)uniqueIdentifier
		domainIdentifier:(NSString *)domainIdentifier
		attributeSet:(CSSearchableItemAttributeSet *)attributeSet;
@property (copy) NSString *uniqueIdentifier;
@property (copy) NSString *domainIdentifier;
@property (copy) NSDate *expirationDate;
@property (strong) CSSearchableItemAttributeSet *attributeSet;
@end
