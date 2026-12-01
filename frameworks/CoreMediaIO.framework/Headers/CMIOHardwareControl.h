/*
 * CMIOHardwareControl.h: the controls of Core Media I/O devices, such
 * as the gain, the focus and the data source.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media I/O documentation.
 */
#ifndef CMIOHARDWARECONTROL_H
#define CMIOHARDWARECONTROL_H

#include <CoreMediaIO/CMIOHardwareObject.h>

#if defined(__cplusplus)
extern "C" {
#endif

/* The ID of a control. */
typedef CMIOObjectID CMIOControlID;

/* The classes of controls. */
enum {
	kCMIOControlClassID = 'actl',
	kCMIOBooleanControlClassID = 'togl',
	kCMIOSelectorControlClassID = 'slct',
	kCMIOFeatureControlClassID = 'ftct'
};

/* The classes of boolean controls. */
enum {
	kCMIOJackControlClassID = 'jack',
	kCMIODirectionControlClassID = 'dire'
};

/* The classes of selector controls. */
enum {
	kCMIODataSourceControlClassID = 'dsrc',
	kCMIODataDestinationControlClassID = 'dest'
};

/* The classes of feature controls. */
enum {
	kCMIOBlackLevelControlClassID = 'bklv',
	kCMIOWhiteLevelControlClassID = 'whlv',
	kCMIOHueControlClassID = 'hue ',
	kCMIOSaturationControlClassID = 'satu',
	kCMIOContrastControlClassID = 'ctst',
	kCMIOSharpnessControlClassID = 'shrp',
	kCMIOBrightnessControlClassID = 'brit',
	kCMIOGainControlClassID = 'gain',
	kCMIOIrisControlClassID = 'iris',
	kCMIOShutterControlClassID = 'shtr',
	kCMIOExposureControlClassID = 'xpsr',
	kCMIOWhiteBalanceUControlClassID = 'whbu',
	kCMIOWhiteBalanceVControlClassID = 'whbv',
	kCMIOGammaControlClassID = 'gmma',
	kCMIOTemperatureControlClassID = 'temp',
	kCMIOZoomControlClassID = 'zoom',
	kCMIOFocusControlClassID = 'fcus',
	kCMIOPanControlClassID = 'pan ',
	kCMIOTiltControlClassID = 'tilt',
	kCMIOOpticalFilterClassID = 'opft',
	kCMIOBacklightCompensationControlClassID = 'bklt',
	kCMIOPowerLineFrequencyControlClassID = 'pwfq'
};

/* The properties of all controls. */
enum {
	kCMIOControlPropertyScope = 'cscp',
	kCMIOControlPropertyElement = 'celm',
	kCMIOControlPropertyVariant = 'cvar'
};

/* The properties of boolean controls. */
enum {
	kCMIOBooleanControlPropertyValue = 'bcvl'
};

/* The properties of selector controls. */
enum {
	kCMIOSelectorControlPropertyCurrentItem = 'scci',
	kCMIOSelectorControlPropertyAvailableItems = 'scai',
	kCMIOSelectorControlPropertyItemName = 'scin'
};

/* The properties of feature controls. */
enum {
	kCMIOFeatureControlPropertyOnOff = 'fcoo',
	kCMIOFeatureControlPropertyAutomaticManual = 'fcam',
	kCMIOFeatureControlPropertyAbsoluteNative = 'fcna',
	kCMIOFeatureControlPropertyTune = 'fctn',
	kCMIOFeatureControlPropertyNativeValue = 'fcnv',
	kCMIOFeatureControlPropertyAbsoluteValue = 'fcav',
	kCMIOFeatureControlPropertyAbsoluteUnitName = 'fcun',
	kCMIOFeatureControlPropertyNativeRange = 'fcnr',
	kCMIOFeatureControlPropertyAbsoluteRange = 'fcar',
	kCMIOFeatureControlPropertyConvertNativeToAbsolute = 'fn2a',
	kCMIOFeatureControlPropertyConvertAbsoluteToNative = 'fa2n'
};

#if defined(__cplusplus)
}
#endif

#endif /* CMIOHARDWARECONTROL_H */
