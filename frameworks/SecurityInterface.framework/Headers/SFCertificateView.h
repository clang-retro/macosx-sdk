/*
 * SFCertificateView.h: a view that shows the contents of a certificate
 * (Mac OS X 10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SecurityInterface documentation
 * (SFCertificateView Class Reference).
 */
#import <Cocoa/Cocoa.h>
#include <AvailabilityMacros.h>
#include <Security/SecCertificate.h>

/*
 * The reserved words give the instance size of the class on Mac OS X
 * 10.4 and 10.5 (measured).
 */
@interface SFCertificateView : NSView {
@private
	void *_retro_SFCertificateView_reserved[1];
}
- (void)setCertificate:(SecCertificateRef)certificate;
- (SecCertificateRef)certificate;
- (void)setPolicies:(id)policies;
- (NSArray *)policies;
- (void)setEditableTrust:(BOOL)editable;
- (BOOL)isEditable;
- (void)setDisplayTrust:(BOOL)display;
- (BOOL)isTrustDisplayed;
- (void)saveTrustSettings;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)setDisplayDetails:(BOOL)display;
- (BOOL)detailsDisplayed;
- (void)setDetailsDisclosed:(BOOL)disclosed;
- (BOOL)detailsDisclosed;
- (void)setPoliciesDisclosed:(BOOL)disclosed;
- (BOOL)policiesDisclosed;
#endif
@end
