/*
 * ForceFeedbackConstants.h: the constants, flags and data structures of
 * the Force Feedback framework: effect definitions, envelopes, the type
 * specific parameters and the device capabilities.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Force Feedback documentation.
 */
#ifndef _FORCEFEEDBACKCONSTANTS_H
#define _FORCEFEEDBACKCONSTANTS_H

#include <CoreFoundation/CoreFoundation.h>
#include <CoreFoundation/CFPlugInCOM.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Units. */
#define FF_INFINITE                 0xFFFFFFFF
#define FF_DEGREES                  100
#define FF_FFNOMINALMAX             10000
#define FF_SECONDS                  1000000

/* The coordinate system of an effect (FFEFFECT.dwFlags). */
typedef UInt32 FFCoordinateSystemFlag;
#define FFEFF_OBJECTIDS             0x00000001
#define FFEFF_OBJECTOFFSETS         0x00000002
#define FFEFF_CARTESIAN             0x00000010
#define FFEFF_POLAR                 0x00000020
#define FFEFF_SPHERICAL             0x00000040

/* The parameters to set or get (FFEffectSetParameters). */
typedef UInt32 FFEffectParameterFlag;
#define FFEP_DURATION               0x00000001
#define FFEP_SAMPLEPERIOD           0x00000002
#define FFEP_GAIN                   0x00000004
#define FFEP_TRIGGERBUTTON          0x00000008
#define FFEP_TRIGGERREPEATINTERVAL  0x00000010
#define FFEP_AXES                   0x00000020
#define FFEP_DIRECTION              0x00000040
#define FFEP_ENVELOPE               0x00000080
#define FFEP_TYPESPECIFICPARAMS     0x00000100
#define FFEP_STARTDELAY             0x00000200
#define FFEP_ALLPARAMS              0x000003FF
#define FFEP_START                  0x20000000
#define FFEP_NORESTART              0x40000000
#define FFEP_NODOWNLOAD             0x80000000
#define FFEB_NOTRIGGER              0xFFFFFFFF

/* The flags of FFEffectStart. */
typedef UInt32 FFEffectStartFlag;
#define FFES_SOLO                   0x00000001
#define FFES_NODOWNLOAD             0x80000000

/* The status of an effect (FFEffectGetEffectStatus). */
typedef UInt32 FFEffectStatusFlag;
#define FFEGES_NOTPLAYING           0x00000000
#define FFEGES_PLAYING              0x00000001
#define FFEGES_EMULATED             0x00000002

/* The commands of FFDeviceSendForceFeedbackCommand. */
typedef UInt32 FFCommandFlag;
#define FFSFFC_RESET                0x00000001
#define FFSFFC_STOPALL              0x00000002
#define FFSFFC_PAUSE                0x00000004
#define FFSFFC_CONTINUE             0x00000008
#define FFSFFC_SETACTUATORSON       0x00000010
#define FFSFFC_SETACTUATORSOFF      0x00000020

/* The state of a device (FFDeviceGetForceFeedbackState). */
typedef UInt32 FFState;
#define FFGFFS_EMPTY                0x00000001
#define FFGFFS_STOPPED              0x00000002
#define FFGFFS_PAUSED               0x00000004
#define FFGFFS_ACTUATORSON          0x00000010
#define FFGFFS_ACTUATORSOFF         0x00000020
#define FFGFFS_POWERON              0x00000040
#define FFGFFS_POWEROFF             0x00000080
#define FFGFFS_SAFETYSWITCHON       0x00000100
#define FFGFFS_SAFETYSWITCHOFF      0x00000200
#define FFGFFS_USERFFSWITCHON       0x00000400
#define FFGFFS_USERFFSWITCHOFF      0x00000800
#define FFGFFS_DEVICELOST           0x80000000

/* The device properties. */
typedef UInt32 FFProperty;
#define FFPROP_FFGAIN               1
#define FFPROP_AUTOCENTER           3

/* The cooperative levels of FFDeviceSetCooperativeLevel. */
typedef UInt32 FFCooperativeLevelFlag;
#define FFSCL_EXCLUSIVE             0x00000001
#define FFSCL_NONEXCLUSIVE          0x00000002
#define FFSCL_FOREGROUND            0x00000004
#define FFSCL_BACKGROUND            0x00000008

