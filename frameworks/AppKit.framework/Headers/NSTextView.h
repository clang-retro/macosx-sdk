/*
 * NSTextView.h: the text view of the text system.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSText.h>
#import <AppKit/NSTextAttachment.h>
#import <AppKit/NSTextInputClient.h>
#import <AppKit/NSInputManager.h>
#import <AppKit/NSDragging.h>
#import <AppKit/NSUserInterfaceValidation.h>

@class NSArray, NSAttributedString, NSColor, NSCursor, NSDictionary, NSEvent, NSLayoutManager,
	NSMenu, NSMutableDictionary, NSNotification, NSParagraphStyle, NSPasteboard, NSRulerMarker,
	NSRulerView, NSTextContainer, NSTextStorage, NSUndoManager;

/* How a selection is made larger. */
typedef enum _NSSelectionGranularity {
	NSSelectByCharacter = 0,
	NSSelectByWord = 1,
	NSSelectByParagraph = 2
} NSSelectionGranularity;

/* The affinity of the insertion point. */
typedef enum _NSSelectionAffinity {
	NSSelectionAffinityUpstream = 0,
	NSSelectionAffinityDownstream = 1
} NSSelectionAffinity;

/* The kinds of character position, for -_findMatchingCharacter:. */
enum {
	NSFindPanelActionShowFindPanel = 1,
	NSFindPanelActionNext = 2,
	NSFindPanelActionPrevious = 3,
	NSFindPanelActionReplaceAll = 4,
	NSFindPanelActionReplace = 5,
	NSFindPanelActionReplaceAndFind = 6,
	NSFindPanelActionSetFindString = 7,
	NSFindPanelActionReplaceAllInSelection = 8,
	NSFindPanelActionSelectAll = 9,
	NSFindPanelActionSelectAllInSelection = 10
};
typedef unsigned int NSFindPanelAction;

/* The keys of the find panel options on the find pasteboard (10.5 and
   later). */
APPKIT_EXTERN NSString *NSFindPanelSearchOptionsPboardType AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *NSFindPanelCaseInsensitiveSearch AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *NSFindPanelSubstringMatch AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The locale identifier that allows all the Roman input sources, for
   setAllowedInputSourceLocales: (10.5 and later). */
APPKIT_EXTERN NSString *NSAllRomanInputSourcesLocaleIdentifier AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The kinds of substring match of the find panel (10.5 and later). */
typedef enum {
	NSFindPanelSubstringMatchTypeContains = 0,
	NSFindPanelSubstringMatchTypeStartsWith = 1,
	NSFindPanelSubstringMatchTypeFullWord = 2,
	NSFindPanelSubstringMatchTypeEndsWith = 3
} NSFindPanelSubstringMatchType;

/* The view of the text system: it shows the text of a text storage
   and lets the user edit it. */
