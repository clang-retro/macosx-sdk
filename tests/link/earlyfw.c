/*
 * earlyfw.c: call the framework functions of Mac OS X 10.0 to 10.3 that
 * later releases removed or that only old headers declare (GLU with a
 * context, the upper case BLAS, the audio unit render notifications,
 * the AppleShare client, Java Embedding, the job tickets of the
 * printing system and others), so that the program links against the
 * stubs of these frameworks.
 */
#include <AvailabilityMacros.h>
#include <Carbon/Carbon.h>
#include <OpenGL/gluContext.h>
#include <GLUT/tube_gc.h>
#include <vecLib/vBLAS.h>
#include <CoreAudio/AudioHardware.h>
#include <AudioUnit/AudioUnit.h>
#include <AudioToolbox/AudioToolbox.h>
#include <QuickTime/QuickTime.h>
#include <AppleShareClient/afpClient.h>
#include <AppleShareClientCore/afpURL.h>
#include <CoreMIDI/CoreMIDI.h>
#include <IOKit/iokitmig.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1010
#include <JavaEmbedding/JavaApplet.h>
#include <JavaEmbedding/JavaControl.h>
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
#include <CoreAudio/AudioHardwarePlugIn.h>
#endif

/* Return 0. The calls are made only when argc is large. */
int main(int argc, char **argv)
{
	int n = 1;
	float x = 0, y = 0;
	PMTicketRef ticket = NULL;
	CMVideoCardGamma gamma;
	UInt32 size = sizeof gamma;
	AFPSharedVolumesEnumeratorRef ref = 0;

	if (argc < 100)
		return 0;
	gluBuild2DMipmapsCTX(NULL, 0, 0, 1, 1, 0, 0, argv[0]);
	gleCreateGC();
	x = SDOT(&n, &x, &n, &y, &n);
	PMTicketGetBytes(ticket, kPMTopLevel, kPMTopLevel, kPMCopiesKey, NULL, &size);
	PMTicketCreateTemplate(ticket, kPMTopLevel, kPMTopLevel, kPMCopiesKey, NULL);
	CMGetGammaByAVID(0, &gamma, &size);
	DMGetAVPowerState(0, NULL, 0);
	SetPortCustomXFerProc(NULL, NULL, 0, 0);
	MusicDerivedSetKnob(NULL, 0, 0, 0, 0, NULL, NULL);
	QTSFindReassemblerForPayloadID(0, NULL, NULL);
	AFPGetSharedVolumesCount(ref, NULL, &size);
	IsAFPURL(argv[0]);
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1030
	DisposeCalibrateUPP(NULL);
#endif
	PMCreateLocalizedPaperSizeCFString(ticket, 0);
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1010
	gluDeleteNurbsTessellatorEXT(NULL);
	AudioDeviceRun(NULL);
	ResolveSymlink(NULL);
	nextafterd(1.0, 2.0);
	feclearexcept(FE_ALL_EXCEPT);
	SetDragRegion(NULL, NULL, NULL);
	SetDataBrowserItemDataMenu(NULL, NULL);
	MIDIDeviceCreate(NULL, NULL, NULL, NULL, NULL);
	io_service_add_notification_old(0, 0, 0, 0, 0, NULL);
#else
	gluBuild3DMipmapsCTX(NULL, 0, 0, 1, 1, 1, 0, 0, argv[0]);
	ConvertBundlePreLocator(NULL);
	AudioUnitSetRenderNotification(NULL, NULL, NULL);
	AUGraphSetRenderNotification(NULL, NULL, NULL);
	CreateJavaControl(NULL, NULL, NULL, NULL, true, NULL);
	CreateAppletArena(NULL);
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020
	AFPSortSharedVolumes(ref);
	AUMIDIControllerHandleMIDI(NULL, NULL);
	RTPRssmGetExtChunkAndIncrRefCount(NULL, 0, NULL, 0, NULL);
	PMUpdatePrintButton(0);
	FBCSummarizeCFString(NULL, NULL, NULL);
	printf("%p", (void *)kMIDIDriverPropertyUsesSerial);
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020 && MAC_OS_X_VERSION_MAX_ALLOWED < 1030
	InstallIdleTimer(NULL, 0, 0, NULL, NULL, NULL);
	KLGetIndexedKeyboardLayout(0, NULL);
	printf("%p", (const void *)&kHIObjectCFArrayCallbacks);
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
	AudioHardwareDevicesCreated(NULL, 0, NULL);
	PMSessionGetTemplateFromSession(NULL, kPMCopiesKey, NULL);
#endif
	return 0;
}
