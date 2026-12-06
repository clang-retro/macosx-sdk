/*
 * frameworks108x.m: use the frameworks that came with Mac OS X 10.8 for
 * x86_64 only (Accounts, Social, EventKit and GLKit), so that the
 * program links against their stubs.
 */
#import <Foundation/Foundation.h>
#import <Accounts/Accounts.h>
#import <Social/Social.h>
#import <EventKit/EventKit.h>
#import <GLKit/GLKMath.h>
#import <GLKit/GLKTextureLoader.h>

/* Return 0 when the classes and functions give the expected results. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	int status = 0;
	ACAccountStore *accounts = [[[ACAccountStore alloc] init] autorelease];
	ACAccountType *twitter = [accounts accountTypeWithAccountTypeIdentifier:ACAccountTypeIdentifierTwitter];
	EKEventStore *events = [[[EKEventStore alloc] initWithAccessToEntityTypes:EKEntityMaskEvent] autorelease];
	SLRequest *request = [SLRequest requestForServiceType:SLServiceTypeTwitter requestMethod:SLRequestMethodGET
	                                                  URL:[NSURL URLWithString:@"https://example.com/"]
	                                           parameters:nil];
	GLKMatrix4 m = GLKMatrix4Multiply(GLKMatrix4MakeScale(2, 2, 2), GLKMatrix4Identity);
	bool invertible = false;
	GLKMatrix4 inverse = GLKMatrix4Invert(m, &invertible);

	if (accounts == nil || events == nil || request == nil || twitter == nil)
		status = 1;
	if (!invertible || inverse.m00 != 0.5f)
		status = 2;
	if (NSStringFromGLKMatrix4(inverse) == nil || EKErrorDomain == nil || GLKTextureLoaderErrorDomain == nil)
		status = 3;
	[pool release];
	return status;
}
