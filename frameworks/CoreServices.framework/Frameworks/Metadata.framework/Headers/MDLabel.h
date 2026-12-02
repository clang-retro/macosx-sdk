/*
 * MDLabel.h: metadata labels. A label is a tag with a name, a kind and
 * an icon that a user or an application puts on items (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Spotlight documentation.
 */
#ifndef __MDLABEL__
#define __MDLABEL__

#include <Metadata/MDItem.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
MD_BEGIN_C_DECLS

/* The opaque reference to a label. */
typedef struct __MDLabel *MDLabelRef;

/* The domains of a label: the labels of the user, or of the computer. */
enum {
	kMDLabelUserDomain,
	kMDLabelLocalDomain
};
typedef unsigned int MDLabelDomain;

/* Return the Core Foundation type identifier of MDLabelRef. */
MD_EXPORT CFTypeID MDLabelGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the labels of ITEM. The caller releases the array. */
MD_EXPORT CFArrayRef MDItemCopyLabels(MDItemRef item) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Put LABEL on ITEM. Return true on success. */
MD_EXPORT Boolean MDItemSetLabel(MDItemRef item, MDLabelRef label) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Remove LABEL from ITEM. Return true on success. */
MD_EXPORT Boolean MDItemRemoveLabel(MDItemRef item, MDLabelRef label) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Make a label with DISPLAYNAME and KIND in DOMAIN, or return the label
   that has them. */
MD_EXPORT MDLabelRef MDLabelCreate(CFAllocatorRef allocator, CFStringRef displayName, CFStringRef kind, MDLabelDomain domain) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the value of the attribute NAME of LABEL. The caller releases it. */
MD_EXPORT CFTypeRef MDLabelCopyAttribute(MDLabelRef label, CFStringRef name) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the name of the item attribute that holds LABEL. */
MD_EXPORT CFStringRef MDLabelCopyAttributeName(MDLabelRef label) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Delete LABEL and remove it from all items. Return true on success. */
MD_EXPORT Boolean MDLabelDelete(MDLabelRef label) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Set the attributes of ATTRS on LABEL. Return true on success. */
MD_EXPORT Boolean MDLabelSetAttributes(MDLabelRef label, CFDictionaryRef attrs) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the kinds of the labels. The caller releases the array. */
MD_EXPORT CFArrayRef MDCopyLabelKinds(void) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the labels that match the query string QUERY. */
MD_EXPORT CFArrayRef MDCopyLabelsMatchingExpression(CFStringRef simpleQueryString) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the labels of KIND. */
MD_EXPORT CFArrayRef MDCopyLabelsWithKind(CFStringRef kind) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the label with LABELUUID, or NULL. */
MD_EXPORT MDLabelRef MDCopyLabelWithUUID(CFUUIDRef labelUUID) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The attributes of a label. */
MD_EXPORT const CFStringRef kMDLabelBundleURL AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDLabelContentChangeDate AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDLabelDisplayName AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDLabelIconData AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDLabelIconUUID AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDLabelIsMutuallyExclusiveSetMember AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDLabelKind AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDLabelSetsFinderColor AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDLabelUUID AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDLabelVisibility AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The keys of the attributes of a label kind. */
MD_EXPORT const CFStringRef kMDLabelKindIsMutuallyExclusiveSetKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDLabelKindVisibilityKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The values of kMDLabelVisibility. */
MD_EXPORT const CFStringRef kMDPrivateVisibility AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDPublicVisibility AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The notifications of the local notification center when a label is
   added, changed or removed. */
MD_EXPORT const CFStringRef kMDLabelAddedNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDLabelChangedNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDLabelRemovedNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The item attributes of the labels of an item. */
MD_EXPORT const CFStringRef kMDItemLabelIcon AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDItemLabelID AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDItemLabelKind AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
MD_EXPORT const CFStringRef kMDItemLabelUUID AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

MD_END_C_DECLS
#endif

#endif /* __MDLABEL__ */