/* The effect types of FFCAPABILITIES.supportedEffects. */
#define FFCAP_ET_CONSTANTFORCE      0x00000001
#define FFCAP_ET_RAMPFORCE          0x00000002
#define FFCAP_ET_SQUARE             0x00000004
#define FFCAP_ET_SINE               0x00000008
#define FFCAP_ET_TRIANGLE           0x00000010
#define FFCAP_ET_SAWTOOTHUP         0x00000020
#define FFCAP_ET_SAWTOOTHDOWN       0x00000040
#define FFCAP_ET_SPRING             0x00000080
#define FFCAP_ET_DAMPER             0x00000100
#define FFCAP_ET_INERTIA            0x00000200
#define FFCAP_ET_FRICTION           0x00000400
#define FFCAP_ET_CUSTOMFORCE        0x00000800

/* The device subtypes of FFCAPABILITIES.subType. */
#define FFCAP_ST_KINESTHETIC        1
#define FFCAP_ST_VIBRATION          2

/* The result codes that are standard COM codes. */
#define FF_OK                       S_OK
#define FF_FALSE                    S_FALSE
#define FFERR_INVALIDPARAM          E_INVALIDARG
#define FFERR_NOINTERFACE           E_NOINTERFACE
#define FFERR_GENERIC               E_FAIL
#define FFERR_OUTOFMEMORY           E_OUTOFMEMORY
#define FFERR_UNSUPPORTED           E_NOTIMPL

typedef struct FFENVELOPE {
    UInt32 dwSize;
    UInt32 dwAttackLevel;
    UInt32 dwAttackTime;
    UInt32 dwFadeLevel;
    UInt32 dwFadeTime;
} FFENVELOPE, *PFFENVELOPE;

typedef struct FFEFFECT {
    UInt32 dwSize;
    UInt32 dwFlags;
    UInt32 dwDuration;
    UInt32 dwSamplePeriod;
    UInt32 dwGain;
    UInt32 dwTriggerButton;
    UInt32 dwTriggerRepeatInterval;
    UInt32 cAxes;
    UInt32 *rgdwAxes;
    SInt32 *rglDirection;
    PFFENVELOPE lpEnvelope;
    UInt32 cbTypeSpecificParams;
    void *lpvTypeSpecificParams;
    UInt32 dwStartDelay;
} FFEFFECT, *PFFEFFECT;

typedef struct FFCONSTANTFORCE {
    SInt32 lMagnitude;
} FFCONSTANTFORCE, *PFFCONSTANTFORCE;

typedef struct FFRAMPFORCE {
    SInt32 lStart;
    SInt32 lEnd;
} FFRAMPFORCE, *PFFRAMPFORCE;

typedef struct FFPERIODIC {
    UInt32 dwMagnitude;
    SInt32 lOffset;
    UInt32 dwPhase;
    UInt32 dwPeriod;
} FFPERIODIC, *PFFPERIODIC;

typedef struct FFCONDITION {
    SInt32 lOffset;
    SInt32 lPositiveCoefficient;
    SInt32 lNegativeCoefficient;
    UInt32 dwPositiveSaturation;
    UInt32 dwNegativeSaturation;
    SInt32 lDeadBand;
} FFCONDITION, *PFFCONDITION;

typedef struct FFCUSTOMFORCE {
    UInt32 cChannels;
    UInt32 dwSamplePeriod;
    UInt32 cSamples;
    SInt32 *rglForceData;
} FFCUSTOMFORCE, *PFFCUSTOMFORCE;

typedef struct FFEFFESCAPE {
    UInt32 dwSize;
    UInt32 dwCommand;
    void *lpvInBuffer;
    UInt32 cbInBuffer;
    void *lpvOutBuffer;
    UInt32 cbOutBuffer;
} FFEFFESCAPE, *PFFEFFESCAPE;

typedef struct FFCAPABILITIES {
    NumVersion ffSpecVer;
    UInt32 supportedEffects;
    UInt32 emulatedEffects;
    UInt32 subType;
    UInt32 numFfAxes;
    UInt8 ffAxes[32];
    UInt32 storageCapacity;
    UInt32 playbackCapacity;
    NumVersion firmwareVer;
    NumVersion hardwareVer;
    NumVersion driverVer;
} FFCAPABILITIES, *PFFCAPABILITIES;

#ifdef __cplusplus
}
#endif

#endif /* _FORCEFEEDBACKCONSTANTS_H */
