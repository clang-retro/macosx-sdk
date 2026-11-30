/*
 * coredata.m: make a model, a coordinator with an in-memory store and a
 * context, so that the program links against the stubs of Core Data
 * (Mac OS X 10.4 and later).
 */
#import <CoreData/CoreData.h>

/* A managed object subclass. */
@interface TestObject : NSManagedObject
@end

@implementation TestObject
/* Set a default value when the object is inserted. */
- (void)awakeFromInsert
{
	[super awakeFromInsert];
	[self setPrimitiveValue:@"none" forKey:@"name"];
}
@end

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	NSManagedObjectModel *model = [[NSManagedObjectModel alloc] init];
	NSEntityDescription *entity = [[NSEntityDescription alloc] init];
	NSAttributeDescription *attr = [[NSAttributeDescription alloc] init];
	NSPersistentStoreCoordinator *psc;
	NSManagedObjectContext *moc;
	NSFetchRequest *request = [[NSFetchRequest alloc] init];
	NSError *error = nil;

	[attr setName:@"name"];
	[attr setAttributeType:NSStringAttributeType];
	[entity setName:@"Test"];
	[entity setManagedObjectClassName:@"TestObject"];
	[entity setProperties:[NSArray arrayWithObject:attr]];
	[model setEntities:[NSArray arrayWithObject:entity]];
	psc = [[NSPersistentStoreCoordinator alloc] initWithManagedObjectModel:model];
	[psc addPersistentStoreWithType:NSInMemoryStoreType configuration:nil URL:nil options:nil error:&error];
	moc = [[NSManagedObjectContext alloc] init];
	[moc setPersistentStoreCoordinator:psc];
	[moc setMergePolicy:NSMergeByPropertyObjectTrumpMergePolicy];
	(void)[NSEntityDescription insertNewObjectForEntityForName:@"Test" inManagedObjectContext:moc];
	[request setEntity:entity];
	(void)[moc executeFetchRequest:request error:&error];
	[moc save:&error];
	if (NSCoreDataVersionNumber < NSCoreDataVersionNumber10_4 && error != nil)
		return 1;
	[[NSNotificationCenter defaultCenter] postNotificationName:NSManagedObjectContextDidSaveNotification object:moc];
	(void)NSDetailedErrorsKey;
	(void)NSSQLiteStoreType;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	(void)[NSPersistentStoreCoordinator registeredStoreTypes];
	(void)[NSAtomicStore class];
	(void)[NSMigrationManager class];
	(void)NSMigratePersistentStoresAutomaticallyOption;
#endif
	[pool release];
	return 0;
}
