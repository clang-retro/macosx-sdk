/*
 * SKProduct.h: a product that the App Store sells.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Store Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <StoreKit/StoreKitDefines.h>

/* A product, with its localized name, description and price. */
SK_EXTERN_CLASS @interface SKProduct : NSObject {
@private
	id _internal;
}

/* The localized description of the product. */
@property(readonly) NSString *localizedDescription AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The localized name of the product. */
@property(readonly) NSString *localizedTitle AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The price of the product, in the currency of priceLocale. */
@property(readonly) NSDecimalNumber *price AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The locale that gives the currency of the price. */
@property(readonly) NSLocale *priceLocale AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The identifier of the product. */
@property(readonly) NSString *productIdentifier AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

@end
