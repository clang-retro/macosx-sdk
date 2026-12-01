/*
 * SKPaymentQueue.h: the queue of the payments to the App Store.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Store Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <StoreKit/StoreKitDefines.h>

@class SKPayment, SKPaymentTransaction;
@protocol SKPaymentTransactionObserver;

/* The queue of the payments to the App Store. */
SK_EXTERN_CLASS @interface SKPaymentQueue : NSObject {
@private
	id _internal;
}

/* Return the payment queue of the application. */
+ (SKPaymentQueue *)defaultQueue AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return NO when the user cannot make payments. */
+ (BOOL)canMakePayments AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Add a payment to the queue. */
- (void)addPayment:(SKPayment *)payment AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Restore the products that the user bought before. */
- (void)restoreCompletedTransactions AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Remove a complete transaction from the queue. */
- (void)finishTransaction:(SKPaymentTransaction *)transaction AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Add an object that gets the changes of the transactions. */
- (void)addTransactionObserver:(id <SKPaymentTransactionObserver>)observer AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Remove an observer of the transactions. */
- (void)removeTransactionObserver:(id <SKPaymentTransactionObserver>)observer
    AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The transactions in the queue. */
@property(readonly) NSArray *transactions AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

@end

/* The methods that the payment queue calls when its transactions change. */
@protocol SKPaymentTransactionObserver <NSObject>
@required
/* Some transactions changed. */
- (void)paymentQueue:(SKPaymentQueue *)queue
    updatedTransactions:(NSArray *)transactions AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
@optional
/* Some transactions were removed from the queue. */
- (void)paymentQueue:(SKPaymentQueue *)queue
    removedTransactions:(NSArray *)transactions AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* The restore of the transactions failed. */
- (void)paymentQueue:(SKPaymentQueue *)queue
    restoreCompletedTransactionsFailedWithError:(NSError *)error AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* The restore of the transactions is complete. */
- (void)paymentQueueRestoreCompletedTransactionsFinished:(SKPaymentQueue *)queue
    AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
@end
