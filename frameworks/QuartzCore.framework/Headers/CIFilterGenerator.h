/*
 * CIFilterGenerator.h: graphs of connected filters that act as one
 * filter (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <Foundation/Foundation.h>
#import <QuartzCore/CIFilter.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The keys of the description of an exported key. */
extern NSString *const kCIFilterGeneratorExportedKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIFilterGeneratorExportedKeyTargetObject AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *const kCIFilterGeneratorExportedKeyName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* A graph of filters. The size of the instance variables was not
 * measured on a real system: do not make subclasses. */
@interface CIFilterGenerator : NSObject <NSCopying, NSCoding, CIFilterConstructor> {
	void *_retro_CIFilterGenerator_reserved[6];
}
+ (CIFilterGenerator *)filterGenerator;
+ (CIFilterGenerator *)filterGeneratorWithContentsOfURL:(NSURL *)aURL;
- (id)initWithContentsOfURL:(NSURL *)aURL;
- (void)connectObject:(id)sourceObject withKey:(NSString *)sourceKey toObject:(id)targetObject
              withKey:(NSString *)targetKey;
- (void)disconnectObject:(id)sourceObject withKey:(NSString *)key toObject:(id)targetObject
                 withKey:(NSString *)targetKey;
- (void)exportKey:(NSString *)key fromObject:(id)targetObject withName:(NSString *)exportedKeyName;
- (void)removeExportedKey:(NSString *)exportedKeyName;
- (NSDictionary *)exportedKeys;
- (void)setAttributes:(NSDictionary *)attributes forExportedKey:(NSString *)key;
- (NSDictionary *)classAttributes;
- (void)setClassAttributes:(NSDictionary *)attributes;
- (CIFilter *)filter;
- (void)registerFilterName:(NSString *)name;
- (BOOL)writeToURL:(NSURL *)aURL atomically:(BOOL)flag;
@end

#endif
