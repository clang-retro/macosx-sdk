/*
 * CBCentralManager.h: the central manager, which finds and connects
 * Bluetooth low energy peripherals, and its delegate protocol (10.7 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#include <AvailabilityMacros.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#include <dispatch/dispatch.h>
#endif
#import <IOBluetooth/objc/CBDefines.h>
#import <IOBluetooth/objc/CBError.h>
#import <IOBluetooth/objc/CBUUID.h>
#import <IOBluetooth/objc/CBPeripheral.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

@protocol CBCentralManagerDelegate;

/* The state of the central manager. */
enum {
	CBCentralManagerStateUnknown = 0,
	CBCentralManagerStateResetting,
	CBCentralManagerStateUnsupported,
	CBCentralManagerStateUnauthorized,
	CBCentralManagerStatePoweredOff,
	CBCentralManagerStatePoweredOn
};
typedef NSInteger CBCentralManagerState;

/* The keys of the advertisement data dictionary. */
CB_EXTERN NSString * const CBAdvertisementDataLocalNameKey;
CB_EXTERN NSString * const CBAdvertisementDataTxPowerLevelKey;
CB_EXTERN NSString * const CBAdvertisementDataServiceUUIDsKey;
CB_EXTERN NSString * const CBAdvertisementDataServiceDataKey;
CB_EXTERN NSString * const CBAdvertisementDataManufacturerDataKey;

/* The option of a scan: a boolean NSNumber. YES gives each
   advertisement of a peripheral, not only the first. */
CB_EXTERN NSString * const CBCentralManagerScanOptionAllowDuplicatesKey;

/* The option of a connection: a boolean NSNumber. YES shows an alert
   when the peripheral disconnects while the application is suspended. */
CB_EXTERN NSString * const CBConnectPeripheralOptionNotifyOnDisconnectionKey;

/* The central manager. */
CB_EXTERN_CLASS @interface CBCentralManager : NSObject {
	void *_retro_CBCentralManager_reserved[4];
}

/* The object that gets the messages of CBCentralManagerDelegate. */
@property (assign, nonatomic) id<CBCentralManagerDelegate> delegate;

/* The state of the manager. */
@property (readonly) CBCentralManagerState state;

/* Make a manager. QUEUE is the queue of the delegate messages, or NULL
   for the main queue. */
- (CBCentralManager *)initWithDelegate:(id<CBCentralManagerDelegate>)delegate queue:(dispatch_queue_t)queue;

/* Get the known peripherals with the CFUUIDRef values in PERIPHERALUUIDS. */
- (void)retrievePeripherals:(NSArray *)peripheralUUIDs;

/* Get the peripherals that are connected to the system. */
- (void)retrieveConnectedPeripherals;

/* Start a scan for the peripherals that advertise the services with the
   UUIDs in SERVICEUUIDS, or for all peripherals when it is nil. */
- (void)scanForPeripheralsWithServices:(NSArray *)serviceUUIDs options:(NSDictionary *)options;

/* Stop the scan. */
- (void)stopScan;

/* Connect a peripheral. */
- (void)connectPeripheral:(CBPeripheral *)peripheral options:(NSDictionary *)options;

/* Cancel a connection or a connection request. */
- (void)cancelPeripheralConnection:(CBPeripheral *)peripheral;

@end

/* The messages that the delegate of a central manager gets. */
@protocol CBCentralManagerDelegate <NSObject>
@required
- (void)centralManagerDidUpdateState:(CBCentralManager *)central;
@optional
- (void)centralManager:(CBCentralManager *)central didRetrievePeripherals:(NSArray *)peripherals;
- (void)centralManager:(CBCentralManager *)central didRetrieveConnectedPeripherals:(NSArray *)peripherals;
- (void)centralManager:(CBCentralManager *)central didDiscoverPeripheral:(CBPeripheral *)peripheral
     advertisementData:(NSDictionary *)advertisementData RSSI:(NSNumber *)RSSI;
- (void)centralManager:(CBCentralManager *)central didConnectPeripheral:(CBPeripheral *)peripheral;
- (void)centralManager:(CBCentralManager *)central didFailToConnectPeripheral:(CBPeripheral *)peripheral
                 error:(NSError *)error;
- (void)centralManager:(CBCentralManager *)central didDisconnectPeripheral:(CBPeripheral *)peripheral
                 error:(NSError *)error;
@end

#endif
