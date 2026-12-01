/*
 * SKPayment.h: a request to buy a product.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Store Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <StoreKit/StoreKitDefines.h>

@class SKProduct;

/* A request to buy a quantity of a product. */
SK_EXTERN_CLASS @interface SKPayment : NSObject <NSCopying, NSMutableCopying>

/* Make a payment for one unit of a product. */
+ (id)paymentWithProduct:(SKProduct *)product AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The identifier of the product. */
@property(readonly, copy) NSString *productIdentifier AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Data for the application. */
@property(readonly, copy) NSData *requestData AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The number of units to buy. */
@property(readonly) NSInteger quantity AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

@end

/* A payment that can be changed. */
SK_EXTERN_CLASS @interface SKMutablePayment : SKPayment

/* The identifier of the product. */
@property(copy, readwrite) NSString *productIdentifier AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The number of units to buy. */
@property(readwrite) NSInteger quantity AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Data for the application. */
@property(copy, readwrite) NSData *requestData AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

@end
