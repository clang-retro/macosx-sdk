/*
 * DRFolder.h: a folder of a file system track (Objective-C).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#import <Foundation/Foundation.h>
#import <DiscRecording/DRFSObject.h>
#import <DiscRecording/DRContentFolder.h>

/* A folder: a real folder on disk, or a virtual folder. */
@interface DRFolder : DRFSObject
+ (DRFolder *)folderWithPath:(NSString *)path;
- (id)initWithPath:(NSString *)path;
@end

/* Virtual folders. */
@interface DRFolder (VirtualFolders)
+ (DRFolder *)virtualFolderWithName:(NSString *)name;
- (id)initWithName:(NSString *)name;
- (void)makeVirtual;
- (void)addChild:(DRFSObject *)child;
- (void)removeChild:(DRFSObject *)child;
- (unsigned)count;
- (NSArray *)children;
@end
