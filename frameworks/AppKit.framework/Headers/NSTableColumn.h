/*
 * NSTableColumn.h: a column of a table view.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AvailabilityMacros.h>

@class NSCell, NSSortDescriptor, NSString, NSTableView;

/* The resizing masks of a column (10.4 and later). */
enum {
	NSTableColumnNoResizing = 0,
	NSTableColumnAutoresizingMask = (1 << 0),
	NSTableColumnUserResizingMask = (1 << 1)
};

/* The identifier, the width, the header cell and the data cell of one
   column. */
@interface NSTableColumn : NSObject <NSCoding> {
@private
	void *_retro_NSTableColumn_reserved[12];
}
- (id)initWithIdentifier:(id)identifier;
- (void)setIdentifier:(id)identifier;
- (id)identifier;
- (void)setTableView:(NSTableView *)tableView;
- (NSTableView *)tableView;
- (void)setWidth:(float)width;
- (float)width;
- (void)setMinWidth:(float)minWidth;
- (float)minWidth;
- (void)setMaxWidth:(float)maxWidth;
- (float)maxWidth;
- (void)setHeaderCell:(NSCell *)cell;
- (id)headerCell;
- (void)setDataCell:(NSCell *)cell;
- (id)dataCell;
- (id)dataCellForRow:(int)row;
- (void)setEditable:(BOOL)flag;
- (BOOL)isEditable;
- (void)sizeToFit;
- (void)setSortDescriptorPrototype:(NSSortDescriptor *)sortDescriptor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSSortDescriptor *)sortDescriptorPrototype AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setResizingMask:(unsigned)resizingMask AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (unsigned)resizingMask AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setResizable:(BOOL)flag DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)isResizable DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)setHeaderToolTip:(NSString *)string AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)headerToolTip AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isHidden AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setHidden:(BOOL)hidden AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