@interface NSTextView : NSText <NSTextInput, NSUserInterfaceValidations>
- (id)initWithFrame:(NSRect)frameRect textContainer:(NSTextContainer *)container;
- (id)initWithFrame:(NSRect)frameRect;
- (NSTextContainer *)textContainer;
- (void)setTextContainer:(NSTextContainer *)container;
- (void)replaceTextContainer:(NSTextContainer *)newContainer;
- (void)setTextContainerInset:(NSSize)inset;
- (NSSize)textContainerInset;
- (NSPoint)textContainerOrigin;
- (void)invalidateTextContainerOrigin;
- (NSLayoutManager *)layoutManager;
- (NSTextStorage *)textStorage;
- (void)insertText:(id)insertString;
- (void)setConstrainedFrameSize:(NSSize)desiredSize;
- (void)setAlignment:(NSTextAlignment)alignment range:(NSRange)range;
- (void)setBaseWritingDirection:(NSWritingDirection)writingDirection range:(NSRange)range AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void)turnOffKerning:(id)sender;
- (void)tightenKerning:(id)sender;
- (void)loosenKerning:(id)sender;
- (void)useStandardKerning:(id)sender;
- (void)turnOffLigatures:(id)sender;
- (void)useStandardLigatures:(id)sender;
- (void)useAllLigatures:(id)sender;
- (void)raiseBaseline:(id)sender;
- (void)lowerBaseline:(id)sender;
- (void)toggleTraditionalCharacterShape:(id)sender;
- (void)outline:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)performFindPanelAction:(id)sender;
- (void)alignJustified:(id)sender;
- (void)changeColor:(id)sender;
- (void)changeAttributes:(id)sender;
- (void)changeDocumentBackgroundColor:(id)sender;
- (void)toggleBaseWritingDirection:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)orderFrontSpacingPanel:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)orderFrontLinkPanel:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)orderFrontListPanel:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)orderFrontTablePanel:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)rulerView:(NSRulerView *)ruler didMoveMarker:(NSRulerMarker *)marker;
- (void)rulerView:(NSRulerView *)ruler didRemoveMarker:(NSRulerMarker *)marker;
- (void)rulerView:(NSRulerView *)ruler didAddMarker:(NSRulerMarker *)marker;
- (BOOL)rulerView:(NSRulerView *)ruler shouldMoveMarker:(NSRulerMarker *)marker;
- (BOOL)rulerView:(NSRulerView *)ruler shouldAddMarker:(NSRulerMarker *)marker;
- (float)rulerView:(NSRulerView *)ruler willMoveMarker:(NSRulerMarker *)marker toLocation:(float)location;
- (BOOL)rulerView:(NSRulerView *)ruler shouldRemoveMarker:(NSRulerMarker *)marker;
- (float)rulerView:(NSRulerView *)ruler willAddMarker:(NSRulerMarker *)marker atLocation:(float)location;
- (void)rulerView:(NSRulerView *)ruler handleMouseDown:(NSEvent *)event;
- (void)setNeedsDisplayInRect:(NSRect)rect avoidAdditionalLayout:(BOOL)flag;
- (BOOL)shouldDrawInsertionPoint;
- (void)drawInsertionPointInRect:(NSRect)rect color:(NSColor *)color turnedOn:(BOOL)flag;
- (void)drawViewBackgroundInRect:(NSRect)rect AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)updateRuler;
- (void)updateFontPanel;
- (void)updateDragTypeRegistration;
- (NSRange)selectionRangeForProposedRange:(NSRange)proposedCharRange granularity:(NSSelectionGranularity)granularity;
- (void)clickedOnLink:(id)link atIndex:(unsigned)charIndex;
- (void)startSpeaking:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)stopSpeaking:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (unsigned)characterIndexForInsertionAtPoint:(NSPoint)point AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

/* The completion methods of a text view (10.3 and later). */
@interface NSTextView (NSCompletion)
- (void)complete:(id)sender;
- (NSRange)rangeForUserCompletion;
- (NSArray *)completionsForPartialWordRange:(NSRange)charRange indexOfSelectedItem:(int *)index;
- (void)insertCompletion:(NSString *)word forPartialWordRange:(NSRange)charRange movement:(int)movement isFinal:(BOOL)flag;
@end

/* The pasteboard methods of a text view. */
@interface NSTextView (NSPasteboard)
- (NSArray *)writablePasteboardTypes;
- (BOOL)writeSelectionToPasteboard:(NSPasteboard *)pboard type:(NSString *)type;
- (BOOL)writeSelectionToPasteboard:(NSPasteboard *)pboard types:(NSArray *)types;
- (NSArray *)readablePasteboardTypes;
- (NSString *)preferredPasteboardTypeFromArray:(NSArray *)availableTypes restrictedToTypesFromArray:(NSArray *)allowedTypes;
- (BOOL)readSelectionFromPasteboard:(NSPasteboard *)pboard type:(NSString *)type;
- (BOOL)readSelectionFromPasteboard:(NSPasteboard *)pboard;
+ (void)registerForServices;
- (id)validRequestorForSendType:(NSString *)sendType returnType:(NSString *)returnType;
- (void)pasteAsPlainText:(id)sender;
- (void)pasteAsRichText:(id)sender;
@end

