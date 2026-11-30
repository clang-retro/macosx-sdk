/*
 * DOMEvents.h: the events of the Document Object Model (DOM Level 2
 * Events).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation and the W3C DOM
 * Level 2 Events specification.
 */
#import <WebKit/DOMCore.h>
#import <WebKit/DOMViews.h>

@class DOMEvent;

/* The time of an event, in milliseconds. */
typedef unsigned long long DOMTimeStamp;

/* The phases of the flow of an event. */
enum {
	DOM_CAPTURING_PHASE = 1,
	DOM_AT_TARGET = 2,
	DOM_BUBBLING_PHASE = 3
};

/* The changes of a mutation event. */
enum {
	DOM_MODIFICATION = 1,
	DOM_ADDITION = 2,
	DOM_REMOVAL = 3
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The locations of the keys of a keyboard event (Mac OS X 10.5 and later). */
enum {
	DOM_KEY_LOCATION_STANDARD = 0x00,
	DOM_KEY_LOCATION_LEFT = 0x01,
	DOM_KEY_LOCATION_RIGHT = 0x02,
	DOM_KEY_LOCATION_NUMPAD = 0x03
};
#endif

/* An object that gets events. */
@protocol DOMEventListener <NSObject>
- (void)handleEvent:(DOMEvent *)event;
@end

/* An object that sends events to its listeners. */
@protocol DOMEventTarget <NSObject, NSCopying>
- (void)addEventListener:(NSString *)type :(id <DOMEventListener>)listener :(BOOL)useCapture;
- (void)removeEventListener:(NSString *)type :(id <DOMEventListener>)listener :(BOOL)useCapture;
- (BOOL)dispatchEvent:(DOMEvent *)event;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)addEventListener:(NSString *)type listener:(id <DOMEventListener>)listener useCapture:(BOOL)useCapture;
- (void)removeEventListener:(NSString *)type listener:(id <DOMEventListener>)listener useCapture:(BOOL)useCapture;
#endif
@end

@interface DOMEvent : DOMObject
- (NSString *)type;
- (id <DOMEventTarget>)target;
- (id <DOMEventTarget>)currentTarget;
- (unsigned short)eventPhase;
- (BOOL)bubbles;
- (BOOL)cancelable;
- (DOMTimeStamp)timeStamp;
- (void)stopPropagation;
- (void)preventDefault;
- (void)initEvent:(NSString *)eventTypeArg :(BOOL)canBubbleArg :(BOOL)cancelableArg;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)initEvent:(NSString *)eventTypeArg canBubbleArg:(BOOL)canBubbleArg cancelableArg:(BOOL)cancelableArg AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

@interface DOMUIEvent : DOMEvent
- (DOMAbstractView *)view;
- (int)detail;
- (void)initUIEvent:(NSString *)type :(BOOL)canBubble :(BOOL)cancelable :(DOMAbstractView *)view :(int)detail;
@end

@interface DOMMouseEvent : DOMUIEvent
- (int)screenX;
- (int)screenY;
- (int)clientX;
- (int)clientY;
- (BOOL)ctrlKey;
- (BOOL)shiftKey;
- (BOOL)altKey;
- (BOOL)metaKey;
- (unsigned short)button;
- (id <DOMEventTarget>)relatedTarget;
- (void)initMouseEvent:(NSString *)type :(BOOL)canBubble :(BOOL)cancelable :(DOMAbstractView *)view :(int)detail :(int)screenX :(int)screenY :(int)clientX :(int)clientY :(BOOL)ctrlKey :(BOOL)altKey :(BOOL)shiftKey :(BOOL)metaKey :(unsigned short)button :(id <DOMEventTarget>)relatedTarget;
@end

@interface DOMMutationEvent : DOMEvent
- (DOMNode *)relatedNode;
- (NSString *)prevValue;
- (NSString *)newValue;
- (NSString *)attrName;
- (unsigned short)attrChange;
- (void)initMutationEvent:(NSString *)type :(BOOL)canBubble :(BOOL)cancelable :(DOMNode *)relatedNode :(NSString *)prevValue :(NSString *)newValue :(NSString *)attrName :(unsigned short)attrChange;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

@interface DOMKeyboardEvent : DOMUIEvent
- (NSString *)keyIdentifier;
- (unsigned)keyLocation;
- (BOOL)ctrlKey;
- (BOOL)shiftKey;
- (BOOL)altKey;
- (BOOL)metaKey;
- (BOOL)altGraphKey;
- (int)keyCode;
- (int)charCode;
- (BOOL)getModifierState:(NSString *)keyIdentifierArg;
@end

@interface DOMWheelEvent : DOMUIEvent
- (int)screenX;
- (int)screenY;
- (int)clientX;
- (int)clientY;
- (BOOL)ctrlKey;
- (BOOL)shiftKey;
- (BOOL)altKey;
- (BOOL)metaKey;
- (int)wheelDelta;
- (BOOL)isHorizontal;
@end

@interface DOMTextEvent : DOMUIEvent
- (NSString *)data;
- (void)initTextEvent:(NSString *)typeArg canBubbleArg:(BOOL)canBubbleArg cancelableArg:(BOOL)cancelableArg viewArg:(DOMAbstractView *)viewArg dataArg:(NSString *)dataArg;
@end

#endif

@interface DOMNode (DOMEventTarget) <DOMEventTarget>
@end

@interface DOMDocument (DOMDocumentEvent)
- (DOMEvent *)createEvent:(NSString *)eventType;
@end
