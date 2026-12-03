/*
 * IMKCandidates.h: the candidate window of an input method.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Input Method Kit documentation.
 */
#import <Cocoa/Cocoa.h>
#import <Carbon/Carbon.h>
#import <InputMethodKit/IMKServer.h>

typedef NSUInteger IMKCandidatePanelType;
enum {
    kIMKSingleColumnScrollingCandidatePanel = 1,
    kIMKScrollingGridCandidatePanel         = 2,
    kIMKSingleRowSteppingCandidatePanel     = 3
};

typedef NSUInteger IMKCandidatesLocationHint;
enum {
    kIMKLocateCandidatesAboveHint = 1,
    kIMKLocateCandidatesBelowHint = 2,
    kIMKLocateCandidatesLeftHint  = 3,
    kIMKLocateCandidatesRightHint = 4
};

/* An attribute key: an NSNumber from 0.0 to 1.0. */
extern NSString *const IMKCandidatesOpacityAttributeName;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* An attribute key: an NSNumber with a BOOL. When YES, the candidate
   window sends key events to the input method server first (10.6). */
extern NSString *const IMKCandidatesSendServerKeyEventFirst AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

@interface IMKCandidates : NSResponder {
@private
    id _private;
}
- (id)initWithServer:(IMKServer *)server panelType:(IMKCandidatePanelType)panelType;
- (IMKCandidatePanelType)panelType;
- (void)setPanelType:(IMKCandidatePanelType)panelType;
- (void)show:(IMKCandidatesLocationHint)locationHint;
- (void)hide;
- (BOOL)isVisible;
- (void)updateCandidates;
- (void)showAnnotation:(NSAttributedString *)annotationString;
- (void)setSelectionKeys:(NSArray *)keyCodes;
- (NSArray *)selectionKeys;
- (void)setSelectionKeysKeylayout:(TISInputSourceRef)layout;
- (TISInputSourceRef)selectionKeysKeylayout;
- (void)setAttributes:(NSDictionary *)attributes;
- (NSDictionary *)attributes;
- (void)setDismissesAutomatically:(BOOL)flag;
- (BOOL)dismissesAutomatically;
@end
