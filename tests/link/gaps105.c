/*
 * gaps105.c: call the functions that the headers of Mac OS X 10.5 to
 * 10.7 declare to close the gaps of the parity measurement (the FireWire
 * audio functions of 10.5, the Kerberos functions of 10.5 and 10.6, the
 * MIDI driver functions of CoreMIDI, the LAPACK 3.1.1 routines and the
 * IOSurface pixel buffers of 10.6, the Image Capture device module
 * functions, JavaScriptCore, Directory Service, NetFS, Audio Toolbox,
 * System Configuration, PC/SC, DVD Playback, OpenGL and others), so that the program links against the stubs of
 * these frameworks.
 */
#include <FWAUserLib/FWAUserLib.h>
#include <Kerberos/Kerberos.h>
#include <CoreMIDI/MIDIDriver.h>
#include <Accelerate/Accelerate.h>
#include <CoreVideo/CoreVideo.h>
#include <ICADevices/ICADevices.h>
#include <JavaScriptCore/JavaScriptCore.h>
#include <DirectoryService/DirectoryService.h>
#include <AudioToolbox/AudioToolbox.h>
#include <SystemConfiguration/SystemConfiguration.h>
#include <PCSC/winscard.h>
#include <DVDPlayback/DVDPlayback.h>
#include <OpenGL/OpenGL.h>
#include <IOKit/graphics/IOGraphicsLib.h>
#include <AppleShareClientCore/afpHLMount.h>
#include <Carbon/Carbon.h>
#include <DiskArbitration/DiskArbitration.h>
#include <Security/Security.h>
#include <QuickLook/QuickLook.h>
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1070
#include <OpenCL/opencl.h>
#include <OpenCL/gcl_priv.h>
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1060
#include <NetFS/NetFSPlugin.h>
#include <NetFS/NetFSUtil.h>
#endif

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	FWARef ref = NULL;
	FWAAudioPlugRef plug = NULL;
	FWAMIDIDeviceNubRef nub = NULL;
	UInt32 channel = 0;
	OM_uint32 minor = 0;

	if (FWAOpenLocalWithInterface(0, 0, &ref) != noErr)
		return 0;
	FWAGetIndexedFWAudioPlug(ref, NULL, 0, 0, &plug);
	FWAGetFWAudioPlugChannel(ref, plug, &channel);
	FWACreateFWAudioMIDIDeviceNub(ref, NULL, "nub", 0, "0", "", 0, "", &nub);
	FWADisposeFWAudioMIDIDeviceNub(ref, nub);
	FWAClose(ref);
	(void)apple_gss_krb5_free_authdata_if_relevant(&minor, NULL);
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1060
	{
		krb5_context context = NULL;

		if (krb5_init_context(&context) == 0) {
			(void)krb5_cccol_lock(context);
			(void)krb5_cccol_unlock(context);
			krb5_free_context(context);
		}
		profile_configuration_updated();
		(void)gss_krb5_ui(&minor, GSS_KRB5_UI_PROBE);
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1060
	{
		/* The MIDI driver functions of CoreMIDI (10.6 and later). */
		void *midi[] = {
			(void *)MIDIDeviceCreate, (void *)MIDIDeviceListGetDevice,
			(void *)MIDIEndpointSetRefCons, (void *)MIDIGetDriverIORunLoop,
			(void *)MIDIDriverEnableMonitoring,
			(void *)CVPixelBufferGetIOSurface, (void *)CVPixelBufferCreateWithIOSurface
		};

		if (kCVPixelBufferIOSurfacePropertiesKey == NULL || kCVImageBufferICCProfileKey == NULL)
			return 1;

		if (midi[0] == NULL)
			return 1;
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1070
	if (CVPixelBufferPoolCreatePixelBufferWithAuxAttributes(NULL, NULL, NULL, NULL) == 0 &&
	    kCVPixelFormatContainsAlpha == NULL)
		return 1;
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1060 && MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	{
		/* The LAPACK 3.1.1 routines that only the vecLib of 10.6 exports. */
		void *lapack[] = {
			(void *)clar1v_311_,
			(void *)clarrv_311_,
			(void *)dlar1v_311_,
			(void *)dlarrb_311_,
			(void *)dlarre_311_,
			(void *)dlarrf_311_,
			(void *)dlarrv_311_,
			(void *)slar1v_311_,
			(void *)slarrb_311_,
			(void *)slarre_311_,
			(void *)slarrf_311_,
			(void *)slarrv_311_,
			(void *)zlar1v_311_,
			(void *)zlarrv_311_,
			(void *)dlazq3_,
			(void *)dlazq4_,
			(void *)slazq3_,
			(void *)slazq4_,
		};

		if (lapack[0] == NULL)
			return 1;
	}
#endif
	{
		/* The functions that camera and scanner modules share. */
		void *ica[] = {
			(void *)ICDSendNotification,
			(void *)ICDSendNotificationAndWaitForReply,
			(void *)ICDAddImageInfoToNotificationDictionary,
			(void *)ICDCreateICAThumbnailFromIconRef,
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1070
			(void *)ICDAddBandInfoToNotificationDictionary,
			(void *)ICDCreateColorSpace,
			(void *)&ICLoggingLevelMask,
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1060
			(void *)&kICUTTypeRaw,
#endif
		};

		if (ica[0] == NULL)
			return 1;
	}
	{
		/* JavaScriptCore, Directory Service, NetFS and Audio Toolbox. */
		void *more[] = {
			(void *)dsGetNextAttributeEntry,
			(void *)dsGetNextAttributeValue,
			(void *)dsAppendAuthBufferWithAuthorityAttribute,
			(void *)dsAppendAuthBufferWithAuthorityStrings,
			(void *)dsServiceInformationAllocate,
			(void *)SCardUnload,
			(void *)IconRefToHIShape,
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1070
			/* 10.7 deprecates these two functions. */
			(void *)SecKeyGenerate,
			(void *)SecKeyGetCredentials,
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1060
			(void *)PMTicketCopyKeys,
			(void *)QLPreviewRequestSetWebContent,
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1060
			(void *)JSContextGroupCreate,
			(void *)JSGlobalContextCreateInGroup,
			(void *)JSContextGetGroup,
			(void *)JSObjectMakeArray,
			(void *)JSObjectMakeRegExp,
			(void *)NetFS_CreateInterface,
			(void *)NetFSQueryInterface,
			(void *)NetFSInterface_Release,
			(void *)NetFSCFStringtoCString,
			(void *)AudioFileReadPacketData,
			(void *)AudioFileComponentReadPacketData,
			(void *)AudioQueueAllocateBufferWithPacketDescriptions,
			(void *)AudioQueueNewOutputWithDispatchQueue,
			(void *)AUEventListenerCreateWithDispatchQueue,
			(void *)SCDynamicStoreSetDispatchQueue,
			(void *)SCNetworkReachabilitySetDispatchQueue,
			(void *)SCPreferencesSetDispatchQueue,
			(void *)SCNetworkConnectionSetDispatchQueue,
			(void *)&kSCNetworkInterfaceTypeIPSec,
			(void *)DVDOpenMediaFileWithURL,
			(void *)DVDIsValidMediaURL,
			(void *)CGLSetFullScreenOnDisplay,
			(void *)afp_LLMount,
			(void *)afp_getmountinfo,
			(void *)afp_GetURLFromURLRemountInfo,
			(void *)PMPrinterCopyState,
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1070
			(void *)JSValueMakeFromJSONString,
			(void *)JSValueCreateJSONString,
			(void *)AudioConverterConvertComplexBuffer,
			(void *)AudioQueueProcessingTapNew,
			(void *)AudioQueueProcessingTapGetSourceAudio,
			(void *)IOFBSetVirtualBounds,
			(void *)PMPrinterCreatePaperInfoListForMenu,
			(void *)&kAXAutocorrectedTextAttribute,
			(void *)vImagePremultipliedAlphaBlend_BGRA8888,
			(void *)DASessionSetDispatchQueue,
			(void *)clSetKernelArgByNameAPPLE,
			(void *)clCreateImageFromIOSurface2DAPPLE,
			(void *)gcl_get_supported_image_formats,
			(void *)gclExecKernelAPPLE,
			(void *)gclSetKernelArgSamplerAPPLE,
			(void *)gclRegisterBlockKernelMap,
#endif
		};

		if (more[0] == NULL)
			return 1;
	}
	return 0;
}
