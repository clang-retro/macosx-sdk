/*
 * ABGroup.h: the groups of the Address Book.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Address Book documentation.
 */
#import <Foundation/Foundation.h>
#import <AddressBook/ABRecord.h>
#import <AddressBook/ABTypedefs.h>

@class ABPerson;
@class ABSearchElement;

/* A group of people and groups. */
@interface ABGroup : ABRecord {
	void *_retro_ABGroup_reserved[2];
}
- (NSArray *)members;
- (BOOL)addMember:(ABPerson *)person;
- (BOOL)removeMember:(ABPerson *)person;
- (NSArray *)subgroups;
- (BOOL)addSubgroup:(ABGroup *)group;
- (BOOL)removeSubgroup:(ABGroup *)group;
- (NSArray *)parentGroups;
/* The value of a multi-value property that the group uses for a person. */
- (BOOL)setDistributionIdentifier:(NSString *)identifier forProperty:(NSString *)property person:(ABPerson *)person;
- (NSString *)distributionIdentifierForProperty:(NSString *)property person:(ABPerson *)person;
+ (NSInteger)addPropertiesAndTypes:(NSDictionary *)properties;
+ (NSInteger)removeProperties:(NSArray *)properties;
+ (NSArray *)properties;
+ (ABPropertyType)typeOfProperty:(NSString *)property;
+ (ABSearchElement *)searchElementForProperty:(NSString *)property label:(NSString *)label key:(NSString *)key value:(id)value comparison:(ABSearchComparison)comparison;
@end
