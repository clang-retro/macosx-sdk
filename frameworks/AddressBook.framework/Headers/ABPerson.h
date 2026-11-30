/*
 * ABPerson.h: the people of the Address Book.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Address Book documentation.
 */
#import <Foundation/Foundation.h>
#import <AddressBook/ABRecord.h>
#import <AddressBook/ABTypedefs.h>

@class ABSearchElement;

/* A person. */
@interface ABPerson : ABRecord
/* Return the groups that hold the person. */
- (NSArray *)parentGroups;
/* Add properties for all people: a dictionary of names and ABPropertyType numbers. */
+ (NSInteger)addPropertiesAndTypes:(NSDictionary *)properties;
+ (NSInteger)removeProperties:(NSArray *)properties;
+ (NSArray *)properties;
+ (ABPropertyType)typeOfProperty:(NSString *)property;
/* Return a query on a property of people. */
+ (ABSearchElement *)searchElementForProperty:(NSString *)property label:(NSString *)label key:(NSString *)key value:(id)value comparison:(ABSearchComparison)comparison;
@end

/* The image of a person. */
@interface ABPerson (ABPersonImageAdditions)
- (BOOL)setImageData:(NSData *)data;
- (NSData *)imageData;
/* Load the image in the background. Return a tag for the request. */
- (NSInteger)beginLoadingImageDataForClient:(id)client;
+ (void)cancelLoadingImageDataForTag:(NSInteger)tag;
@end

/* The receiver of an image that loads in the background. */
@protocol ABImageClient <NSObject>
- (void)consumeImageData:(NSData *)data forTag:(NSInteger)tag;
@end

/* The vCard form of a person. */
@interface ABPerson (ABPerson_vCard)
- (id)initWithVCardRepresentation:(NSData *)vCardData;
- (NSData *)vCardRepresentation;
@end
