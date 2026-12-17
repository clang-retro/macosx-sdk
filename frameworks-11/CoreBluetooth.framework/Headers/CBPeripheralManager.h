/*
 * CBPeripheralManager.h: the object that publishes the services of the
 * local peripheral and advertises them.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreBluetooth/CBManager.h>
#import <CoreBluetooth/CBError.h>

@class CBCentral, CBCharacteristic, CBMutableCharacteristic, CBMutableService,
       CBService;
@protocol CBPeripheralManagerDelegate;

/* The authorization of the app to share data in the background. */
enum {
	CBPeripheralManagerAuthorizationStatusNotDetermined = 0,
	CBPeripheralManagerAuthorizationStatusRestricted = 1,
	CBPeripheralManagerAuthorizationStatusDenied = 2,
	CBPeripheralManagerAuthorizationStatusAuthorized = 3
};
typedef NSInteger CBPeripheralManagerAuthorizationStatus;

/* The latency of the connection to a central. */
enum {
	CBPeripheralManagerConnectionLatencyLow = 0,
	CBPeripheralManagerConnectionLatencyMedium = 1,
	CBPeripheralManagerConnectionLatencyHigh = 2
};
typedef NSInteger CBPeripheralManagerConnectionLatency;

CB_EXTERN NSString * const CBPeripheralManagerOptionShowPowerAlertKey;
CB_EXTERN NSString * const CBPeripheralManagerOptionRestoreIdentifierKey;
CB_EXTERN NSString * const CBPeripheralManagerRestoredStateServicesKey;
CB_EXTERN NSString * const CBPeripheralManagerRestoredStateAdvertisementDataKey;

/* A read or write request from a remote central. */
@interface CBATTRequest : NSObject
@property (nonatomic, readonly, retain) CBCentral *central;
@property (nonatomic, readonly, retain) CBCharacteristic *characteristic;
@property (nonatomic, readonly) NSUInteger offset;
@property (nonatomic, readwrite, copy) NSData *value;
@end

@interface CBPeripheralManager : CBManager

@property (nonatomic, weak) id <CBPeripheralManagerDelegate> delegate;
@property (nonatomic, readonly) BOOL isAdvertising;

+ (CBPeripheralManagerAuthorizationStatus)authorizationStatus;

- (instancetype)init;
- (instancetype)initWithDelegate:(id <CBPeripheralManagerDelegate>)delegate
		queue:(dispatch_queue_t)queue;
- (instancetype)initWithDelegate:(id <CBPeripheralManagerDelegate>)delegate
		queue:(dispatch_queue_t)queue options:(NSDictionary *)options;

- (void)startAdvertising:(NSDictionary *)advertisementData;
- (void)stopAdvertising;
- (void)setDesiredConnectionLatency:(CBPeripheralManagerConnectionLatency)latency
		forCentral:(CBCentral *)central;
- (void)addService:(CBMutableService *)service;
- (void)removeService:(CBMutableService *)service;
- (void)removeAllServices;
- (void)respondToRequest:(CBATTRequest *)request withResult:(CBATTError)result;
- (BOOL)updateValue:(NSData *)value forCharacteristic:(CBMutableCharacteristic *)characteristic
		onSubscribedCentrals:(NSArray *)centrals;

@end

/* The object that gets the events of a peripheral manager. */
@protocol CBPeripheralManagerDelegate <NSObject>
@required
- (void)peripheralManagerDidUpdateState:(CBPeripheralManager *)peripheral;
@optional
- (void)peripheralManager:(CBPeripheralManager *)peripheral willRestoreState:(NSDictionary *)dict;
- (void)peripheralManagerDidStartAdvertising:(CBPeripheralManager *)peripheral
		error:(NSError *)error;
- (void)peripheralManager:(CBPeripheralManager *)peripheral didAddService:(CBService *)service
		error:(NSError *)error;
- (void)peripheralManager:(CBPeripheralManager *)peripheral central:(CBCentral *)central
		didSubscribeToCharacteristic:(CBCharacteristic *)characteristic;
- (void)peripheralManager:(CBPeripheralManager *)peripheral central:(CBCentral *)central
		didUnsubscribeFromCharacteristic:(CBCharacteristic *)characteristic;
- (void)peripheralManager:(CBPeripheralManager *)peripheral
		didReceiveReadRequest:(CBATTRequest *)request;
- (void)peripheralManager:(CBPeripheralManager *)peripheral
		didReceiveWriteRequests:(NSArray *)requests;
- (void)peripheralManagerIsReadyToUpdateSubscribers:(CBPeripheralManager *)peripheral;
@end
