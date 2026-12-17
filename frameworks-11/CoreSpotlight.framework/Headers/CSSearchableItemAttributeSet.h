/*
 * CSSearchableItemAttributeSet.h: the attributes of an item of the
 * index: its title, description, dates, keywords and more.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Spotlight documentation.
 */
#import <CoreSpotlight/CSBase.h>

/* A custom attribute of an item. */
@interface CSCustomAttributeKey : NSObject <NSCopying, NSSecureCoding>
- (instancetype)initWithKeyName:(NSString *)keyName;
- (instancetype)initWithKeyName:(NSString *)keyName searchable:(BOOL)searchable
		searchableByDefault:(BOOL)searchableByDefault unique:(BOOL)unique
		multiValued:(BOOL)multiValued;
@property (readonly) NSString *keyName;
@property (readonly, getter=isSearchable) BOOL searchable;
@property (readonly, getter=isSearchableByDefault) BOOL searchableByDefault;
@property (readonly, getter=isUnique) BOOL unique;
@property (readonly, getter=isMultiValued) BOOL multiValued;
@end

/* A person of an item, for example the author or a recipient. */
@interface CSPerson : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithDisplayName:(NSString *)displayName handles:(NSArray *)handles
		handleIdentifier:(NSString *)handleIdentifier;
@property (readonly, copy) NSString *displayName;
@property (readonly, copy) NSArray *handles;
@property (readonly, copy) NSString *handleIdentifier;
@property (copy) NSString *contactIdentifier;
@end

@interface CSSearchableItemAttributeSet : NSObject <NSCopying, NSSecureCoding>
- (instancetype)initWithItemContentType:(NSString *)itemContentType;
- (void)setValue:(id <NSSecureCoding>)value forCustomKey:(CSCustomAttributeKey *)key;
- (id <NSSecureCoding>)valueForCustomKey:(CSCustomAttributeKey *)key;

@property (copy) NSString *displayName;
@property (copy) NSArray *alternateNames;
@property (copy) NSString *path;
@property (strong) NSURL *contentURL;
@property (strong) NSURL *thumbnailURL;
@property (copy) NSData *thumbnailData;
@property (strong) NSURL *darkThumbnailURL;
@property (copy) NSString *relatedUniqueIdentifier;
@property (strong) NSDate *metadataModificationDate;
@property (copy) NSString *contentType;
@property (copy) NSArray *contentTypeTree;
@property (copy) NSArray *keywords;
@property (copy) NSString *title;
@property (copy) NSString *version;
@property (strong) NSNumber *userCreated;
@property (strong) NSNumber *userOwned;
@property (strong) NSNumber *userCurated;
@property (strong) NSNumber *rankingHint;
@property (copy) NSString *domainIdentifier;

@property (copy) NSString *subject;
@property (copy) NSString *theme;
@property (copy) NSString *contentDescription;
@property (copy) NSString *identifier;
@property (copy) NSArray *audiences;
@property (strong) NSNumber *fileSize;
@property (strong) NSNumber *pageCount;
@property (strong) NSNumber *pageWidth;
@property (strong) NSNumber *pageHeight;
@property (copy) NSString *securityMethod;
@property (copy) NSString *creator;
@property (copy) NSArray *encodingApplications;
@property (copy) NSString *kind;
@property (copy) NSArray *fontNames;
@property (strong) NSDate *contentCreationDate;
@property (strong) NSDate *contentModificationDate;
@property (strong) NSDate *addedDate;
@property (strong) NSDate *downloadedDate;
@property (strong) NSDate *lastUsedDate;
@property (strong) NSDate *dueDate;
@property (strong) NSDate *completionDate;
@property (strong) NSDate *startDate;
@property (strong) NSDate *endDate;
@property (copy) NSString *textContent;
@property (copy) NSString *HTMLContentDataNoCopy;
@property (copy) NSArray *authors;
@property (copy) NSArray *primaryRecipients;
@property (copy) NSArray *additionalRecipients;
@property (copy) NSArray *hiddenAdditionalRecipients;
@property (copy) NSArray *emailAddresses;
@property (copy) NSArray *phoneNumbers;
@property (copy) NSString *namedLocation;
@property (strong) NSNumber *latitude;
@property (strong) NSNumber *longitude;
@property (strong) NSNumber *altitude;
@property (copy) NSString *city;
@property (copy) NSString *stateOrProvince;
@property (copy) NSString *country;
@property (copy) NSString *postalCode;
@property (copy) NSString *thoroughfare;
@property (copy) NSString *subThoroughfare;
@property (copy) NSString *fullyFormattedAddress;
@property (strong) NSNumber *supportsPhoneCall;
@property (strong) NSNumber *supportsNavigation;
@property (strong) NSNumber *duration;
@property (copy) NSString *album;
@property (copy) NSArray *artist;
@property (copy) NSString *genre;
@property (strong) NSNumber *rating;
@property (strong) NSNumber *pixelHeight;
@property (strong) NSNumber *pixelWidth;
@end
