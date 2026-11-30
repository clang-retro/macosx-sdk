/*
 * discrecording.m: include the DiscRecording and DiscRecordingUI
 * umbrella headers, call C functions of devices, tracks, files and
 * folders, and send messages to the Objective-C classes, so that the
 * program links against the stubs of both frameworks (Mac OS X 10.2
 * and later).
 */
#import <Foundation/Foundation.h>
#import <DiscRecording/DiscRecording.h>
#import <DiscRecordingUI/DiscRecordingUI.h>

/* Return 0 when every call gives the expected result. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	CFArrayRef devices;
	DRFolderRef root;
	DRFileRef file;
	DRTrackRef track;
	DRNotificationCenterRef center;
	DRFolder *folder;
	DRMSF *msf;

	devices = DRCopyDeviceArray();
	if (devices != NULL) {
		if (CFArrayGetCount(devices) > 0) {
			DRDeviceRef device = (DRDeviceRef)CFArrayGetValueAtIndex(devices, 0);
			CFDictionaryRef info = DRDeviceCopyInfo(device);
			if (info != NULL) {
				(void)CFDictionaryGetValue(info, kDRDeviceProductNameKey);
				CFRelease(info);
			}
		}
		CFRelease(devices);
	}
	root = DRFolderCreateVirtual(CFSTR("Root"));
	file = DRFileCreateVirtualWithData(CFSTR("a.txt"), "hello", 5);
	DRFolderAddChild(root, file);
	if (DRFolderCountChildren(root) != 1)
		return 1;
	DRFSObjectSetFilesystemMask(root, kDRFilesystemMaskISO9660 | kDRFilesystemMaskJoliet);
	DRFSObjectSetFilesystemProperty(root, kDRISO9660, kDRVolumeSet, CFSTR("SET"));
	track = DRFilesystemTrackCreate(root);
	if (track != NULL)
		CFRelease(track);
	CFRelease(file);
	CFRelease(root);
	center = DRNotificationCenterCreate();
	if (center != NULL)
		CFRelease(center);
	(void)DRCopyLocalizedStringForDiscRecordingError(kDRMediaNotPresentErr);
	(void)DRGetVersion();

	folder = [DRFolder virtualFolderWithName:@"Disc"];
	[folder addChild:[DRFile virtualFileWithName:@"b.txt" data:[NSData data]]];
	(void)[DRTrack trackForRootFolder:folder];
	msf = [DRMSF msfWithFrames:75];
	if ([msf seconds] != 1)
		return 2;
	(void)[DRDevice devices];
	(void)[DRBurn class];
	(void)[DRErase class];
	(void)[DRNotificationCenter currentRunLoopCenter];
	(void)DRDeviceAppearedNotification;
	(void)[DRBurnSetupPanel class];
	(void)[DRBurnProgressPanel class];
	(void)[DREraseSetupPanel class];
	(void)DRBurnIcon;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
	(void)DRBurnGetTypeID();
	(void)DRBurnSessionCreate;
	(void)[DRCDTextBlock class];
#endif
	[pool release];
	return 0;
}
