/*
 * PDFActionResetForm.h: an action that clears the fields of a form (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <PDFKit/PDFAction.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class PDFActionResetFormPrivateVars;

@interface PDFActionResetForm : PDFAction <NSCopying>
{
@private
	PDFActionResetFormPrivateVars *_pdfPriv2;
}
- (id)init;
- (NSArray *)fields;
- (void)setFields:(NSArray *)fields;
- (BOOL)fieldsIncludedAreCleared;
- (void)setFieldsIncludedAreCleared:(BOOL)include;
@end
#endif
