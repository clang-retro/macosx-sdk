/*
 * gaps105.c: call the functions that the headers of Mac OS X 10.5 to
 * 10.7 declare to close the gaps of the parity measurement (the FireWire
 * audio functions of 10.5, the Kerberos functions of 10.5 and 10.6, and
 * others), so that the program links against the stubs of these
 * frameworks.
 */
#include <FWAUserLib/FWAUserLib.h>
#include <Kerberos/Kerberos.h>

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
	return 0;
}
