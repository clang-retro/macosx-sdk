/*
 * CBCentralManager.h: the object that scans for, connects to and
 * manages remote peripherals.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreBluetooth/CBManager.h>

@class CBPeripheral;
@protocol CBCentralManagerDelegate;

/* The keys of the options of the manager, of a scan and of a connection. */
CB_EXTERN NSString * const CBCentralManagerOptionShowPowerAlertKey;
CB_EXTERN NSString * const CBCentralManagerOptionRestoreIdentifierKey;
CB_EXTERN NSString * const CBCentralManagerScanOptionAllowDuplicatesKey;
CB_EXTERN NSString * const CBCentralManagerScanOptionSolicitedServiceUUIDsKey;
CB_EXTERN NSString * const CBConnectPeripheralOptionNotifyOnConnectionKey;
CB_EXTERN NSString * const CBConnectPeripheralOptionNotifyOnDisconnectionKey;
CB_EXTERN NSString * const CBConnectPeripheralOptionNotifyOnNotificationKey;
CB_EXTERN NSString * const CBCentralManagerRestoredStatePeripheralsKey;
CB_EXTERN NSString * const CBCentralManagerRestoredStateScanServicesKey;
CB_EXTERN NSString * const CBCentralManagerRestoredStateScanOptionsKey;

@interface CBCentralManager : CBManager

@property (nonatomic, weak) id <CBCentralManagerDelegate> delegate;
@property (nonatomic, readonly) BOOL isScanning;

- (instancetype)init;
- (instancetype)initWithDelegate:(id <CBCentralManagerDelegate>)delegate
		queue:(dispatch_queue_t)queue;
- (instancetype)initWithDelegate:(id <CBCentralManagerDelegate>)delegate
		queue:(dispatch_queue_t)queue options:(NSDictionary *)options;

- (NSArray *)retrievePeripheralsWithIdentifiers:(NSArray *)identifiers;
- (NSArray *)retrieveConnectedPeripheralsWithServices:(NSArray *)serviceUUIDs;
- (void)scanForPeripheralsWithServices:(NSArray *)serviceUUIDs options:(NSDictionary *)options;
- (void)stopScan;
- (void)connectPeripheral:(CBPeripheral *)peripheral options:(NSDictionary *)options;
- (void)cancelPeripheralConnection:(CBPeripheral *)peripheral;

@end

/* The object that gets the events of a central manager. */
@protocol CBCentralManagerDelegate <NSObject>
@required
- (void)centralManagerDidUpdateState:(CBCentralManager *)central;
@optional
- (void)centralManager:(CBCentralManager *)central willRestoreState:(NSDictionary *)dict;
- (void)centralManager:(CBCentralManager *)central didDiscoverPeripheral:(CBPeripheral *)peripheral
		advertisementData:(NSDictionary *)advertisementData RSSI:(NSNumber *)RSSI;
- (void)centralManager:(CBCentralManager *)central didConnectPeripheral:(CBPeripheral *)peripheral;
- (void)centralManager:(CBCentralManager *)central
		didFailToConnectPeripheral:(CBPeripheral *)peripheral error:(NSError *)error;
- (void)centralManager:(CBCentralManager *)central
		didDisconnectPeripheral:(CBPeripheral *)peripheral error:(NSError *)error;
@end
