/*
 * frameworks108.m: use the Foundation and AppKit classes of Mac OS X 10.8
 * and the classes, functions and constants of the frameworks that came
 * with 10.8 for i386 and x86_64 (GameKit, SceneKit, Video Toolbox) and
 * of the Core Media and Image I/O additions, so that the program links
 * against their stubs.
 */
#import <Cocoa/Cocoa.h>
#import <GameKit/GameKit.h>
#import <SceneKit/SceneKit.h>
#include <VideoToolbox/VideoToolbox.h>
#include <CoreMedia/CoreMedia.h>
#include <ImageIO/ImageIO.h>

/* Return 0 when the classes and functions give the expected results. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	int status = 0;
	NSUUID *uuid = [NSUUID UUID];
	NSString *size = [NSByteCountFormatter stringFromByteCount:1536 countStyle:NSByteCountFormatterCountStyleBinary];
	NSUserNotification *note = [[[NSUserNotification alloc] init] autorelease];
	NSArray *services = [NSSharingService sharingServicesForItems:[NSArray arrayWithObject:@"text"]];
#if __LP64__ || MAC_OS_X_VERSION_MIN_REQUIRED < 101100
	/* From 10.11, SceneKit has no i386 library. */
	SCNScene *scene = [SCNScene scene];
	SCNNode *node = [SCNNode nodeWithGeometry:[SCNSphere sphereWithRadius:1.0]];
#endif
	GKScore *score = [[[GKScore alloc] initWithCategory:@"high"] autorelease];
	VTPixelTransferSessionRef transfer = NULL;
	CMClockRef clock = CMClockGetHostTimeClock();
	CGMutableImageMetadataRef metadata = CGImageMetadataCreateMutable();

	note.title = @"10.8";
#if __LP64__ || MAC_OS_X_VERSION_MIN_REQUIRED < 101100
	[[scene rootNode] addChildNode:node];
#endif
	if (uuid == nil || size == nil || services == nil || score == nil)
		status = 1;
#if __LP64__ || MAC_OS_X_VERSION_MIN_REQUIRED < 101100
	if (!SCNVector3EqualToVector3(node.position, SCNVector3Make(0, 0, 0)))
		status = 2;
#endif
	if (VTPixelTransferSessionCreate(kCFAllocatorDefault, &transfer) == noErr)
		VTPixelTransferSessionInvalidate(transfer);
	if (clock == NULL || CMClockGetTime(clock).timescale == 0)
		status = 3;
	if (metadata != NULL)
		CFRelease(metadata);
	if (NSUbiquityIdentityDidChangeNotification == nil || GKErrorDomain == nil ||
	    kVTCompressionPropertyKey_AverageBitRate == NULL || kCGImageMetadataNamespaceExif == NULL)
		status = 4;
	[pool release];
	return status;
}
