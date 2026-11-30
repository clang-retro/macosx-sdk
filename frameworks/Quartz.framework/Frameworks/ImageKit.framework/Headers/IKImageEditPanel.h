/*
 * IKImageEditPanel.h: a panel with which the user changes an image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Kit documentation.
 */
#import <AppKit/AppKit.h>
#import <ApplicationServices/ApplicationServices.h>

/* The data source of the panel gives the image and gets the result. */
@protocol IKImageEditPanelDataSource
- (CGImageRef)image;
- (void)setImage:(CGImageRef)image imageProperties:(NSDictionary *)metaData;
- (NSDictionary *)imageProperties;
@end

@interface IKImageEditPanel : NSPanel
{
@private
	void *_privateData;
}
+ (IKImageEditPanel *)sharedImageEditPanel;
- (id)dataSource;
- (void)setDataSource:(id)dataSource;
@end
