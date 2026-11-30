/*
 * ForceFeedback.h: the Force Feedback framework: force feedback devices
 * and the effects that play on them.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Force Feedback documentation. The UUIDs of
 * the effect types (kFFEffectType_ConstantForce_ID and the others) are
 * not in this header.
 */
#ifndef _FORCEFEEDBACK_H
#define _FORCEFEEDBACK_H

#include <IOKit/IOKitLib.h>
#include <ForceFeedback/ForceFeedbackConstants.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct __FFDHIDDEN *FFDeviceObjectReference;
typedef struct __FFEHIDDEN *FFEffectObjectReference;

HRESULT FFCreateDevice(io_service_t hidDevice,
                       FFDeviceObjectReference *pDeviceReference);
HRESULT FFReleaseDevice(FFDeviceObjectReference deviceReference);
HRESULT FFIsForceFeedback(io_service_t hidDevice);

HRESULT FFDeviceCreateEffect(FFDeviceObjectReference deviceReference,
                             CFUUIDRef uuidRef, FFEFFECT *pEffectDefinition,
                             FFEffectObjectReference *pEffectReference);
HRESULT FFDeviceReleaseEffect(FFDeviceObjectReference deviceReference,
                              FFEffectObjectReference effectReference);
HRESULT FFDeviceEscape(FFDeviceObjectReference deviceReference,
                       FFEFFESCAPE *pFFEffectEscape);
HRESULT FFDeviceGetForceFeedbackState(FFDeviceObjectReference deviceReference,
                                      FFState *pFFState);
HRESULT FFDeviceSendForceFeedbackCommand(FFDeviceObjectReference deviceReference,
                                         FFCommandFlag flags);
HRESULT FFDeviceSetForceFeedbackProperty(FFDeviceObjectReference deviceReference,
                                         FFProperty property, void *pValue);
HRESULT FFDeviceGetForceFeedbackProperty(FFDeviceObjectReference deviceReference,
                                         FFProperty property, void *pValue,
                                         IOByteCount valueSize);
HRESULT FFDeviceSetCooperativeLevel(FFDeviceObjectReference deviceReference,
                                    void *taskIdentifier,
                                    FFCooperativeLevelFlag flags);
HRESULT FFDeviceGetForceFeedbackCapabilities(FFDeviceObjectReference deviceReference,
                                             FFCAPABILITIES *pFFCapabilities);

HRESULT FFEffectDownload(FFEffectObjectReference effectReference);
HRESULT FFEffectEscape(FFEffectObjectReference effectReference,
                       FFEFFESCAPE *pFFEffectEscape);
HRESULT FFEffectGetEffectStatus(FFEffectObjectReference effectReference,
                                FFEffectStatusFlag *pFlags);
HRESULT FFEffectGetParameters(FFEffectObjectReference effectReference,
                              FFEFFECT *pFFEffect, FFEffectParameterFlag flags);
HRESULT FFEffectSetParameters(FFEffectObjectReference effectReference,
                              FFEFFECT *pFFEffect, FFEffectParameterFlag flags);
HRESULT FFEffectStart(FFEffectObjectReference effectReference,
                      UInt32 iterations, FFEffectStartFlag flags);
HRESULT FFEffectStop(FFEffectObjectReference effectReference);
HRESULT FFEffectUnload(FFEffectObjectReference effectReference);

#ifdef __cplusplus
}
#endif

#endif /* _FORCEFEEDBACK_H */
