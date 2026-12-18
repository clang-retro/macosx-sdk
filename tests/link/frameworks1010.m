/*
 * Link check for the frameworks that are new in Mac OS X 10.10. The
 * program uses one class or function of each framework. It is built
 * for x86_64 only, because the frameworks have no i386 library.
 */
#import <CloudKit/CloudKit.h>
#import <CoreBluetooth/CoreBluetooth.h>
#import <CryptoTokenKit/CryptoTokenKit.h>
#import <FinderSync/FinderSync.h>
#import <Hypervisor/hv.h>
#import <LocalAuthentication/LocalAuthentication.h>
#import <MultipeerConnectivity/MultipeerConnectivity.h>
#import <NetworkExtension/NetworkExtension.h>
#import <NotificationCenter/NotificationCenter.h>
#import <vmnet/vmnet.h>

/* Use one API of each framework, so that the linker needs each library. */
int main(void)
{
    id objects[] = {
        [CKContainer defaultContainer],
        [CBCentralManager class],
        [TKSmartCardSlotManager defaultManager],
        [FIFinderSyncController defaultController],
        [[LAContext alloc] init],
        [MCPeerID class],
        [NEVPNManager sharedManager],
        [NCWidgetController widgetController],
    };
    int n = (int)(sizeof objects / sizeof objects[0]);
    if (hv_vm_create(HV_VM_DEFAULT) == HV_SUCCESS)
        n++;
    return &vmnet_start_interface != 0 ? n : 0;
}
