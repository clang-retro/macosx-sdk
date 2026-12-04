/*
 * IOBluetoothUI.h: the umbrella header of the IOBluetoothUI framework
 * (Mac OS X 10.2 and later). In Objective-C it also gives the panel
 * classes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetoothUI documentation.
 */
#ifndef __IOBLUETOOTHUI_IOBLUETOOTHUI_H__
#define __IOBLUETOOTHUI_IOBLUETOOTHUI_H__

#include <IOBluetoothUI/IOBluetoothUIUserLib.h>

#ifdef __OBJC__
#import <IOBluetoothUI/objc/IOBluetoothDeviceSelectorController.h>
#import <IOBluetoothUI/objc/IOBluetoothPairingController.h>
#import <IOBluetoothUI/objc/IOBluetoothServiceBrowserController.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
#import <IOBluetoothUI/objc/IOBluetoothObjectPushUIController.h>
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#import <IOBluetoothUI/objc/IOBluetoothPasskeyDisplay.h>
#endif
#endif

#endif
