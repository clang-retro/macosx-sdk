/*
 * audiokit.m: use the classes of Core Audio Kit and the Carbon view of
 * AudioUnit, and on Mac OS X 10.5 also Collaboration and Input Method
 * Kit, so that the program links against their stubs.
 */
#import <CoreAudioKit/CoreAudioKit.h>
#include <AudioUnit/AudioUnitCarbonView.h>
#include <AvailabilityMacros.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#import <Collaboration/Collaboration.h>
#import <InputMethodKit/InputMethodKit.h>
#endif

/* Return 0. The calls are made only when argc is large. */
int main(int argc, char **argv)
{
	(void)argv;
	if (argc < 100)
		return 0;
	[AUGenericView class];
	AudioUnitCarbonViewSetEventListener(NULL, NULL, NULL);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
	[AUPannerView class];
	[CBIdentityAuthority localIdentityAuthority];
	[IMKServer class];
	[IMKInputController class];
	[IMKCandidates class];
	(void)IMKCandidatesOpacityAttributeName;
#endif
	return 0;
}
