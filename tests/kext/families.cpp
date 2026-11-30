/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Include the main headers of the I/O Kit families in Kernel.framework
 * and use one class of each, to check that the headers compile together.
 */
#include <IOKit/IOService.h>
#include <IOKit/IODMACommand.h>
#include <IOKit/usb/IOUSBDevice.h>
#include <IOKit/usb/IOUSBInterface.h>
#include <IOKit/storage/IOMedia.h>
#include <IOKit/storage/IOBlockStorageDevice.h>
#include <IOKit/storage/IOCDMedia.h>
#include <IOKit/storage/IODVDMedia.h>
#include <IOKit/network/IOEthernetController.h>
#include <IOKit/network/IOEthernetInterface.h>
#include <IOKit/serial/IOSerialDriverSync.h>
#include <IOKit/graphics/IOFramebuffer.h>
#include <IOKit/hid/IOHIDDevice.h>
#include <IOKit/hidsystem/IOHIKeyboard.h>
#include <IOKit/audio/IOAudioDevice.h>
#include <IOKit/audio/IOAudioEngine.h>
#include <IOKit/firewire/IOFireWireNub.h>
#include <IOKit/scsi/SCSITask.h>
#include <IOKit/scsi/IOSCSIPeripheralDeviceNub.h>

int TestKext_familyCount(IOService *provider);

int TestKext_familyCount(IOService *provider)
{
    int n = 0;
    if (OSDynamicCast(IOUSBDevice, provider) != NULL) n++;
    if (OSDynamicCast(IOUSBInterface, provider) != NULL) n++;
    if (OSDynamicCast(IOMedia, provider) != NULL) n++;
    if (OSDynamicCast(IOBlockStorageDevice, provider) != NULL) n++;
    if (OSDynamicCast(IOEthernetController, provider) != NULL) n++;
    if (OSDynamicCast(IOSerialDriverSync, provider) != NULL) n++;
    if (OSDynamicCast(IOFramebuffer, provider) != NULL) n++;
    if (OSDynamicCast(IOHIDDevice, provider) != NULL) n++;
    if (OSDynamicCast(IOAudioDevice, provider) != NULL) n++;
    if (OSDynamicCast(IOFireWireNub, provider) != NULL) n++;
    if (OSDynamicCast(IOSCSIPeripheralDeviceNub, provider) != NULL) n++;
    return n;
}