/* The drag and drop methods of a text view. */
@interface NSTextView (NSDragging)
- (BOOL)dragSelectionWithEvent:(NSEvent *)event offset:(NSSize)mouseOffset slideBack:(BOOL)slideBack;
- (NSImage *)dragImageForSelectionWithEvent:(NSEvent *)event origin:(NSPointPointer)origin;
- (NSArray *)acceptableDragTypes;
- (NSDragOperation)dragOperationForDraggingInfo:(id <NSDraggingInfo>)dragInfo type:(NSString *)type;
- (void)cleanUpAfterDragOperation;
@end

/* The methods that all text views of a layout manager share. */
@interface NSTextView (NSSharing)
- (NSArray *)selectedRanges AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setSelectedRanges:(NSArray *)ranges affinity:(NSSelectionAffinity)affinity stillSelecting:(BOOL)stillSelectingFlag AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setSelectedRanges:(NSArray *)ranges AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setSelectedRange:(NSRange)charRange affinity:(NSSelectionAffinity)affinity stillSelecting:(BOOL)stillSelectingFlag;
- (NSSelectionAffinity)selectionAffinity;
- (NSSelectionGranularity)selectionGranularity;
- (void)setSelectionGranularity:(NSSelectionGranularity)granularity;
- (void)setSelectedTextAttributes:(NSDictionary *)attributeDictionary;
- (NSDictionary *)selectedTextAttributes;
- (void)setInsertionPointColor:(NSColor *)color;
- (NSColor *)insertionPointColor;
- (void)updateInsertionPointStateAndRestartTimer:(BOOL)restartFlag;
- (void)setMarkedTextAttributes:(NSDictionary *)attributeDictionary;
- (NSDictionary *)markedTextAttributes;
- (void)setLinkTextAttributes:(NSDictionary *)attributeDictionary AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSDictionary *)linkTextAttributes AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)displaysLinkToolTips AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setDisplaysLinkToolTips:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)acceptsGlyphInfo AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setAcceptsGlyphInfo:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setRulerVisible:(BOOL)flag;
- (BOOL)usesRuler;
- (void)setUsesRuler:(BOOL)flag;
- (BOOL)isContinuousSpellCheckingEnabled;
- (void)setContinuousSpellCheckingEnabled:(BOOL)flag;
- (void)toggleContinuousSpellChecking:(id)sender;
- (int)spellCheckerDocumentTag;
- (BOOL)isGrammarCheckingEnabled AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setGrammarCheckingEnabled:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)toggleGrammarChecking:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setSpellingState:(int)value range:(NSRange)charRange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSDictionary *)typingAttributes;
- (void)setTypingAttributes:(NSDictionary *)attrs;
- (BOOL)shouldChangeTextInRanges:(NSArray *)affectedRanges replacementStrings:(NSArray *)replacementStrings AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)rangesForUserTextChange AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)rangesForUserCharacterAttributeChange AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)rangesForUserParagraphAttributeChange AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)shouldChangeTextInRange:(NSRange)affectedCharRange replacementString:(NSString *)replacementString;
- (void)didChangeText;
- (NSRange)rangeForUserTextChange;
- (NSRange)rangeForUserCharacterAttributeChange;
- (NSRange)rangeForUserParagraphAttributeChange;
- (void)setUsesFindPanel:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)usesFindPanel AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setAllowsDocumentBackgroundColorChange:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)allowsDocumentBackgroundColorChange AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setDefaultParagraphStyle:(NSParagraphStyle *)paragraphStyle AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSParagraphStyle *)defaultParagraphStyle AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setAllowsUndo:(BOOL)flag;
- (BOOL)allowsUndo;
- (void)breakUndoCoalescing AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)allowsImageEditing AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setAllowsImageEditing:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)showFindIndicatorForRange:(NSRange)charRange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setSmartInsertDeleteEnabled:(BOOL)flag;
- (BOOL)smartInsertDeleteEnabled;
- (NSRange)smartDeleteRangeForProposedRange:(NSRange)proposedCharRange;
- (void)toggleSmartInsertDelete:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)smartInsertForString:(NSString *)pasteString replacingRange:(NSRange)charRangeToReplace beforeString:(NSString **)beforeString afterString:(NSString **)afterString;
- (NSString *)smartInsertBeforeStringForString:(NSString *)pasteString replacingRange:(NSRange)charRangeToReplace;
- (NSString *)smartInsertAfterStringForString:(NSString *)pasteString replacingRange:(NSRange)charRangeToReplace;
- (void)setAutomaticQuoteSubstitutionEnabled:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isAutomaticQuoteSubstitutionEnabled AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)toggleAutomaticQuoteSubstitution:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setAutomaticLinkDetectionEnabled:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isAutomaticLinkDetectionEnabled AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)toggleAutomaticLinkDetection:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)allowedInputSourceLocales AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setAllowedInputSourceLocales:(NSArray *)localeIdentifiers AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

