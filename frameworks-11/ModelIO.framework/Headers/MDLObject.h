/*
 * MDLObject.h: the base class of the objects of a scene, and a simple
 * container of objects.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Model I/O documentation.
 */
#import <ModelIO/MDLTypes.h>

@protocol MDLTransformComponent;

@interface MDLObject : NSObject <MDLNamed>

@property (nonatomic, copy) NSString *name;
@property (nonatomic, weak) MDLObject *parent;
@property (nonatomic, retain) id <MDLTransformComponent> transform;
@property (nonatomic, retain) id <MDLObjectContainerComponent> children;
@property (nonatomic, readonly) NSString *path;
@property (nonatomic) BOOL hidden;

- (void)setComponent:(id <MDLComponent>)component forProtocol:(Protocol *)protocol;
- (id <MDLComponent>)componentConformingToProtocol:(Protocol *)protocol;
- (void)addChild:(MDLObject *)child;
- (MDLObject *)objectAtPath:(NSString *)path;
- (MDLAxisAlignedBoundingBox)boundingBoxAtTime:(NSTimeInterval)time;

@end

/* An array of objects with the MDLObjectContainerComponent protocol. */
@interface MDLObjectContainer : NSObject <MDLObjectContainerComponent>
@end
