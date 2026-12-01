/*
 * SKRequest.h: the base class of the requests to the App Store.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Store Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <StoreKit/StoreKitDefines.h>

@protocol SKRequestDelegate;

/* A request to the App Store. */
SK_EXTERN_CLASS @interface SKRequest : NSObject {
@private
	id _requestInternal;
}

/* The object that gets the result of the request. */
@property(assign) id <SKRequestDelegate> delegate AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Stop the request. */
- (void)cancel AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Send the request. */
- (void)start AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

@end

/* The methods that a request calls when it ends. */
@protocol SKRequestDelegate <NSObject>
@optional
/* The request failed. */
- (void)request:(SKRequest *)request didFailWithError:(NSError *)error AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* The request is complete. */
- (void)requestDidFinish:(SKRequest *)request AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
@end