/* The methods that the delegate of a text view can have. */
@interface NSObject (NSTextViewDelegate)
- (BOOL)textView:(NSTextView *)textView clickedOnLink:(id)link atIndex:(unsigned)charIndex;
- (void)textView:(NSTextView *)textView clickedOnCell:(id <NSTextAttachmentCell>)cell inRect:(NSRect)cellFrame atIndex:(unsigned)charIndex;
- (void)textView:(NSTextView *)textView doubleClickedOnCell:(id <NSTextAttachmentCell>)cell inRect:(NSRect)cellFrame atIndex:(unsigned)charIndex;
- (void)textView:(NSTextView *)view draggedCell:(id <NSTextAttachmentCell>)cell inRect:(NSRect)rect event:(NSEvent *)event atIndex:(unsigned)charIndex;
- (NSArray *)textView:(NSTextView *)view writablePasteboardTypesForCell:(id <NSTextAttachmentCell>)cell atIndex:(unsigned)charIndex;
- (BOOL)textView:(NSTextView *)view writeCell:(id <NSTextAttachmentCell>)cell atIndex:(unsigned)charIndex toPasteboard:(NSPasteboard *)pboard type:(NSString *)type;
- (NSRange)textView:(NSTextView *)textView willChangeSelectionFromCharacterRange:(NSRange)oldSelectedCharRange toCharacterRange:(NSRange)newSelectedCharRange;
- (NSArray *)textView:(NSTextView *)textView willChangeSelectionFromCharacterRanges:(NSArray *)oldSelectedCharRanges toCharacterRanges:(NSArray *)newSelectedCharRanges AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)textView:(NSTextView *)textView shouldChangeTextInRanges:(NSArray *)affectedRanges replacementStrings:(NSArray *)replacementStrings AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSDictionary *)textView:(NSTextView *)textView shouldChangeTypingAttributes:(NSDictionary *)oldTypingAttributes toAttributes:(NSDictionary *)newTypingAttributes AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)textViewDidChangeSelection:(NSNotification *)notification;
- (void)textViewDidChangeTypingAttributes:(NSNotification *)notification AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSString *)textView:(NSTextView *)textView willDisplayToolTip:(NSString *)tooltip forCharacterAtIndex:(unsigned)characterIndex AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSArray *)textView:(NSTextView *)textView completions:(NSArray *)words forPartialWordRange:(NSRange)charRange indexOfSelectedItem:(int *)index AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)textView:(NSTextView *)textView shouldChangeTextInRange:(NSRange)affectedCharRange replacementString:(NSString *)replacementString;
- (BOOL)textView:(NSTextView *)textView doCommandBySelector:(SEL)commandSelector;
- (int)textView:(NSTextView *)textView shouldSetSpellingState:(int)value range:(NSRange)affectedCharRange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSMenu *)textView:(NSTextView *)view menu:(NSMenu *)menu forEvent:(NSEvent *)event atIndex:(unsigned)charIndex AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSUndoManager *)undoManagerForTextView:(NSTextView *)view;
@end

APPKIT_EXTERN NSString *NSTextViewWillChangeNotifyingTextViewNotification;
APPKIT_EXTERN NSString *NSTextViewDidChangeSelectionNotification;
APPKIT_EXTERN NSString *NSTextViewDidChangeTypingAttributesNotification AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
