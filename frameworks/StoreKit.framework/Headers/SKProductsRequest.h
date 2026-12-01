/*
 * SKProductsRequest.h: a request for the information about a set of products.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Store Kit documentation.
 */
#import <StoreKit/SKRequest.h>

@class SKProductsRequest, SKProductsResponse;

/* The methods that a products request calls with its response. */
@protocol SKProductsRequestDelegate <SKRequestDelegate>
@required
/* The response to the request has arrived. */
- (void)productsRequest:(SKProductsRequest *)request
     didReceiveResponse:(SKProductsResponse *)response AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
@end

/* A request for the information about a set of products. */
SK_EXTERN_CLASS @interface SKProductsRequest : SKRequest {
@private
	id _productsRequestInternal;
}

/* Make a request for the products that have the given identifiers. */
- (id)initWithProductIdentifiers:(NSSet *)productIdentifiers AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The object that gets the response. */
@property(assign) id <SKProductsRequestDelegate> delegate AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

@end

/* The response to a products request. */
SK_EXTERN_CLASS @interface SKProductsResponse : NSObject {
@private
	id _internal;
}

/* The products (SKProduct objects) that the App Store knows. */
@property(readonly) NSArray *products AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The identifiers that the App Store does not know. */
@property(readonly) NSArray *invalidProductIdentifiers AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

@end
