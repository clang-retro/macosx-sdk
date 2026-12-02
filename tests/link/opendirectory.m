/*
 * opendirectory.m: use the Objective-C and the C interfaces of
 * OpenDirectory (10.6 and later), so that the program links against the
 * stubs of OpenDirectory and CFOpenDirectory.
 */
#import <OpenDirectory/OpenDirectory.h>

/* Find the record of the user root on the local node, with ODNode and with ODQueryRef. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	NSError *error = nil;
	ODSession *session = [ODSession defaultSession];
	ODNode *node = [ODNode nodeWithSession:session type:kODNodeTypeLocalNodes error:&error];
	ODRecord *record = [node recordWithRecordType:kODRecordTypeUsers name:@"root"
	                                   attributes:nil error:&error];
	ODSessionRef cfsession = ODSessionCreate(kCFAllocatorDefault, NULL, NULL);
	ODNodeRef cfnode = ODNodeCreateWithNodeType(kCFAllocatorDefault, cfsession,
	                                            kODNodeTypeAuthentication, NULL);
	ODQueryRef query = ODQueryCreateWithNode(kCFAllocatorDefault, cfnode, kODRecordTypeUsers,
	                                         kODAttributeTypeRecordName, kODMatchEqualTo,
	                                         CFSTR("root"), NULL, 1, NULL);
	CFArrayRef results = query ? ODQueryCopyResults(query, false, NULL) : NULL;
	int ok = record != nil || error != nil;

	if (results != NULL)
		CFRelease(results);
	if (query != NULL)
		CFRelease(query);
	if (cfnode != NULL)
		CFRelease(cfnode);
	if (cfsession != NULL)
		CFRelease(cfsession);
	[pool drain];
	return ok ? 0 : 1;
}
