/*
 * NSKeyValueObserving.h: observe the changes to the properties of
 * objects (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSArray.h>
#import <Foundation/NSSet.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#import <Foundation/NSOrderedSet.h>
#endif

@class NSIndexSet, NSString, NSDictionary;

/* What the change dictionary of a notification holds. */
enum {
	NSKeyValueObservingOptionNew = 0x01,
	NSKeyValueObservingOptionOld = 0x02,
	NSKeyValueObservingOptionInitial = 0x04,
	NSKeyValueObservingOptionPrior = 0x08
};
typedef NSUInteger NSKeyValueObservingOptions;

/* The kinds of a change. */
enum {
	NSKeyValueChangeSetting = 1,
	NSKeyValueChangeInsertion = 2,
	NSKeyValueChangeRemoval = 3,
	NSKeyValueChangeReplacement = 4
};
typedef NSUInteger NSKeyValueChange;

/* The kinds of a change to a set (10.4 and later). */
enum {
	NSKeyValueUnionSetMutation = 1,
	NSKeyValueMinusSetMutation = 2,
	NSKeyValueIntersectSetMutation = 3,
	NSKeyValueSetSetMutation = 4
};
typedef NSUInteger NSKeyValueSetMutationKind;

/* The keys of the change dictionary. */
FOUNDATION_EXPORT NSString * const NSKeyValueChangeKindKey;
FOUNDATION_EXPORT NSString * const NSKeyValueChangeNewKey;
FOUNDATION_EXPORT NSString * const NSKeyValueChangeOldKey;
FOUNDATION_EXPORT NSString * const NSKeyValueChangeIndexesKey;
FOUNDATION_EXPORT NSString * const NSKeyValueChangeNotificationIsPriorKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The method that an observer implements. */
@interface NSObject (NSKeyValueObserving)
- (void)observeValueForKeyPath:(NSString *)keyPath ofObject:(id)object change:(NSDictionary *)change context:(void *)context;
@end

@interface NSObject (NSKeyValueObserverRegistration)
- (void)addObserver:(NSObject *)observer forKeyPath:(NSString *)keyPath options:(NSKeyValueObservingOptions)options context:(void *)context;
- (void)removeObserver:(NSObject *)observer forKeyPath:(NSString *)keyPath;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (void)removeObserver:(NSObject *)observer forKeyPath:(NSString *)keyPath context:(void *)context;
#endif
@end

@interface NSArray (NSKeyValueObserverRegistration)
- (void)addObserver:(NSObject *)observer toObjectsAtIndexes:(NSIndexSet *)indexes forKeyPath:(NSString *)keyPath options:(NSKeyValueObservingOptions)options context:(void *)context;
- (void)removeObserver:(NSObject *)observer fromObjectsAtIndexes:(NSIndexSet *)indexes forKeyPath:(NSString *)keyPath;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (void)removeObserver:(NSObject *)observer fromObjectsAtIndexes:(NSIndexSet *)indexes forKeyPath:(NSString *)keyPath context:(void *)context;
#endif
- (void)addObserver:(NSObject *)observer forKeyPath:(NSString *)keyPath options:(NSKeyValueObservingOptions)options context:(void *)context;
- (void)removeObserver:(NSObject *)observer forKeyPath:(NSString *)keyPath;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (void)removeObserver:(NSObject *)observer forKeyPath:(NSString *)keyPath context:(void *)context;
#endif
@end

@interface NSSet (NSKeyValueObserverRegistration)
- (void)addObserver:(NSObject *)observer forKeyPath:(NSString *)keyPath options:(NSKeyValueObservingOptions)options context:(void *)context;
- (void)removeObserver:(NSObject *)observer forKeyPath:(NSString *)keyPath;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (void)removeObserver:(NSObject *)observer forKeyPath:(NSString *)keyPath context:(void *)context;
#endif
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@interface NSOrderedSet (NSKeyValueObserverRegistration)
- (void)addObserver:(NSObject *)observer forKeyPath:(NSString *)keyPath options:(NSKeyValueObservingOptions)options context:(void *)context;
- (void)removeObserver:(NSObject *)observer forKeyPath:(NSString *)keyPath context:(void *)context;
- (void)removeObserver:(NSObject *)observer forKeyPath:(NSString *)keyPath;
@end
#endif

/* The methods that tell the observers about a change. */
@interface NSObject (NSKeyValueObserverNotification)
- (void)willChangeValueForKey:(NSString *)key;
- (void)didChangeValueForKey:(NSString *)key;
- (void)willChange:(NSKeyValueChange)changeKind valuesAtIndexes:(NSIndexSet *)indexes forKey:(NSString *)key;
- (void)didChange:(NSKeyValueChange)changeKind valuesAtIndexes:(NSIndexSet *)indexes forKey:(NSString *)key;
- (void)willChangeValueForKey:(NSString *)key withSetMutation:(NSKeyValueSetMutationKind)mutationKind usingObjects:(NSSet *)objects AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)didChangeValueForKey:(NSString *)key withSetMutation:(NSKeyValueSetMutationKind)mutationKind usingObjects:(NSSet *)objects AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end

@interface NSObject (NSKeyValueObservingCustomization)
+ (NSSet *)keyPathsForValuesAffectingValueForKey:(NSString *)key AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (BOOL)automaticallyNotifiesObserversForKey:(NSString *)key;
- (void)setObservationInfo:(void *)observationInfo;
- (void *)observationInfo;
@end

@interface NSObject (NSDeprecatedKeyValueObservingCustomization)
+ (void)setKeys:(NSArray *)keys triggerChangeNotificationsForDependentKey:(NSString *)dependentKey;
@end
