/*
 * devicemodules.c: call some functions of the FireWire audio user
 * library (FWAUserLib), the Image Capture device module library
 * (ICADevices) and the device calls of Image Capture, so that the
 * program links against their stubs.
 */
#include <Carbon/Carbon.h>
#include <FWAUserLib/AppleFWAudioUserLib.h>
#include <ICADevices/ICD_CameraCalls.h>
#include <ICADevices/ICD_ScannerCalls.h>
#include <DVComponentGlue/IsochronousDataHandler.h>
#include <DVComponentGlue/DeviceControl.h>
#include <AGL/glm.h>

/* Return 0. The calls are made only when argc is large. */
int main(int argc, char **argv)
{
	FWARef ref = NULL;
	UInt16 nodes[8];
	UInt16 count = 8;
	ICD_NewObjectPB pb;

	if (argc < 100)
		return 0;
	FWACountDevices(nodes, &count);
	FWAOpenLocal(&ref);
	FWASyncUpDevice(ref);
	FWAClose(ref);
	gICDCallbackFunctions.f_ICD_OpenUSBDevice = NULL;
	gICDScannerCallbackFunctions.f_ICD_ScannerOpenUSBDevice = NULL;
	ICDConnectUSBDevice(0);
	ICDScannerConnectFWDevice(0);
	ICDStatusChanged(pb.object, kICAMessageCheckDevice);
	ICDNewObject(&pb, NULL);
	IDHOpenDevice(NULL, kIDHOpenForReadTransactions);
	IDHCloseDevice(NULL);
	DeviceControlDoAVCTransaction(NULL, NULL);
	glmFree(glmMalloc(16));
	return ICD_main(argc, (const char **)argv);
}
