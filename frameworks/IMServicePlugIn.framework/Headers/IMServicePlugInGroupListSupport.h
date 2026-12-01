/*
 * IMServicePlugInGroupListSupport.h: the group list (buddy list) support of a service plug-in.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IMServicePlugIn documentation.
 */
#import <IMServicePlugIn/IMServicePlugInProtocols.h>

/* The methods of a plug-in that has a group list. */
@protocol IMServicePlugInGroupListSupport
/* Ask for the group list. */
- (oneway void)requestGroupList;
@end

/* The methods of a plug-in that lets the user change the group list. */
@protocol IMServicePlugInGroupListEditingSupport <IMServicePlugInGroupListSupport>
/* Add groups. */
- (oneway void)addGroups:(NSArray *)groupNames;
/* Remove groups. */
- (oneway void)removeGroups:(NSArray *)groupNames;
/* Rename a group. */
- (oneway void)renameGroup:(NSString *)oldGroupName toGroup:(NSString *)newGroupName;
/* Add handles to a group. */
- (oneway void)addHandles:(NSArray *)handles toGroup:(NSString *)groupName;
/* Remove handles from a group. */
- (oneway void)removeHandles:(NSArray *)handles fromGroup:(NSString *)groupName;
@end

/* The methods of a plug-in that lets the user change the order of the group list. */
@protocol IMServicePlugInGroupListOrderingSupport <IMServicePlugInGroupListSupport>
/* Change the order of the groups. */
- (oneway void)reorderGroups:(NSArray *)groupNames;
/* Change the order of the handles in a group. */
- (oneway void)reorderHandles:(NSArray *)handles inGroup:(NSString *)groupName;
@end

/* The methods of a plug-in whose handles must accept the user. */
@protocol IMServicePlugInGroupListAuthorizationSupport <IMServicePlugInGroupListSupport>
/* Ask a handle to accept the user. */
- (oneway void)sendAuthorizationRequestToHandle:(NSString *)handle;
/* Accept a request from a handle. */
- (oneway void)acceptAuthorizationRequestFromHandle:(NSString *)handle;
/* Decline a request from a handle. */
- (oneway void)declineAuthorizationRequestFromHandle:(NSString *)handle;
@end

/* The methods of a plug-in that gets the pictures of handles. */
@protocol IMServicePlugInGroupListHandlePictureSupport <NSObject>
/* Ask for the picture of a handle. */
- (oneway void)requestPictureForHandle:(NSString *)handle withIdentifier:(NSString *)identifier;
@end

/* The methods that the application gives to a plug-in that has a group list. */
@protocol IMServiceApplicationGroupListSupport <IMServiceApplication>
/* The group list has changed. */
- (oneway void)plugInDidUpdateGroupList:(NSArray *)groups error:(NSError *)error;
@end

/* The methods that the application gives to a plug-in whose handles must accept the user. */
@protocol IMServiceApplicationGroupListAuthorizationSupport <IMServiceApplicationGroupListSupport>
/* A handle asks the user to accept it. */
- (oneway void)plugInDidReceiveAuthorizationRequestFromHandle:(NSString *)handle;
@end
