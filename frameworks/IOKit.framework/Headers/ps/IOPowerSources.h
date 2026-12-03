/*
 * Copyright (c) 2002 Apple Computer, Inc. All rights reserved.
 *
 * @APPLE_LICENSE_HEADER_START@
 * 
 * The contents of this file constitute Original Code as defined in and
 * are subject to the Apple Public Source License Version 1.1 (the
 * "License").  You may not use this file except in compliance with the
 * License.  Please obtain a copy of the License at
 * http://www.apple.com/publicsource and read it before using this file.
 * 
 * This Original Code and all software distributed under the License are
 * distributed on an "AS IS" basis, WITHOUT WARRANTY OF ANY KIND, EITHER
 * EXPRESS OR IMPLIED, AND APPLE HEREBY DISCLAIMS ALL SUCH WARRANTIES,
 * INCLUDING WITHOUT LIMITATION, ANY WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE OR NON-INFRINGEMENT.  Please see the
 * License for the specific language governing rights and limitations
 * under the License.
 * 
 * @APPLE_LICENSE_HEADER_END@
 */
/*
 * HISTORY
 *
 */

#ifndef _IOKIT_IOPOWERSOURCES_H
#define _IOKIT_IOPOWERSOURCES_H

/*! 
    @header IOPowerSources.h
    IOPowerSources provides uniform access to the state of power sources attached to the system.
    You can receive a change notification when any power source data changes.
    "Power sources" currently include batteries and UPS devices.<br>
    The header follows CF semantics in that it is the caller's responsibility to CFRelease() anything
    returned by a "Copy" function, and the caller should not CFRelease() anything returned by a "Get" function.
*/

typedef void  (*IOPowerSourceCallbackType)(void *context);

/*! @function IOPSCopyPowerSourcesInfo
    @abstract Returns a blob of Power Source information in an opaque CFTypeRef. 
    @discussion Clients should not directly access data in the returned CFTypeRef - 
        they should use the accessor functions IOPSCopyPowerSourcesList and 
        IOPSGetPowerSourceDescription, instead.
    @result NULL if errors were encountered, a CFTypeRef otherwise.
        Caller must CFRelease() the return value when done accessing it.
*/
CFTypeRef IOPSCopyPowerSourcesInfo(void);

/*! @function IOPSCopyPowerSourcesList
    @abstract Returns a CFArray of Power Source handles, each of type CFTypeRef.
    @discussion  The caller shouldn't directly access the CFTypeRefs, but should use
        IOPSGetPowerSourceDescription on each member of the CFArrayRef.
    @param  blob Takes the CFTypeRef returned by IOPSCopyPowerSourcesInfo()
    @result Returns NULL if errors were encountered, otherwise a CFArray of CFTypeRefs.
        Caller must CFRelease() the returned CFArrayRef.
*/
CFArrayRef IOPSCopyPowerSourcesList(CFTypeRef blob);

/*! @function IOPSGetPowerSourceDescription
    
    @abstract Returns a CFDictionary with readable information about the specific power source.
    @discussion See the C-strings defined in IOPSKeys.h for specific keys into the dictionary.
        Don't expect all keys to be present in any dictionary. Some power sources, for example,
        may not support the "Time Remaining To Empty" key and it will not be present in their dictionaries.
    @param blob The CFTypeRef returned by IOPSCopyPowerSourcesInfo()
    @param ps One of the CFTypeRefs in the CFArray returned by IOPSCopyPowerSourcesList()
    @result Returns NULL if an error was encountered, otherwise a CFDictionary. Caller should 
        NOT release the returned CFDictionary - it will be released as part of the CFTypeRef returned by
        IOPSCopyPowerSourcesInfo().
*/
CFDictionaryRef IOPSGetPowerSourceDescription(CFTypeRef blob, CFTypeRef ps);

/*! @function IOPSNotificationCreateRunLoopSource
    
    @abstract  Returns a CFRunLoopSourceRef that notifies the caller when power source
        information changes.
    @param callback A function to be called whenever any power source is added, removed, or changes.
    @param context Any user-defined pointer, passed to the IOPowerSource callback.
    @result Returns NULL if an error was encountered, otherwise a CFRunLoopSource. Caller must
        release the CFRunLoopSource.
*/
CFRunLoopSourceRef IOPSNotificationCreateRunLoopSource(IOPowerSourceCallbackType, void *);

/*
 * clang-retro macosx-sdk changed this file on 2026-12-03: it adds
 * the power adapter, battery warning and time remaining functions
 * of Mac OS X 10.6 and 10.7, which the Mac OS X 10.6 and 10.7 SDKs declare.
 */
#include <AvailabilityMacros.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

/* The notification that the battery warning level changed. */
#define kIOPSNotifyLowBattery   "com.apple.system.powersources.lowbattery"

/* The battery warning levels. */
typedef enum {
    kIOPSLowBatteryWarningNone  = 1,
    kIOPSLowBatteryWarningEarly = 2,
    kIOPSLowBatteryWarningFinal = 3
} IOPSLowBatteryWarningLevel;

/* Give the battery warning level of the system. */
IOPSLowBatteryWarningLevel IOPSGetBatteryWarningLevel(void)
    AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Give the details of the external power adapter, or NULL. */
CFDictionaryRef IOPSCopyExternalPowerAdapterDetails(void)
    AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1060 */

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* The notification that the time remaining estimate changed. */
#define kIOPSTimeRemainingNotificationKey   "com.apple.system.powersources.timeremaining"

/* The time remaining is not known. */
#define kIOPSTimeRemainingUnknown           ((CFTimeInterval)-1.0)
/* The system is on external power. */
#define kIOPSTimeRemainingUnlimited         ((CFTimeInterval)-2.0)

/* Give the estimated time in seconds until the system has no power. */
CFTimeInterval IOPSGetTimeRemainingEstimate(void)
    AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Give the type of the power source that supplies power in SNAPSHOT. */
CFStringRef IOPSGetProvidingPowerSourceType(CFTypeRef snapshot)
    AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1070 */

#endif /* _IOKIT_IOPOWERSOURCES_H */
