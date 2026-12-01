/*
 * SKPaymentTransaction.h: a payment and its state in the payment queue.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Store Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <StoreKit/StoreKitDefines.h>

@class SKPayment;

/* The states of a transaction. */
enum {
	SKPaymentTransactionStatePurchasing,
	SKPaymentTransactionStatePurchased,
	SKPaymentTransactionStateFailed,
	SKPaymentTransactionStateRestored
};
typedef NSInteger SKPaymentTransactionState;

/* A payment and its state in the payment queue. */
SK_EXTERN_CLASS @interface SKPaymentTransaction : NSObject {
@private
	id _internal;
}

/* The error when the state is SKPaymentTransactionStateFailed. */
@property(readonly) NSError *error AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The first transaction, when the state is SKPaymentTransactionStateRestored. */
@property(readonly) SKPaymentTransaction *originalTransaction AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The payment of the transaction. */
@property(readonly) SKPayment *payment AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The date of the transaction. */
@property(readonly) NSDate *transactionDate AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The identifier of the transaction. */
@property(readonly) NSString *transactionIdentifier AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The state of the transaction. */
@property(readonly) SKPaymentTransactionState transactionState AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

@end
