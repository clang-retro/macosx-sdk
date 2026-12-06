/*
 * SCNSceneSource.h: a loader of scenes from files and data.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <SceneKit/SceneKitTypes.h>

@class SCNScene;

/* The keys of the loading options. */
SCN_EXTERN NSString *const SCNSceneSourceCreateNormalsIfAbsentKey;
SCN_EXTERN NSString *const SCNSceneSourceCheckConsistencyKey;
SCN_EXTERN NSString *const SCNSceneSourceFlattenSceneKey;
SCN_EXTERN NSString *const SCNSceneSourceUseSafeModeKey;
SCN_EXTERN NSString *const SCNSceneSourceAssetDirectoryURLsKey;
SCN_EXTERN NSString *const SCNSceneSourceOverrideAssetURLsKey;
SCN_EXTERN NSString *const SCNSceneSourceStrictConformanceKey;

/* The keys of the properties of a scene file. */
SCN_EXTERN NSString *const SCNSceneSourceAssetContributorsKey;
SCN_EXTERN NSString *const SCNSceneSourceAssetCreatedDateKey;
SCN_EXTERN NSString *const SCNSceneSourceAssetModifiedDateKey;
SCN_EXTERN NSString *const SCNSceneSourceAssetUpAxisKey;
SCN_EXTERN NSString *const SCNSceneSourceAssetUnitKey;
SCN_EXTERN NSString *const SCNSceneSourceAssetAuthoringToolKey;
SCN_EXTERN NSString *const SCNSceneSourceAssetAuthorKey;
SCN_EXTERN NSString *const SCNSceneSourceAssetUnitNameKey;
SCN_EXTERN NSString *const SCNSceneSourceAssetUnitMeterKey;

/* The stages of a load. */
typedef enum {
	SCNSceneSourceStatusError = -1,
	SCNSceneSourceStatusParsing = 4,
	SCNSceneSourceStatusValidating = 8,
	SCNSceneSourceStatusProcessing = 12,
	SCNSceneSourceStatusComplete = 16
} SCNSceneSourceStatus;

typedef void (^SCNSceneSourceStatusHandler)(float totalProgress, SCNSceneSourceStatus status, NSError *error, BOOL *stopLoading);

/* Reads scenes and their elements from a file or data. */
SCENEKIT_CLASS_AVAILABLE(10_8, NA)
@interface SCNSceneSource : NSObject

+ (id)sceneSourceWithURL:(NSURL *)url options:(NSDictionary *)options;
+ (id)sceneSourceWithData:(NSData *)data options:(NSDictionary *)options;
- (id)initWithURL:(NSURL *)url options:(NSDictionary *)options;
- (id)initWithData:(NSData *)data options:(NSDictionary *)options;

@property(readonly) NSURL *url;
@property(readonly) NSData *data;

- (SCNScene *)sceneWithOptions:(NSDictionary *)options statusHandler:(SCNSceneSourceStatusHandler)statusHandler;
- (SCNScene *)sceneWithOptions:(NSDictionary *)options error:(NSError **)error;
- (id)propertyForKey:(NSString *)key;
- (id)entryWithIdentifier:(NSString *)uid withClass:(Class)entryClass;
- (NSArray *)identifiersOfEntriesWithClass:(Class)entryClass;

@end
