/*
 * NSBundle.h: the bundles of code and resources.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSString, NSURL, NSError, NSArray, NSDictionary;

/* A bundle: a directory of code and resources. */
@interface NSBundle : NSObject {
@private
	NSUInteger _retro_flags;
	id _retro_cfBundle;
	NSUInteger _retro_reserved2;
	Class _retro_principalClass;
	id _retro_tmp1;
	id _retro_tmp2;
	void *_retro_reserved1;
	void *_retro_reserved0;
}
+ (NSBundle *)mainBundle;
+ (NSBundle *)bundleWithPath:(NSString *)path;
- (id)initWithPath:(NSString *)path;
+ (NSBundle *)bundleForClass:(Class)aClass;
+ (NSBundle *)bundleWithIdentifier:(NSString *)identifier;
+ (NSArray *)allBundles;
+ (NSArray *)allFrameworks;
- (BOOL)load;
- (BOOL)isLoaded AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (BOOL)unload AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (BOOL)preflightAndReturnError:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)loadAndReturnError:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)bundlePath;
- (NSString *)resourcePath;
- (NSString *)executablePath;
- (NSString *)pathForAuxiliaryExecutable:(NSString *)executableName;
- (NSString *)privateFrameworksPath;
- (NSString *)sharedFrameworksPath;
- (NSString *)sharedSupportPath;
- (NSString *)builtInPlugInsPath;
- (NSString *)bundleIdentifier;
- (Class)classNamed:(NSString *)className;
- (Class)principalClass;
+ (NSString *)pathForResource:(NSString *)name ofType:(NSString *)ext inDirectory:(NSString *)bundlePath;
- (NSString *)pathForResource:(NSString *)name ofType:(NSString *)ext;
- (NSString *)pathForResource:(NSString *)name ofType:(NSString *)ext inDirectory:(NSString *)subpath;
- (NSString *)pathForResource:(NSString *)name ofType:(NSString *)ext inDirectory:(NSString *)subpath forLocalization:(NSString *)localizationName;
+ (NSArray *)pathsForResourcesOfType:(NSString *)ext inDirectory:(NSString *)bundlePath;
- (NSArray *)pathsForResourcesOfType:(NSString *)ext inDirectory:(NSString *)subpath;
- (NSArray *)pathsForResourcesOfType:(NSString *)ext inDirectory:(NSString *)subpath forLocalization:(NSString *)localizationName;
- (NSString *)localizedStringForKey:(NSString *)key value:(NSString *)value table:(NSString *)tableName;
- (NSDictionary *)infoDictionary;
- (NSDictionary *)localizedInfoDictionary AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (id)objectForInfoDictionaryKey:(NSString *)key AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (NSArray *)localizations;
- (NSArray *)preferredLocalizations;
- (NSString *)developmentLocalization AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
+ (NSArray *)preferredLocalizationsFromArray:(NSArray *)localizationsArray;
+ (NSArray *)preferredLocalizationsFromArray:(NSArray *)localizationsArray forPreferences:(NSArray *)preferencesArray AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (NSArray *)executableArchitectures AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (NSURL *)URLForResource:(NSString *)name withExtension:(NSString *)ext subdirectory:(NSString *)subpath inBundleWithURL:(NSURL *)url;
+ (NSArray *)URLsForResourcesWithExtension:(NSString *)ext subdirectory:(NSString *)subpath inBundleWithURL:(NSURL *)url;
+ (NSBundle *)bundleWithURL:(NSURL *)url;
- (NSURL *)URLForAuxiliaryExecutable:(NSString *)executableName;
- (NSURL *)URLForResource:(NSString *)name withExtension:(NSString *)ext subdirectory:(NSString *)subpath localization:(NSString *)localizationName;
- (NSURL *)URLForResource:(NSString *)name withExtension:(NSString *)ext subdirectory:(NSString *)subpath;
- (NSURL *)URLForResource:(NSString *)name withExtension:(NSString *)ext;
- (NSArray *)URLsForResourcesWithExtension:(NSString *)ext subdirectory:(NSString *)subpath localization:(NSString *)localizationName;
- (NSArray *)URLsForResourcesWithExtension:(NSString *)ext subdirectory:(NSString *)subpath;
- (NSURL *)builtInPlugInsURL;
- (NSURL *)bundleURL;
- (NSURL *)executableURL;
- (id)initWithURL:(NSURL *)url;
- (NSURL *)privateFrameworksURL;
- (NSURL *)resourceURL;
- (NSURL *)sharedFrameworksURL;
- (NSURL *)sharedSupportURL;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (NSURL *)appStoreReceiptURL;
#endif
@end

#define NSLocalizedString(key, comment) \
	[[NSBundle mainBundle] localizedStringForKey:(key) value:@"" table:nil]
#define NSLocalizedStringFromTable(key, tbl, comment) \
	[[NSBundle mainBundle] localizedStringForKey:(key) value:@"" table:(tbl)]
#define NSLocalizedStringFromTableInBundle(key, tbl, bundle, comment) \
	[bundle localizedStringForKey:(key) value:@"" table:(tbl)]
#define NSLocalizedStringWithDefaultValue(key, tbl, bundle, val, comment) \
	[bundle localizedStringForKey:(key) value:(val) table:(tbl)]

/* The processor types of executableArchitectures (10.5 and later). */
enum {
	NSBundleExecutableArchitectureI386 = 0x00000007,
	NSBundleExecutableArchitecturePPC = 0x00000012,
	NSBundleExecutableArchitectureX86_64 = 0x01000007,
	NSBundleExecutableArchitecturePPC64 = 0x01000012
};

FOUNDATION_EXPORT NSString * const NSBundleDidLoadNotification;
FOUNDATION_EXPORT NSString * const NSLoadedClasses;
